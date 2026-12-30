#include "mod_loader.h"
#include "ini_file.h"

#include <kernel/memory.h>
#include <user/config.h>
#include <user/paths.h>
#include <os/logger.h>
#include <os/process.h>
#include <xxHashMap.h>

#include <algorithm>
#include <charconv>
#include <fstream>
#include <sstream>

enum class ModType
{
    HMM,
    UMM,
    // A mod directory prepared for this port (Sonic '06 Mod Manager mod.ini at
    // its root, files mirroring the game layout). Archives in such a mod have
    // already been merged by the port tooling, so every file simply overrides
    // the vanilla one.
    Portable
};

struct Mod
{
    ModType type{};
    std::string title;
    std::vector<std::filesystem::path> includeDirs;
    bool merge = false;
    ankerl::unordered_dense::set<std::filesystem::path> readOnly;
};

static std::vector<Mod> g_mods;

static std::string Trim(const std::string_view& value)
{
    size_t start = 0;
    size_t end = value.size();

    while (start < end && std::isspace(static_cast<unsigned char>(value[start])))
        start++;

    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1])))
        end--;

    return std::string(value.substr(start, end - start));
}

static std::vector<std::string> SplitList(const std::string_view& value)
{
    std::vector<std::string> result;

    size_t start = 0;
    while (start <= value.size())
    {
        size_t index = value.find(',', start);
        if (index == std::string_view::npos)
            index = value.size();

        std::string item = Trim(value.substr(start, index - start));
        if (!item.empty())
            result.emplace_back(std::move(item));

        start = index + 1;
    }

    return result;
}

std::filesystem::path ModLoader::ResolvePath(std::string_view path)
{
    // Accepts "game:\\file", "game:/file" and "game://file" alike; the last two
    // are what the guest CRT produces for paths built with '/' separators.
    const GuestPath guestPath = SplitGuestPath(path);
    const std::string_view relative = guestPath.relative;

    if (guestPath.rooted && guestPath.root == "save")
    {
        if (!ModLoader::s_saveFilePath.empty())
        {
            if (relative == "SYS-DATA")
                return ModLoader::s_saveFilePath;
            else
                return ModLoader::s_saveFilePath.parent_path() / relative;
        }

        return {};
    }

    if (g_mods.empty())
        return {};

    thread_local xxHashMap<std::filesystem::path> s_cache;

    XXH64_hash_t hash = XXH3_64bits(relative.data(), relative.size());
    auto findResult = s_cache.find(hash);
    if (findResult != s_cache.end())
        return findResult->second;

    std::filesystem::path fsPath(relative);

    bool canBeMerged = 
        relative.find(".arl") == (relative.size() - 4) ||
        relative.find(".ar.") == (relative.size() - 6) ||
        relative.find(".ar") == (relative.size() - 3);

    // Mods later in the load order take priority over earlier ones.
    for (auto mod = g_mods.rbegin(); mod != g_mods.rend(); ++mod)
    {
        if (mod->type == ModType::UMM && mod->merge && canBeMerged && !mod->readOnly.contains(fsPath))
            continue;

        for (auto& includeDir : mod->includeDirs)
        {
            std::filesystem::path modPath = includeDir / fsPath;
            if (std::filesystem::exists(modPath))
                return s_cache.emplace(hash, modPath).first->second;
        }
    }

    return s_cache.emplace(hash, std::filesystem::path{}).first->second;
}

std::vector<std::filesystem::path>* ModLoader::GetIncludeDirectories(size_t modIndex)
{
    // Highest priority first, matching ResolvePath.
    if (modIndex >= g_mods.size())
        return nullptr;

    return &g_mods[g_mods.size() - 1 - modIndex].includeDirs;
}

size_t ModLoader::GetModCount()
{
    return g_mods.size();
}

bool ModLoader::IsModLoaded(std::string_view title)
{
    for (const auto& mod : g_mods)
    {
        if (std::string_view(mod.title) == title)
            return true;
    }

    return false;
}

