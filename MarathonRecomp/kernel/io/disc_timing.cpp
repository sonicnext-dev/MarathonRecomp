#include <kernel/io/disc_sectors.h>
#include <kernel/io/disc_timing.h>
#include <numbers>
#include <stdafx.h>
#include <thread>

using Duration100ns = std::chrono::duration<int64_t, std::ratio<1, 10000000>>;

enum class SeekDirection
{
    Aligned,
    Opposed,
    LayerSwitch
};

struct SeekCurve
{
    double Intercept;
    double Slope;
};

struct DriveState
{
    int64_t HeadTime;
    uint32_t HeadSector;
    uint32_t CacheBegin;
    uint32_t CacheEnd;
};

static constexpr uint32_t EccBlockSectors = 16;
static constexpr uint32_t FirstDataSector = 0x30000;
static constexpr uint32_t Layer0Start = 0x4FB20;
static constexpr uint32_t Layer0Count = 0x1B3880;
static constexpr uint32_t Layer1Start = 0xFFDFCC60;
static constexpr uint32_t Layer1Count = 0x1B3880;
static constexpr double TrackPitch = 0.00074;
static constexpr double SectorLength = 0.0001467 * 38688.0;
static constexpr double SectorsPerMm = 2.0 * std::numbers::pi / SectorLength;
static constexpr double RotationalPeriod = 9.16;
static constexpr double MaxVoiceCoilSeek = 0.76;
static constexpr double TransferDelay = 0.34;
static constexpr double TransferRate = 0.025;
static constexpr uint32_t CacheBlocks = 4;

static constexpr SeekCurve VoiceCoilSeek[] = { { 20.93, 63.81 }, { 16.16, 74.37 }, { 62.12, 63.27 } };
static constexpr SeekCurve SledSeek[] = { { 65.56, 2.77 }, { 62.24, 2.74 }, { 101.3, 2.63 } };

static const std::chrono::steady_clock::time_point g_epoch = std::chrono::steady_clock::now();
static std::mutex g_driveMutex;
static DriveState g_drive = { 0, FirstDataSector, 0, 0 };
static int64_t g_driveBusyUntil;

static uint32_t ToPhysicalSector(const uint32_t lba)
{
    return lba < Layer0Count ? Layer0Start + lba : Layer1Start + (lba - Layer0Count);
}

static double RadiusFromSector(uint32_t sector)
{
    if (sector & 0x80000000)
        sector = ~sector;

    return sqrt(SectorLength * TrackPitch / std::numbers::pi * static_cast<double>(sector - FirstDataSector) + 576.0);
}

static double BlockReadTime(const double radius)
{
    return RotationalPeriod * EccBlockSectors / SectorsPerMm / radius;
}

static double SeekTime(SeekDirection direction, const double distance)
{
    const SeekCurve& curve = distance <= MaxVoiceCoilSeek ?
        VoiceCoilSeek[static_cast<size_t>(direction)] : SledSeek[static_cast<size_t>(direction)];
    return curve.Intercept + curve.Slope * distance;
}

