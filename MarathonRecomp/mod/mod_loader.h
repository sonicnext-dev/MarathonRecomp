#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

// A guest path split into its root ("game", "save", ...) and the rest.
//
// Guest paths normally arrive as "game:\\xenon\\archives\\player.arc", but the
// guest CRT also hands over "game:/khronos_config.lua" and
// "game://khronos_config.lua" (Lua's dofile builds the latter and resolves the
// file through fopen). All three forms must reach the same file: the relative
// part is normalised to forward slashes with no leading, duplicate or trailing
// separators, so it can be joined onto a mod or game directory safely.
struct GuestPath
{
    bool rooted{};
    std::string_view root;
    std::string relative;
};

inline GuestPath SplitGuestPath(std::string_view path)
{
    GuestPath result;

    const size_t colon = path.find(':');
    if (colon != std::string_view::npos && colon + 1 < path.size() &&
        (path[colon + 1] == '\\' || path[colon + 1] == '/'))
    {
        result.rooted = true;
        result.root = path.substr(0, colon);
        path.remove_prefix(colon + 2);
    }

    for (char c : path)
    {
        if (c == '\\' || c == '/')
        {
            if (!result.relative.empty() && result.relative.back() != '/')
                result.relative += '/';
        }
        else
        {
            result.relative += c;
        }
    }

    while (!result.relative.empty() && result.relative.back() == '/')
        result.relative.pop_back();

    return result;
}

struct ModLoader
{
    static inline bool s_isLogTypeConsole;

    static inline std::filesystem::path s_saveFilePath;

    static inline std::filesystem::path s_modsDirectory;
    
    static std::filesystem::path ResolvePath(std::string_view path);

    static std::vector<std::filesystem::path>* GetIncludeDirectories(size_t modIndex);

    static size_t GetModCount();

    // True when a loaded mod has this exact [Details] Title.
    static bool IsModLoaded(std::string_view title);

    static void Init();

    // Applies the byte patches recorded by mod patch scripts (patch.mlua) to the
    // loaded game image, using image-relative offsets (virtual address - base).
    // Data patches take effect immediately; code patches only take effect when
    // the executable was recompiled from a patched image.
    static void ApplyExecutablePatches(uint32_t imageBase);
};