static void InitModsDb()
{
    const std::filesystem::path& userPath = GetUserPath();

    IniFile configIni;
    if (!configIni.read(userPath / "cpkredir.ini"))
    {
        configIni = {};

        if (!configIni.read(GetGamePath() / "cpkredir.ini"))
            return;
    }

    if (!configIni.getBool("CPKREDIR", "Enabled", true))
        return;

    if (configIni.getBool("CPKREDIR", "EnableSaveFileRedirection", false))
    {
        std::string saveFilePathU8 = configIni.getString("CPKREDIR", "SaveFileFallback", "");
        if (!saveFilePathU8.empty())
            ModLoader::s_saveFilePath = std::u8string_view((const char8_t*)saveFilePathU8.c_str());
        else
            ModLoader::s_saveFilePath = userPath / "mlsave";

        ModLoader::s_saveFilePath /= "SYS-DATA";
    }

    if (configIni.getString("CPKREDIR", "LogType", std::string()) == "console")
    {
        os::process::ShowConsole();
        ModLoader::s_isLogTypeConsole = true;
    }

    std::string modsDbIniFilePathU8 = configIni.getString("CPKREDIR", "ModsDbIni", "");
    if (modsDbIniFilePathU8.empty())
        return;

    IniFile modsDbIni;
    if (!modsDbIni.read(std::u8string_view((const char8_t*)modsDbIniFilePathU8.c_str())))
        return;

    bool foundModSaveFilePath = false;

    size_t activeModCount = modsDbIni.get<size_t>("Main", "ActiveModCount", 0);
    for (size_t i = 0; i < activeModCount; ++i)
    {
        std::string modId = modsDbIni.getString("Main", fmt::format("ActiveMod{}", i), "");
        if (modId.empty())
            continue;

        std::string modIniFilePathU8 = modsDbIni.getString("Mods", modId, "");
        if (modIniFilePathU8.empty())
            continue;

        std::filesystem::path modIniFilePath(std::u8string_view((const char8_t*)modIniFilePathU8.c_str()));

        IniFile modIni;
        if (!modIni.read(modIniFilePath))
            continue;

        auto modDirectoryPath = modIniFilePath.parent_path();
        std::string modSaveFilePathU8;

        Mod mod;

        if (modIni.contains("Details") || modIni.contains("Filesystem")) // UMM
        {
            mod.type = ModType::UMM;
            mod.includeDirs.emplace_back(modDirectoryPath);
            mod.merge = modIni.getBool("Details", "Merge", modIni.getBool("Filesystem", "Merge", false));

            std::string readOnly = modIni.getString("Details", "Read-only", modIni.getString("Filesystem", "Read-only", std::string()));
            std::replace(readOnly.begin(), readOnly.end(), '\\', '/');
            std::string_view readOnlySplit = readOnly;

            while (!readOnlySplit.empty())
            {
                size_t index = readOnlySplit.find(',');
                if (index == std::string_view::npos)
                {
                    mod.readOnly.emplace(readOnlySplit);
                    break;
                }

                mod.readOnly.emplace(readOnlySplit.substr(0, index));
                readOnlySplit.remove_prefix(index + 1);
            }

            if (!foundModSaveFilePath)
                modSaveFilePathU8 = modIni.getString("Details", "Save", modIni.getString("Filesystem", "Save", std::string()));
        }
        else // HMM
        {
            mod.type = ModType::HMM;

            size_t includeDirCount = modIni.get<size_t>("Main", "IncludeDirCount", 0);
            for (size_t j = 0; j < includeDirCount; j++)
            {
                std::string includeDirU8 = modIni.getString("Main", fmt::format("IncludeDir{}", j), "");
                if (!includeDirU8.empty())
                {
                    std::replace(includeDirU8.begin(), includeDirU8.end(), '\\', '/');
                    mod.includeDirs.emplace_back(modDirectoryPath / std::u8string_view((const char8_t*)includeDirU8.c_str()));
                }
            }

            if (!foundModSaveFilePath)
                modSaveFilePathU8 = modIni.getString("Main", "SaveFile", std::string());
        }

        if (!modSaveFilePathU8.empty())
        {
            std::replace(modSaveFilePathU8.begin(), modSaveFilePathU8.end(), '\\', '/');
            ModLoader::s_saveFilePath = modDirectoryPath / std::u8string_view((const char8_t*)modSaveFilePathU8.c_str());

            // Save file paths in HMM mods are treated as folders.
            if (mod.type == ModType::HMM)
                ModLoader::s_saveFilePath /= "SYS-DATA";

            foundModSaveFilePath = true;
        }

        if (!mod.includeDirs.empty())
            g_mods.emplace_back(std::move(mod));
    }

    auto codeCount = modsDbIni.get<size_t>("Codes", "CodeCount", 0);

    if (codeCount)
    {
        std::vector<std::string> codes{};

        for (size_t i = 0; i < codeCount; i++)
        {
            auto name = modsDbIni.getString("Codes", fmt::format("Code{}", i), "");

            if (name.empty())
                continue;

            codes.push_back(name);
        }

        for (auto& def : g_configDefinitions)
        {
            if (!def->IsHidden() || def->GetSection() != "Codes")
                continue;

            /* NOTE: this is inefficient, but it happens
               once on boot for a handful of codes at release
               and is temporary until we support real code mods. */
            for (size_t i = 0; i < codes.size(); i++)
            {
                if (def->GetName() == codes[i])
                {
                    LOGFN_UTILITY("Loading mod code: \"{}\"", codes[i]);
                    *(bool*)def->GetValue() = true;
                    break;
                }
            }
        }
    }
}