static int64_t CalculateRead(const uint32_t lba, const uint32_t sectorCount, const int64_t requestTime)
{
    const uint32_t sector = ToPhysicalSector(lba);
    const uint32_t layer = sector >> 31;
    const double requestMs = static_cast<double>(requestTime) / 10000.0;
    double headMs = static_cast<double>(g_drive.HeadTime) / 10000.0;
    double idleMs = std::max(requestMs - headMs, 0.0);

    uint32_t current = sector & ~(EccBlockSectors - 1);
    uint32_t remainingBlocks = (sectorCount + (sector & (EccBlockSectors - 1)) + EccBlockSectors - 1) / EccBlockSectors;
    const uint32_t end = current + remainingBlocks * EccBlockSectors;
    const uint32_t tailPadding = end - sectorCount - sector;
    const double lastBlockTransferMs = std::min(EccBlockSectors - tailPadding, sectorCount) * TransferRate;

    uint32_t head = g_drive.HeadSector;
    const double blockMs = BlockReadTime(RadiusFromSector(head));
    bool cacheFull = false;
    if (head >= g_drive.CacheBegin && head < g_drive.CacheEnd)
    {
        const uint64_t readAhead = head + static_cast<uint64_t>(static_cast<int64_t>(idleMs / blockMs)) * EccBlockSectors;
        auto newHead = static_cast<uint32_t>(readAhead);
        if (readAhead >= g_drive.CacheEnd)
        {
            newHead = g_drive.CacheEnd;
            cacheFull = true;
        }

        const double readAheadMs = static_cast<double>((newHead - head) / EccBlockSectors) * blockMs;
        headMs += readAheadMs;
        idleMs -= readAheadMs;
        head = newHead;
    }

    const bool layerSwitch = (g_drive.HeadSector >> 31) != layer;
    if (layerSwitch)
        head = ~head;

    double cacheFillMs = 0.0;
    double transferMs = 0.0;
    if (current >= g_drive.CacheBegin && current < g_drive.CacheEnd)
    {
        const double cachedTransferMs = sectorCount * TransferRate - lastBlockTransferMs;
        uint32_t cachedBlocks = remainingBlocks;
        if (end > head)
        {
            const uint32_t blocksPastHead = (end - head) / EccBlockSectors;
            if (cacheFull)
            {
                cachedBlocks -= blocksPastHead;
            }
            else
            {
                const double readMs = blocksPastHead * blockMs;
                head += blocksPastHead * EccBlockSectors;
                headMs += readMs;
                cacheFillMs = std::max(readMs - idleMs - cachedTransferMs, 0.0);
                transferMs = cachedTransferMs;
            }
        }
        else
        {
            transferMs = cachedTransferMs;
        }

        current += cachedBlocks * EccBlockSectors;
        remainingBlocks -= cachedBlocks;
    }

    double radialSeekMs = 0.0;
    double angularSeekMs = 0.0;
    double readMs = 0.0;
    if (remainingBlocks != 0)
    {
        const double targetRadius = RadiusFromSector(current);
        const double radialDistance = targetRadius - RadiusFromSector(head);

        double angularDistance = fmod(radialDistance / TrackPitch, 1.0);
        if (angularDistance < 0.0)
            angularDistance += 1.0;

        if (current & 0x80000000)
            angularDistance = 1.0 - angularDistance;

        SeekDirection direction = SeekDirection::LayerSwitch;
        if (!layerSwitch)
            direction = (layer == 0) == (radialDistance >= 0.0) ? SeekDirection::Aligned : SeekDirection::Opposed;

        double rotationalWait = angularDistance - fmod(idleMs / RotationalPeriod, 1.0);
        if (rotationalWait < 0.0)
            rotationalWait += 1.0;

        radialSeekMs = SeekTime(direction, fabs(radialDistance));
        angularSeekMs = rotationalWait * RotationalPeriod;
        readMs = remainingBlocks * (RotationalPeriod / (targetRadius * SectorsPerMm)) * EccBlockSectors;
        headMs += angularSeekMs + radialSeekMs + idleMs + readMs;
        head = end;
    }
    else if (cacheFull)
    {
        headMs += idleMs;
        head = end;
    }

    g_drive.CacheBegin = tailPadding == 0 ? end : end - EccBlockSectors;
    g_drive.CacheEnd = end - EccBlockSectors + CacheBlocks * EccBlockSectors;

    const uint32_t layerEnd = (g_drive.CacheBegin & 0x80000000) ? Layer1Start + Layer1Count : Layer0Start + Layer0Count;
    g_drive.CacheEnd = std::min(g_drive.CacheEnd, layerEnd);
    g_drive.HeadSector = head;
    g_drive.HeadTime = static_cast<int64_t>(headMs * 10000.0);

    const double totalMs = TransferDelay + lastBlockTransferMs + transferMs + cacheFillMs + radialSeekMs + angularSeekMs + readMs;
    return static_cast<int64_t>((totalMs + requestMs) * 10000.0);
}

uint32_t DiscTiming::FindStartSector(const std::string_view& path)
{
    std::string discPath(path);
    std::ranges::transform(discPath, discPath.begin(), [](const unsigned char c) { return c == '\\' ? '/' : std::tolower(c); });

    if (!discPath.starts_with("game:/"))
        return UINT32_MAX;

    discPath.erase(0, 6);
    const auto hash = HashStr(discPath);
    const auto pSector = FindHash(DiscSectors, hash);

    if (!pSector)
        return UINT32_MAX;

    return *pSector;
}

void DiscTiming::Read(uint32_t lba, uint32_t sectorCount, std::chrono::steady_clock::time_point requestTime)
{
    if (lba + sectorCount > Layer0Count + Layer1Count)
        return;

    std::chrono::steady_clock::time_point completeTime;

    {
        std::lock_guard lock(g_driveMutex);

        int64_t startTime = std::max(std::chrono::duration_cast<Duration100ns>(requestTime - g_epoch).count(), g_driveBusyUntil);

        if (lba < Layer0Count && lba + sectorCount > Layer0Count)
        {
            startTime = CalculateRead(lba, Layer0Count - lba, startTime);
            sectorCount -= Layer0Count - lba;
            lba = Layer0Count;
        }

        g_driveBusyUntil = CalculateRead(lba, sectorCount, startTime);
        completeTime = g_epoch + Duration100ns(g_driveBusyUntil);
    }

    std::this_thread::sleep_until(completeTime);
}
