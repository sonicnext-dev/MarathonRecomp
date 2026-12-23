#pragma once

struct DiscTiming
{
    static uint32_t FindStartSector(const std::string_view& path);
    static void Read(uint32_t lba, uint32_t sectorCount, std::chrono::steady_clock::time_point requestTime);
};
