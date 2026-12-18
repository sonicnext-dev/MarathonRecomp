#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/ShaderCommon.h>
#include <Sonicteam/SoX/Graphics/ShaderVariant.h>
#include <Sonicteam/SoX/Graphics/TechniqueFXL.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Graphics
{
    class BoneCommon;
    class MaterialCommon;
    class MatrixCommon;
    class MorphCalculateCommon;
    class MorphCommon;
}

namespace Sonicteam::SoX::Graphics::Common
{
    class Factory
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpCreateMaterialCommon;
            be<uint32_t> fpCreateMatrixCommon;
            be<uint32_t> fpCreateBoneCommon;
            be<uint32_t> fpCreateShaderCommon;
            be<uint32_t> fpCreateTechnique;
            be<uint32_t> fpCreateMorphCommon;
            be<uint32_t> fpCreateMorphCalculateCommon;
            be<uint32_t> fpFunc20;
            be<uint32_t> fpFunc24;
        };

        xpointer<Vftable> m_pVftable;

        MaterialCommon* CreateMaterialCommon()
        {
            return GuestToHostFunction<MaterialCommon*>(m_pVftable->fpCreateMaterialCommon, this);
        }

        MatrixCommon* CreateMatrixCommon()
        {
            return GuestToHostFunction<MatrixCommon*>(m_pVftable->fpCreateMatrixCommon, this);
        }

        BoneCommon* CreateBoneCommon()
        {
            return GuestToHostFunction<BoneCommon*>(m_pVftable->fpCreateBoneCommon, this);
        }

        ShaderCommon* CreateShaderCommon()
        {
            return GuestToHostFunction<ShaderCommon*>(m_pVftable->fpCreateShaderCommon, this);
        }

        TechniqueFXL* CreateTechnique(stdx::string* in_pShaderFilePath, stdx::string* in_pTechniqueName, ShaderVariant in_variant)
        {
            auto result = guest_stack_var<xpointer<TechniqueFXL>>();

            GuestToHostFunction<TechniqueFXL*>(m_pVftable->fpCreateTechnique, result.get(), this, in_pShaderFilePath, in_pTechniqueName, in_variant);

            return *result;
        }

        MorphCommon* CreateMorphCommon()
        {
            return GuestToHostFunction<MorphCommon*>(m_pVftable->fpCreateMorphCommon, this);
        }

        MorphCalculateCommon* CreateMorphCalculateCommon()
        {
            return GuestToHostFunction<MorphCalculateCommon*>(m_pVftable->fpCreateMorphCalculateCommon, this);
        }
    };

    MARATHON_ASSERT_SIZEOF(Factory, 0x04);
}
