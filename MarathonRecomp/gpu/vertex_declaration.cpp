#include "vertex_declaration.h"
#include "guest_convert.h"

#include <kernel/function.h>
#include <kernel/memory.h>
#include <xxHashMap.h>

static Mutex g_vertexDeclarationMutex;
static xxHashMap<GuestVertexDeclaration*> g_vertexDeclarations;

GuestVertexDeclaration* CreateVertexDeclarationWithoutAddRef(D3DXBVERTEXELEMENT* vertexElements)
{
    size_t vertexElementCount = 0;
    auto vertexElement = vertexElements;

    while (vertexElement->Stream != 0xFF && vertexElement->Type != D3DXBDECLTYPE_UNUSED)
    {
        vertexElement->Padding = 0;
        ++vertexElement;
        ++vertexElementCount;
    }

    vertexElement->Padding = 0; // Clear the padding in D3DDECL_END()

    std::lock_guard lock(g_vertexDeclarationMutex);

    XXH64_hash_t hash = XXH3_64bits(vertexElements, vertexElementCount * sizeof(D3DXBVERTEXELEMENT));
    auto& vertexDeclaration = g_vertexDeclarations[hash];

    if (vertexDeclaration == nullptr)
    {
        vertexDeclaration = g_memory.AllocPhysical<GuestVertexDeclaration>();
        vertexDeclaration->type = D3DXBRTYPE_VERTEXDECLARATION;
        vertexDeclaration->hash = hash;

        static std::vector<RenderInputElement> inputElements;
        inputElements.clear();

        struct Location
        {
            uint32_t usage;
            uint32_t usageIndex;
            uint32_t location;
        };

        // Should match the locations defined in XenosRecomp.
        constexpr Location locations[] =
        {
            { D3DXBDECLUSAGE_POSITION, 0, 0 },
            { D3DXBDECLUSAGE_POSITION, 1, 1 },
            { D3DXBDECLUSAGE_POSITION, 2, 2 },
            { D3DXBDECLUSAGE_POSITION, 3, 3 },
            { D3DXBDECLUSAGE_NORMAL, 0, 4 },
            { D3DXBDECLUSAGE_NORMAL, 1, 5 },
            { D3DXBDECLUSAGE_NORMAL, 2, 6 },
            { D3DXBDECLUSAGE_NORMAL, 3, 7 },
            { D3DXBDECLUSAGE_TANGENT, 0, 8 },
            { D3DXBDECLUSAGE_TANGENT, 1, 9 },
            { D3DXBDECLUSAGE_TANGENT, 2, 10 },
            { D3DXBDECLUSAGE_TANGENT, 3, 11 },
            { D3DXBDECLUSAGE_BINORMAL, 0, 12 },
            { D3DXBDECLUSAGE_TEXCOORD, 0, 13 },
            { D3DXBDECLUSAGE_TEXCOORD, 1, 14 },
            { D3DXBDECLUSAGE_TEXCOORD, 2, 15 },
            { D3DXBDECLUSAGE_TEXCOORD, 3, 16 },
            { D3DXBDECLUSAGE_COLOR, 0, 17 },
            { D3DXBDECLUSAGE_BLENDINDICES, 0, 18 },
            { D3DXBDECLUSAGE_BLENDWEIGHT, 0, 19 },
        };

        vertexElement = vertexElements;
        while (vertexElement->Stream != 0xFF && vertexElement->Type != D3DXBDECLTYPE_UNUSED)
        {
            uint32_t resolvedLocation = ~0;
            for (auto& location : locations)
            {
                if (location.usage == vertexElement->Usage && location.usageIndex == vertexElement->UsageIndex)
                {
                    resolvedLocation = location.location;
                    break;
                }
            }

            if (resolvedLocation == ~0)
            {
                // Bound but not used by any guest shaders.
                ++vertexElement;
                continue;
            }

            auto& inputElement = inputElements.emplace_back();
            inputElement.semanticName = ConvertDeclUsage(vertexElement->Usage);
            inputElement.semanticIndex = vertexElement->UsageIndex;
            inputElement.location = resolvedLocation;
            inputElement.format = ConvertDeclType(vertexElement->Type);
            inputElement.slotIndex = vertexElement->Stream;
            inputElement.alignedByteOffset = vertexElement->Offset;

            switch (vertexElement->Usage)
            {
            case D3DXBDECLUSAGE_NORMAL:
                switch (vertexElement->Type)
                {
                case D3DXBDECLTYPE_SHORT2:
                case D3DXBDECLTYPE_SHORT4:
                case D3DXBDECLTYPE_SHORT2N:
                case D3DXBDECLTYPE_SHORT4N:
                case D3DXBDECLTYPE_USHORT2N:
                case D3DXBDECLTYPE_USHORT4N:
                case D3DXBDECLTYPE_FLOAT16_2:
                case D3DXBDECLTYPE_FLOAT16_4:
                    vertexDeclaration->swappedNormals |= 1 << vertexElement->UsageIndex;
                    break;
                }

                break;
            case D3DXBDECLUSAGE_BINORMAL:
                switch (vertexElement->Type)
                {
                case D3DXBDECLTYPE_SHORT2:
                case D3DXBDECLTYPE_SHORT4:
                case D3DXBDECLTYPE_SHORT2N:
                case D3DXBDECLTYPE_SHORT4N:
                case D3DXBDECLTYPE_USHORT2N:
                case D3DXBDECLTYPE_USHORT4N:
                case D3DXBDECLTYPE_FLOAT16_2:
                case D3DXBDECLTYPE_FLOAT16_4:
                    vertexDeclaration->swappedBinormals |= 1 << vertexElement->UsageIndex;
                    break;
                }

                break;
            case D3DXBDECLUSAGE_TANGENT:
                switch (vertexElement->Type)
                {
                case D3DXBDECLTYPE_SHORT2:
                case D3DXBDECLTYPE_SHORT4:
                case D3DXBDECLTYPE_SHORT2N:
                case D3DXBDECLTYPE_SHORT4N:
                case D3DXBDECLTYPE_USHORT2N:
                case D3DXBDECLTYPE_USHORT4N:
                case D3DXBDECLTYPE_FLOAT16_2:
                case D3DXBDECLTYPE_FLOAT16_4:
                    vertexDeclaration->swappedTangents |= 1 << vertexElement->UsageIndex;
                    break;
                }

                break;
            case D3DXBDECLUSAGE_BLENDWEIGHT:
                switch (vertexElement->Type)
                {
                case D3DXBDECLTYPE_SHORT2:
                case D3DXBDECLTYPE_SHORT4:
                case D3DXBDECLTYPE_SHORT2N:
                case D3DXBDECLTYPE_SHORT4N:
                case D3DXBDECLTYPE_USHORT2N:
                case D3DXBDECLTYPE_USHORT4N:
                case D3DXBDECLTYPE_FLOAT16_2:
                case D3DXBDECLTYPE_FLOAT16_4:
                    vertexDeclaration->swappedBlendWeights |= 1 << vertexElement->UsageIndex;
                    break;
                }

                break;

            case D3DXBDECLUSAGE_TEXCOORD:
                switch (vertexElement->Type)
                {
                case D3DXBDECLTYPE_SHORT2:
                case D3DXBDECLTYPE_SHORT4:
                case D3DXBDECLTYPE_SHORT2N:
                case D3DXBDECLTYPE_SHORT4N:
                case D3DXBDECLTYPE_USHORT2N:
                case D3DXBDECLTYPE_USHORT4N:
                case D3DXBDECLTYPE_FLOAT16_2:
                case D3DXBDECLTYPE_FLOAT16_4:
                    vertexDeclaration->swappedTexcoords |= 1 << vertexElement->UsageIndex;
                    break;
                }

                break;
            }

            vertexDeclaration->vertexStreams[vertexElement->Stream] = true;

            ++vertexElement;
        }

        auto addInputElement = [&](uint32_t usage, uint32_t usageIndex)
            {
                uint32_t location = ~0;

                for (auto& alsoLocation : locations)
                {
                    if (alsoLocation.usage == usage && alsoLocation.usageIndex == usageIndex)
                    {
                        location = alsoLocation.location;
                        break;
                    }
                }

                assert(location != ~0);

                for (auto& inputElement : inputElements)
                {
                    if (inputElement.location == location)
                        return;
                }

                auto format = RenderFormat::R32_FLOAT;
                switch (usage)
                {
                case D3DXBDECLUSAGE_NORMAL:
                case D3DXBDECLUSAGE_TANGENT:
                case D3DXBDECLUSAGE_BINORMAL:
                case D3DXBDECLUSAGE_BLENDINDICES:
                    format = RenderFormat::R32G32B32_FLOAT;
                    break;
                }

                inputElements.emplace_back(ConvertDeclUsage(usage), usageIndex, location, format, 15, 0);
            };

        // Assign any unbound usages to null buffer slot.
        for (auto& location : locations)
        {
            addInputElement(location.usage, location.usageIndex);
        }

        vertexDeclaration->inputElements = std::make_unique<RenderInputElement[]>(inputElements.size());
        std::ranges::copy(inputElements, vertexDeclaration->inputElements.get());

        vertexDeclaration->vertexElements = std::make_unique<D3DXBVERTEXELEMENT[]>(vertexElementCount + 1);
        std::copy(vertexElements, vertexElements + vertexElementCount + 1, vertexDeclaration->vertexElements.get());

        vertexDeclaration->inputElementCount = uint32_t(inputElements.size());
        vertexDeclaration->vertexElementCount = vertexElementCount + 1;
    }

    vertexDeclaration->AddRef();
    return vertexDeclaration;
}

static GuestVertexDeclaration* CreateVertexDeclaration(D3DXBVERTEXELEMENT* vertexElements)
{
    auto vertexDeclaration = CreateVertexDeclarationWithoutAddRef(vertexElements);
    vertexDeclaration->AddRef();
    return vertexDeclaration;
}

static void GetVertexDeclaration(const GuestVertexDeclaration* vertexDeclaration, D3DXBVERTEXELEMENT* vertexElements, be<uint32_t>* count)
{
    uint32_t numElements = vertexDeclaration->vertexElementCount;
    uint32_t capacity = *count;

    *count = numElements;

    if (vertexElements != nullptr)
        memcpy(vertexElements, vertexDeclaration->vertexElements.get(), std::min(numElements, capacity) * sizeof(D3DXBVERTEXELEMENT));
}

GuestVertexDeclaration* FindVertexDeclaration(XXH64_hash_t hash)
{
    std::lock_guard lock(g_vertexDeclarationMutex);
    return g_vertexDeclarations[hash];
}

GUEST_FUNCTION_HOOK(sub_82547118, CreateVertexDeclaration);
GUEST_FUNCTION_HOOK(sub_825471F8, GetVertexDeclaration);
