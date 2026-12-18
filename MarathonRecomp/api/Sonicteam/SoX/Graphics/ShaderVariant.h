#pragma once

namespace Sonicteam::SoX::Graphics
{
    enum ShaderVariant : uint32_t
    {
        ShaderVariant_Standard,
        ShaderVariant_Skin,
        ShaderVariant_Morph,
        ShaderVariant_NoPointLights,
        ShaderVariant_Skin_NoPointLights,
        ShaderVariant_Morph_NoPointLights,
        ShaderVariant_LightMap,
        ShaderVariant_LightMap_NoPointLights
    };
}
