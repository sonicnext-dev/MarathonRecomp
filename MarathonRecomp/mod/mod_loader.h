#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string_view>
#include <vector>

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
