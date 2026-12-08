#include <array>
#include <iostream>
#include <file.h>
#include <image.h>
#include <xex.h>

struct ShaderHeader {
    be<uint32_t> flags;
    be<uint32_t> virtualSize;
    be<uint32_t> physicalSize;
};

struct ShaderEntry {
    const char* name;
    uint32_t address;
};

// Sonic 06 embedded shader addresses; change as needed for game
constexpr std::array ShaderAddresses = {
    ShaderEntry{.name = "movie_vs.fxo", .address = 0x82062778u},
    ShaderEntry{.name = "movie_hd_ps.fxo", .address = 0x82062868u},
    ShaderEntry{.name = "movie_sd_ps.fxo", .address = 0x82062A30u}
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <default.xex> <output_directory>" << std::endl;
        return 1;
    }
    const auto loadResult = LoadFile(argv[1]);
    if (loadResult.empty())
    {
        std::cerr << "Failed to load XEX file from '" << argv[1] << "'" << std::endl;
        return 1;
    }

    const auto outDir = std::filesystem::path(argv[2]);
    if (!std::filesystem::exists(outDir))
        std::filesystem::create_directories(outDir);
    if (!std::filesystem::is_directory(outDir))
    {
        std::cerr << "Output location '" << argv[2] << "' is not a directory" << std::endl;
        return 1;
    }

    const auto image = Image::ParseImage(loadResult.data(), loadResult.size());
    const auto* data = image.data.get();

    for (auto& entry : ShaderAddresses)
    {
        const auto* shaderData = &data[entry.address - image.base];
        const auto* shaderHeader = reinterpret_cast<const ShaderHeader*>(&data[entry.address - image.base]);
        const auto shaderSize = shaderHeader->virtualSize + shaderHeader->physicalSize;

        if ((shaderHeader->flags & 0xFFFFFF00) != 0x102A1100)
        {
            std::cerr << "Invalid header magic for shader '" << entry.name << "'" << std::endl;
            return 1;
        }

        std::filesystem::path outPath = outDir / entry.name;
        std::ofstream out(outPath, std::ios::binary);
        out.write(reinterpret_cast<const char*>(shaderData), shaderSize);
        out.close();

        if (!out)
        {
            std::cerr << "Failed to create output file '" << entry.name << "'" << std::endl;
            return 1;
        }
    }

    std::cout << "Extraction complete!" << std::endl;
    return 0;
}
