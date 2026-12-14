#include "guest_convert.h"
#include "video.h"

RenderBlend ConvertBlendMode(uint32_t blendMode)
{
    switch (blendMode)
    {
    case D3DXBBLEND_ZERO:
        return RenderBlend::ZERO;
    case D3DXBBLEND_ONE:
        return RenderBlend::ONE;
    case D3DXBBLEND_SRCCOLOR:
        return RenderBlend::SRC_COLOR;
    case D3DXBBLEND_INVSRCCOLOR:
        return RenderBlend::INV_SRC_COLOR;
    case D3DXBBLEND_SRCALPHA:
        return RenderBlend::SRC_ALPHA;
    case D3DXBBLEND_INVSRCALPHA:
        return RenderBlend::INV_SRC_ALPHA;
    case D3DXBBLEND_DESTCOLOR:
        return RenderBlend::DEST_COLOR;
    case D3DXBBLEND_INVDESTCOLOR:
        return RenderBlend::INV_DEST_COLOR;
    case D3DXBBLEND_DESTALPHA:
        return RenderBlend::DEST_ALPHA;
    case D3DXBBLEND_INVDESTALPHA:
        return RenderBlend::INV_DEST_ALPHA;
    default:
        assert(false && "Invalid blend mode");
        return RenderBlend::ZERO;
    }
}

RenderBlendOperation ConvertBlendOp(uint32_t blendOp)
{
    switch (blendOp)
    {
    case D3DXBBLENDOP_ADD:
        return RenderBlendOperation::ADD;
    case D3DXBBLENDOP_SUBTRACT:
        return RenderBlendOperation::SUBTRACT;
    case D3DXBBLENDOP_REVSUBTRACT:
        return RenderBlendOperation::REV_SUBTRACT;
    case D3DXBBLENDOP_MIN:
        return RenderBlendOperation::MIN;
    case D3DXBBLENDOP_MAX:
        return RenderBlendOperation::MAX;
    default:
        assert(false && "Unknown blend operation");
        return RenderBlendOperation::ADD;
    }
}

RenderComparisonFunction ConvertCompareFunc(uint32_t compareFunc)
{
    switch (compareFunc)
    {
    case D3DXBCMP_NEVER:
        return RenderComparisonFunction::NEVER;
    case D3DXBCMP_LESS:
        return RenderComparisonFunction::LESS;
    case D3DXBCMP_EQUAL:
        return RenderComparisonFunction::EQUAL;
    case D3DXBCMP_LESSEQUAL:
        return RenderComparisonFunction::LESS_EQUAL;
    case D3DXBCMP_GREATER:
        return RenderComparisonFunction::GREATER;
    case D3DXBCMP_NOTEQUAL:
        return RenderComparisonFunction::NOT_EQUAL;
    case D3DXBCMP_GREATEREQUAL:
        return RenderComparisonFunction::GREATER_EQUAL;
    case D3DXBCMP_ALWAYS:
        return RenderComparisonFunction::ALWAYS;
    default:
        assert(false && "Unknown comparison function");
        return RenderComparisonFunction::NEVER;
    }
}

RenderStencilOp ConvertStencilOp(uint32_t stencilOp)
{
    switch (stencilOp)
    {
    case D3DXBSTENCILOP_KEEP:
        return RenderStencilOp::KEEP;
    case D3DXBSTENCILOP_ZERO:
        return RenderStencilOp::ZERO;
    case D3DXBSTENCILOP_REPLACE:
        return RenderStencilOp::REPLACE;
    case D3DXBSTENCILOP_INCRSAT:
        return RenderStencilOp::INCREMENT_AND_CLAMP;
    case D3DXBSTENCILOP_DECRSAT:
        return RenderStencilOp::DECREMENT_AND_CLAMP;
    case D3DXBSTENCILOP_INVERT:
        return RenderStencilOp::INVERT;
    case D3DXBSTENCILOP_INCR:
        return RenderStencilOp::INCREMENT_AND_WRAP;
    case D3DXBSTENCILOP_DECR:
        return RenderStencilOp::DECREMENT_AND_WRAP;
    default:
        assert(false && "Unknown stencil op");
        return RenderStencilOp::KEEP;
    }
}