static void InitPortableMods()
{
    // Mods directory: <user>/mods, falling back to <game>/mods.
    std::filesystem::path modsDirectory = GetUserPath() / "mods";

    if (!std::filesystem::is_directory(modsDirectory))
    {
        std::filesystem::path gameMods = GetGamePath() / "mods";

        if (!std::filesystem::is_directory(gameMods))
            return;

        modsDirectory = gameMods;
    }

    ModLoader::s_modsDirectory = modsDirectory;

    // Load order: one directory name per line in mods.txt (later entries take
    // priority). Without mods.txt, sort the directories alphabetically.
    std::vector<std::string> order;
    const auto orderFile = modsDirectory / "mods.txt";

    if (std::filesystem::is_regular_file(orderFile))
    {
        std::ifstream stream(orderFile);
        std::string line;

        while (std::getline(stream, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            std::string name = Trim(line);

            if (name.empty() || name[0] == '#' || name[0] == ';')
                continue;

            order.emplace_back(std::move(name));
        }
    }
    else
    {
        std::error_code ec;
        for (auto& entry : std::filesystem::directory_iterator(modsDirectory, ec))
        {
            if (entry.is_directory(ec))
                order.emplace_back(entry.path().filename().string());
        }

        std::sort(order.begin(), order.end());
    }

    for (auto& name : order)
    {
        std::filesystem::path modDirectory = modsDirectory / name;
        std::filesystem::path modIniPath = modDirectory / "mod.ini";

        if (!std::filesystem::is_regular_file(modIniPath))
        {
            LOGF_WARNING("Skipping mod \"{}\": no mod.ini", name);
            continue;
        }

        IniFile modIni;
        if (!modIni.read(modIniPath))
        {
            LOGF_WARNING("Skipping mod \"{}\": cannot parse mod.ini", name);
            continue;
        }

        Mod mod;
        mod.type = ModType::Portable;
        mod.title = modIni.getString("Details", "Title", name);
        mod.merge = modIni.getBool("Filesystem", "Merge", false);
        mod.includeDirs.emplace_back(modDirectory);

        g_mods.emplace_back(std::move(mod));

        LOGF_UTILITY("Loaded mod: \"{}\" ({})", g_mods.back().title, name);
    }
}

void ModLoader::Init()
{
    InitModsDb();
    InitPortableMods();

    if (g_mods.empty())
        LOG_UTILITY("No mods loaded");
    else
        LOGF_UTILITY("Loaded {} mod(s)", g_mods.size());
}

static int HexNibble(char value)
{
    if (value >= '0' && value <= '9')
        return value - '0';

    if (value >= 'a' && value <= 'f')
        return value - 'a' + 10;

    if (value >= 'A' && value <= 'F')
        return value - 'A' + 10;

    return -1;
}

void ModLoader::ApplyExecutablePatches(uint32_t imageBase)
{
    if (ModLoader::s_modsDirectory.empty())
        return;

    const auto patchFile = ModLoader::s_modsDirectory / "executable_patches.txt";

    if (!std::filesystem::is_regular_file(patchFile))
        return;

    std::ifstream stream(patchFile);
    std::string line;

    size_t applied = 0;
    size_t failed = 0;

    while (std::getline(stream, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream parts(line);
        std::string offsetText;
        std::string bytesText;

        if (!(parts >> offsetText >> bytesText))
            continue;

        uint32_t offset = 0;
        const auto offsetResult = std::from_chars(offsetText.data(), offsetText.data() + offsetText.size(), offset, 16);

        if (offsetResult.ec != std::errc{})
        {
            failed++;
            continue;
        }

        if (bytesText.size() % 2 != 0)
        {
            failed++;
            continue;
        }

        std::vector<uint8_t> payload;
        payload.reserve(bytesText.size() / 2);

        bool valid = true;
        for (size_t i = 0; i + 1 < bytesText.size(); i += 2)
        {
            const int high = HexNibble(bytesText[i]);
            const int low = HexNibble(bytesText[i + 1]);

            if (high < 0 || low < 0)
            {
                valid = false;
                break;
            }

            payload.push_back(static_cast<uint8_t>((high << 4) | low));
        }

        if (!valid || payload.empty())
        {
            failed++;
            continue;
        }

        const uint32_t address = imageBase + offset;
        memcpy(g_memory.Translate(address), payload.data(), payload.size());
        applied++;
    }

    if (failed == 0)
        LOGF_UTILITY("Applied {} executable patch(es) from mods", applied);
    else
        LOGF_WARNING("Applied {} executable patch(es) from mods ({} invalid line(s))", applied, failed);
}