RenderFormat ConvertFormat(uint32_t format)
{
    switch (format)
    {
    case D3DXBFMT_A16B16G16R16F:
    case D3DXBFMT_A16B16G16R16F_2:
    case D3DXBFMT_A16B16G16R16F_EXPAND:
        return RenderFormat::R16G16B16A16_FLOAT;
    case D3DXBFMT_LIN_A8R8G8B8:
        return RenderFormat::B8G8R8A8_UNORM;
    case D3DXBFMT_A8B8G8R8:
    case D3DXBFMT_A8R8G8B8:
    case D3DXBFMT_X8R8G8B8:
    case D3DXBFMT_LE_X8R8G8B8:
        return RenderFormat::R8G8B8A8_UNORM;
    case D3DXBFMT_R32F:
        return RenderFormat::R32_FLOAT;
    case D3DXBFMT_D24FS8:
    case D3DXBFMT_D24S8:
        return RenderFormat::D32_FLOAT_S8_UINT;
    case D3DXBFMT_G16R16F:
    case D3DXBFMT_G16R16F_2:
        return RenderFormat::R16G16_FLOAT;
    case D3DXBFMT_INDEX16:
        return RenderFormat::R16_UINT;
    case D3DXBFMT_INDEX32:
        return RenderFormat::R32_UINT;
    case D3DXBFMT_A8:
    case D3DXBFMT_L8:
    case D3DXBFMT_L8_2:
        return RenderFormat::R8_UNORM;
    case D3DXBFMT_DXT1:
        return RenderFormat::BC1_UNORM;
    case D3DXBFMT_DXT4:
        return RenderFormat::BC3_UNORM;
    default:
        LOGFN_ERROR("Unknown format from guest: {:d}\n", (uint32_t)format);
        __builtin_trap();
        return RenderFormat::UNKNOWN;
    }
}

RenderTextureAddressMode ConvertTextureAddressMode(size_t value)
{
    switch (value)
    {
    case D3DXBTADDRESS_WRAP:
        return RenderTextureAddressMode::WRAP;
    case D3DXBTADDRESS_MIRROR:
        return RenderTextureAddressMode::MIRROR;
    case D3DXBTADDRESS_CLAMP:
        return RenderTextureAddressMode::CLAMP;
    case D3DXBTADDRESS_MIRRORONCE:
        return RenderTextureAddressMode::MIRROR_ONCE;
    case D3DXBTADDRESS_BORDER:
        return RenderTextureAddressMode::BORDER;
    default:
        assert(false && "Unknown texture address mode");
        return RenderTextureAddressMode::UNKNOWN;
    }
}

RenderFilter ConvertTextureFilter(uint32_t value)
{
    switch (value)
    {
    case D3DXBTEXF_POINT:
    case D3DXBTEXF_NONE:
        return RenderFilter::NEAREST;
    case D3DXBTEXF_LINEAR:
        return RenderFilter::LINEAR;
    default:
        assert(false && "Unknown texture filter");
        return RenderFilter::UNKNOWN;
    }
}

RenderBorderColor ConvertBorderColor(uint32_t value)
{
    switch (value)
    {
    case 0:
        return RenderBorderColor::TRANSPARENT_BLACK;
    case 1:
        return RenderBorderColor::OPAQUE_WHITE;
    default:
        assert(false && "Unknown border color");
        return RenderBorderColor::UNKNOWN;
    }
}

RenderPrimitiveTopology ConvertPrimitiveType(uint32_t primitiveType)
{
    switch (primitiveType)
    {
    case D3DXBPT_POINTLIST:
        return RenderPrimitiveTopology::POINT_LIST;
    case D3DXBPT_LINELIST:
        return RenderPrimitiveTopology::LINE_LIST;
    case D3DXBPT_LINESTRIP:
        return RenderPrimitiveTopology::LINE_STRIP;
    case D3DXBPT_TRIANGLELIST:
    case D3DXBPT_QUADLIST:
        return RenderPrimitiveTopology::TRIANGLE_LIST;
    case D3DXBPT_TRIANGLESTRIP:
        return RenderPrimitiveTopology::TRIANGLE_STRIP;
    case D3DXBPT_TRIANGLEFAN:
        return RenderPrimitiveTopology::TRIANGLE_FAN;
    default:
        assert(false && "Unknown primitive type");
        return RenderPrimitiveTopology::UNKNOWN;
    }
}

const char* ConvertDeclUsage(uint32_t usage)
{
    switch (usage)
    {
    case D3DXBDECLUSAGE_POSITION:
        return "POSITION";
    case D3DXBDECLUSAGE_BLENDWEIGHT:
        return "BLENDWEIGHT";
    case D3DXBDECLUSAGE_BLENDINDICES:
        return "BLENDINDICES";
    case D3DXBDECLUSAGE_NORMAL:
        return "NORMAL";
    case D3DXBDECLUSAGE_PSIZE:
        return "PSIZE";
    case D3DXBDECLUSAGE_TEXCOORD:
        return "TEXCOORD";
    case D3DXBDECLUSAGE_TANGENT:
        return "TANGENT";
    case D3DXBDECLUSAGE_BINORMAL:
        return "BINORMAL";
    case D3DXBDECLUSAGE_TESSFACTOR:
        return "TESSFACTOR";
    case D3DXBDECLUSAGE_POSITIONT:
        return "POSITIONT";
    case D3DXBDECLUSAGE_COLOR:
        return "COLOR";
    case D3DXBDECLUSAGE_FOG:
        return "FOG";
    case D3DXBDECLUSAGE_DEPTH:
        return "DEPTH";
    case D3DXBDECLUSAGE_SAMPLE:
        return "SAMPLE";
    default:
        assert(false && "Unknown usage");
        return "UNKNOWN";
    }
}

RenderFormat ConvertDeclType(uint32_t type)
{
    switch (type)
    {
    case D3DXBDECLTYPE_FLOAT1:
        return RenderFormat::R32_FLOAT;
    case D3DXBDECLTYPE_FLOAT2:
        return RenderFormat::R32G32_FLOAT;
    case D3DXBDECLTYPE_FLOAT3:
        return RenderFormat::R32G32B32_FLOAT;
    case D3DXBDECLTYPE_FLOAT4:
        return RenderFormat::R32G32B32A32_FLOAT;
    case D3DXBDECLTYPE_D3DCOLOR:
        return RenderFormat::B8G8R8A8_UNORM;
    case D3DXBDECLTYPE_UBYTE4:
    case D3DXBDECLTYPE_UBYTE4_2:
        return RenderFormat::R8G8B8A8_UINT;
    case D3DXBDECLTYPE_SHORT2:
        return RenderFormat::R16G16_SINT;
    case D3DXBDECLTYPE_SHORT4:
        return RenderFormat::R16G16B16A16_SINT;
    case D3DXBDECLTYPE_UBYTE4N:
    case D3DXBDECLTYPE_UBYTE4N_2:
        return RenderFormat::R8G8B8A8_UNORM;
    case D3DXBDECLTYPE_SHORT2N:
        return RenderFormat::R16G16_SNORM;
    case D3DXBDECLTYPE_SHORT4N:
        return RenderFormat::R16G16B16A16_SNORM;
    case D3DXBDECLTYPE_USHORT2N:
        return RenderFormat::R16G16_UNORM;
    case D3DXBDECLTYPE_USHORT4N:
        return RenderFormat::R16G16B16A16_UNORM;
    case D3DXBDECLTYPE_UINT1:
    case D3DXBDECLTYPE_DEC3N_2:
    case D3DXBDECLTYPE_DEC3N_3:
        return RenderFormat::R32_UINT;
    case D3DXBDECLTYPE_FLOAT16_2:
        return RenderFormat::R16G16_FLOAT;
    case D3DXBDECLTYPE_FLOAT16_4:
        return RenderFormat::R16G16B16A16_FLOAT;
    default:
        assert(false && "Unknown type");
        return RenderFormat::UNKNOWN;
    }
}
