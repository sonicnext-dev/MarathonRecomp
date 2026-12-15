#include "guest_device.h"
#include "render_command.h"
#include "video_internal.h"

#include <kernel/function.h>
#include <kernel/memory.h>
#include <user/config.h>

struct IntermediaryUploadAllocator
{
    static constexpr size_t SIZE = 16 * 1024 * 1024;

    std::vector<std::unique_ptr<uint8_t[]>> buffers;
    uint32_t index = 0;
    uint32_t offset = 0;

    uint8_t* allocate(uint32_t size)
    {
        assert(size <= SIZE);

        if (offset + size > SIZE)
        {
            ++index;
            offset = 0;
        }

        if (buffers.size() <= index)
            buffers.resize(index + 1);

        auto& buffer = buffers[index];
        if (buffer == nullptr)
            buffer = std::make_unique_for_overwrite<uint8_t[]>(SIZE);

        auto result = buffer.get() + offset;
        offset += ((size + 0xF) & ~0xF);

        return result;
    }

    uint8_t* allocate(const void* memory, uint32_t size)
    {
        auto result = allocate(size);
        memcpy(result, memory, size);
        return result;
    }

    void reset()
    {
        index = 0;
        offset = 0;
    }
};

static IntermediaryUploadAllocator g_intermediaryUploadAllocator;

void ResetIntermediaryUploadAllocator()
{
    g_intermediaryUploadAllocator.reset();
}

static constexpr D3DXBRENDERSTATETYPE g_implementedRenderStates[] =
{
    D3DXBRS_ZENABLE,
    D3DXBRS_ZWRITEENABLE,
    D3DXBRS_ALPHATESTENABLE,
    D3DXBRS_SRCBLEND,
    D3DXBRS_DESTBLEND,
    D3DXBRS_CULLMODE,
    D3DXBRS_ZFUNC,
    D3DXBRS_ALPHAREF,
    D3DXBRS_ALPHABLENDENABLE,
    D3DXBRS_BLENDOP,
    D3DXBRS_SCISSORTESTENABLE,
    D3DXBRS_SLOPESCALEDEPTHBIAS,
    D3DXBRS_DEPTHBIAS,
    D3DXBRS_SRCBLENDALPHA,
    D3DXBRS_DESTBLENDALPHA,
    D3DXBRS_BLENDOPALPHA,
    D3DXBRS_COLORWRITEENABLE,
    D3DXBRS_STENCILENABLE,
    D3DXBRS_TWOSIDEDSTENCILMODE,
    D3DXBRS_STENCILFAIL,
    D3DXBRS_STENCILZFAIL,
    D3DXBRS_STENCILPASS,
    D3DXBRS_STENCILFUNC,
    D3DXBRS_STENCILREF,
    D3DXBRS_STENCILMASK,
    D3DXBRS_STENCILWRITEMASK,
    D3DXBRS_CCW_STENCILFAIL,
    D3DXBRS_CCW_STENCILZFAIL,
    D3DXBRS_CCW_STENCILPASS,
    D3DXBRS_CCW_STENCILFUNC,
    D3DXBRS_CLIPPLANEENABLE
};

static uint32_t getSetAddress(uint32_t base, int index) {
    uint32_t entryOffset = index * 0xC;
    uint32_t entryAddress = base + entryOffset;
    uint32_t setAddress = entryAddress + sizeof(uint32_t);
    return setAddress;
}

static void SetRenderStateUnimplemented(GuestDevice* device, uint32_t value)
{
    LOGF_WARNING("{:x}\n", value);
}

static uint32_t CreateDevice(uint32_t Adapter, uint32_t DeviceType, void*, uint32_t BehaviorFlags, void* pPresentationParameters, xpointer<void>* ppReturnedDeviceInterface)
{
    GuestDeviceInitialized();

    auto device = g_memory.AllocPhysical<GuestDevice>();
    memset(device, 0, sizeof(*device));

    // Append render state functions to the end of guest function table.
    uint32_t functionOffsetUnimplemented = PPC_CODE_BASE + PPC_CODE_SIZE;
    g_memory.InsertFunction(functionOffsetUnimplemented, HostToGuestFunction<SetRenderStateUnimplemented>);

    uint32_t functionOffset = 0x82B79868;
    for (size_t i = 0; i < std::size(device->setRenderStateFunctions); i++) {
        device->setRenderStateFunctions[i] = functionOffsetUnimplemented;
    }

    // Point implemented states at the game's own setters, which are hooked by address.
    for (auto state : g_implementedRenderStates)
    {
        auto funcOffset = getSetAddress(functionOffset, state / 4);
        uint32_t addr = __builtin_bswap32(*static_cast<uint32_t *>(g_memory.Translate(funcOffset)));
        device->setRenderStateFunctions[state / 4] = addr;
    }

    for (size_t i = 0; i < std::size(device->setSamplerStateFunctions); i++)
        device->setSamplerStateFunctions[i] = *static_cast<uint32_t*>(g_memory.Translate(0x82B79CFC + i * 0xC));

    device->viewport.X = 0;
    device->viewport.Y = 0;
    device->viewport.Width = 1280;
    device->viewport.Height = 720;
    device->viewport.MinZ = 0.0f;
    device->viewport.MaxZ = 1.0f;

    device->refCount = 1;
    *ppReturnedDeviceInterface = device;

    return 0;
}

static uint32_t AddRefDevice(GuestDevice* device)
{
    return ++device->refCount;
}

static uint32_t ReleaseDevice(GuestDevice* device)
{
    uint32_t refCount = --device->refCount;

    if (device->refCount == 0)
        g_memory.FreePhysical(device);

    return refCount;
}

template<D3DXBRENDERSTATETYPE TType>
static void SetRenderState(GuestDevice* device, uint32_t value)
{
    g_renderQueue.enqueue(RenderCommands::SetRenderState
    {
        .type = TType, .value = value
    });
}

static void SetTexture(GuestDevice* device, uint32_t index, GuestTexture* texture)
{
    if (Config::GetPreferredControllerIcons() == EControllerIcons::PlayStation &&
        texture != nullptr && texture->patchedTexture != nullptr)
    {
        texture = texture->patchedTexture.get();
    }

    g_renderQueue.enqueue(RenderCommands::SetTexture
    {
        .index = index, .texture = texture
    });
}

static void SetScissorRect(GuestDevice* device, D3DXBRECT* rect)
{
    g_renderQueue.enqueue(RenderCommands::SetScissorRect
    {
        .left = rect->Left,
        .top = rect->Top,
        .right = rect->Right,
        .bottom = rect->Bottom
    });
}

static void SetVertexDeclaration(GuestDevice* device, GuestVertexDeclaration* vertexDeclaration)
{
    g_renderQueue.enqueue(RenderCommands::SetVertexDeclaration { vertexDeclaration });
    device->vertexDeclaration = g_memory.MapVirtual(vertexDeclaration);
}

static void SetVertexShader(GuestDevice* device, GuestShader* shader)
{
    g_renderQueue.enqueue(RenderCommands::SetVertexShader { shader });
}

static void SetStreamSource(GuestDevice* device, uint32_t index, GuestBuffer* buffer, uint32_t offset, uint32_t stride)
{
    g_renderQueue.enqueue(RenderCommands::SetStreamSource
    {
        .index = index,
        .buffer = buffer,
        .offset = offset,
        .stride = stride
    });
}

static void SetIndices(GuestDevice* device, GuestBuffer* buffer)
{
    g_renderQueue.enqueue(RenderCommands::SetIndices { buffer });
}

static void SetPixelShader(GuestDevice* device, GuestShader* shader)
{
    g_renderQueue.enqueue(RenderCommands::SetPixelShader { shader });
}

static void BeginConditionalSurvey(GuestDevice* device, uint32_t index)
{
    assert(index < CONDITIONAL_SURVEY_MAX && "Invalid conditional survey index.");

    g_renderQueue.enqueue(RenderCommands::SetConditionalSurvey
    {
        .enabled = true, .index = index
    });
}

static void EndConditionalSurvey(GuestDevice* device)
{
    g_renderQueue.enqueue(RenderCommands::SetConditionalSurvey
    {
        .enabled = false, .index = 0
    });
}

static void BeginConditionalRendering(GuestDevice* device, uint32_t index)
{
    assert(index < CONDITIONAL_SURVEY_MAX && "Invalid conditional rendering index.");

    g_renderQueue.enqueue(RenderCommands::SetConditionalRendering
    {
        .enabled = true, .index = index
    });
}

static void EndConditionalRendering(GuestDevice* device)
{
    g_renderQueue.enqueue(RenderCommands::SetConditionalRendering
    {
        .enabled = false, .index = 0
    });
}

static void SetClipPlane(GuestDevice* device, uint32_t index, const be<float>* plane)
{
    if (index != 0)
        return;

    g_renderQueue.enqueue(RenderCommands::SetClipPlane
    {
        .plane = { plane[0].get(), plane[1].get(), plane[2].get(), plane[3].get() }
    });
}

struct LocalRenderCommandQueue
{
    RenderCommand commands[20];
    uint32_t count = 0;

    void enqueue(const RenderCommand& command)
    {
        assert(count < std::size(commands));
        commands[count++] = command;
    }

    void submit()
    {
        g_renderQueue.enqueue_bulk(commands, count);
    }
};

static void FlushRenderStateForMainThread(GuestDevice* device, LocalRenderCommandQueue& queue)
{
    constexpr size_t BOOL_MASK = 0x2ull;
    if ((device->dirtyFlags[3].get() & BOOL_MASK) != 0)
    {
        queue.enqueue(RenderCommands::SetBooleans
        {
            (device->vertexShaderBoolConstants[0].get() & 0xFF) | ((device->pixelShaderBoolConstants[0].get() & 0xFF) << 16)
        });

        device->dirtyFlags[3] = device->dirtyFlags[3].get() & ~BOOL_MASK;
    }

    for (uint32_t i = 0; i < 16; i++)
    {
        const size_t mask = 0x8000000000000000ull >> (i + 20);
        if (device->dirtyFlags[2].get() & mask)
        {
            queue.enqueue(RenderCommands::SetSamplerState
            {
                .index = i,
                .data0 = device->samplerStates[i].data[0],
                .data3 = device->samplerStates[i].data[3],
                .data5 = device->samplerStates[i].data[5]
            });

            device->dirtyFlags[2] = device->dirtyFlags[2].get() & ~mask;
        }
    }

    uint64_t dirtyFlags = device->dirtyFlags[0].get();
    if (dirtyFlags != 0)
    {
        int startRegister = std::countl_zero(dirtyFlags);
        int endRegister = 64 - std::countr_zero(dirtyFlags);

        uint32_t index = startRegister * 16;
        uint32_t size = (endRegister - startRegister) * 64;

        queue.enqueue(RenderCommands::SetVertexShaderConstants
        {
            .memory = g_intermediaryUploadAllocator.allocate(&device->vertexShaderFloatConstants[index], size),
            .index = index,
            .size = size
        });

        device->dirtyFlags[0] = 0;
    }

    dirtyFlags = device->dirtyFlags[1].get();
    if (dirtyFlags != 0)
    {
        int startRegister = std::countl_zero(dirtyFlags);
        int endRegister = std::min(56, 64 - std::countr_zero(dirtyFlags));

        uint32_t index = startRegister * 16;
        uint32_t size = (endRegister - startRegister) * 64;

        queue.enqueue(RenderCommands::SetPixelShaderConstants
        {
            .memory = g_intermediaryUploadAllocator.allocate(&device->pixelShaderFloatConstants[index], size),
            .index = index,
            .size = size
        });

        device->dirtyFlags[1] = 0;
    }
}

static void DrawPrimitive(GuestDevice* device, uint32_t primitiveType, uint32_t startVertex, uint32_t primitiveCount)
{
    LocalRenderCommandQueue queue;
    FlushRenderStateForMainThread(device, queue);

    queue.enqueue(RenderCommands::DrawPrimitive
    {
        .primitiveType = primitiveType,
        .startVertex = startVertex,
        .primitiveCount = primitiveCount
    });

    queue.submit();
}

static void DrawIndexedPrimitive(GuestDevice* device, uint32_t primitiveType, int32_t baseVertexIndex, uint32_t startIndex, uint32_t primCount)
{
    LocalRenderCommandQueue queue;
    FlushRenderStateForMainThread(device, queue);

    queue.enqueue(RenderCommands::DrawIndexedPrimitive
    {
        .primitiveType = primitiveType,
        .baseVertexIndex = baseVertexIndex,
        .startIndex = startIndex,
        .primCount = primCount
    });

    queue.submit();
}

static void DrawPrimitiveUP(GuestDevice* device, uint32_t primitiveType, uint32_t primitiveCount, const void* vertexStreamZeroData, uint32_t vertexStreamZeroStride)
{
    LocalRenderCommandQueue queue;
    FlushRenderStateForMainThread(device, queue);

    queue.enqueue(RenderCommands::DrawPrimitiveUP
    {
        .primitiveType = primitiveType,
        .primitiveCount = primitiveCount,
        .vertexStreamZeroData = g_intermediaryUploadAllocator.allocate(vertexStreamZeroData, primitiveCount * vertexStreamZeroStride),
        .vertexStreamZeroSize = primitiveCount * vertexStreamZeroStride,
        .vertexStreamZeroStride = vertexStreamZeroStride
    });

    queue.submit();
}

static void StretchRect(GuestDevice* device, uint32_t flags, uint32_t, GuestTexture* texture, uint32_t, uint32_t, uint32_t destSliceOrFace)
{
    g_renderQueue.enqueue(RenderCommands::StretchRect
    {
        .flags = flags,
        .texture = texture,
        .destSliceOrFace = destSliceOrFace
    });
}

static void SetDefaultViewport(GuestDevice* device, const GuestSurface* surface)
{
    if (surface != nullptr)
    {
        g_renderQueue.enqueue(RenderCommands::SetViewport
        {
            .x = 0.0f,
            .y = 0.0f,
            .width = float(surface->width),
            .height = float(surface->height),
            .minDepth = 0.0f,
            .maxDepth = 1.0f
        });

        device->viewport.X = 0;
        device->viewport.Y = 0;
        device->viewport.Width = surface->width;
        device->viewport.Height = surface->height;
        device->viewport.MinZ = 0.0f;
        device->viewport.MaxZ = 1.0f;
    }
}

static GuestSurface* GetRenderTarget(GuestDevice* device, uint32_t index)
{
    // Multiple targets are not currently handled.
    if (index != 0)
        return nullptr;

    if (g_backBuffer)
        g_backBuffer->AddRef();

    return g_backBuffer;
}

static GuestSurface* GetDepthStencilSurface(GuestDevice* device)
{
    if (g_depthStencil)
        g_depthStencil->AddRef();

    return g_depthStencil;
}

void SetRenderTarget(GuestDevice* device, uint32_t index, GuestSurface* renderTarget)
{
    if (index == 0)
    {
        g_renderQueue.enqueue(RenderCommands::SetRenderTarget { renderTarget });

        SetDefaultViewport(device, renderTarget);
    }
    else
    {
        // Multiple targets are not currently handled. Make sure any attempt to set them is nullptr.
        assert(renderTarget == nullptr);
    }
}

void SetDepthStencilSurface(GuestDevice* device, GuestSurface* depthStencil)
{
    g_renderQueue.enqueue(RenderCommands::SetDepthStencilSurface { depthStencil });

    SetDefaultViewport(device, depthStencil);
}

static void Clear(GuestDevice* device, uint32_t flags, uint32_t, const be<float>* color, double z, uint32_t stencil)
{
    g_renderQueue.enqueue(RenderCommands::Clear
    {
        .flags = flags,
        .color = { color[0], color[1], color[2], color[3] },
        .z = float(z),
        .stencil = stencil
    });
}

static void SetViewport(GuestDevice* device, const D3DXBVIEWPORT* viewport)
{
    g_renderQueue.enqueue(RenderCommands::SetViewport
    {
         .x = float(viewport->X),
         .y = float(viewport->Y),
         .width = float(viewport->Width),
         .height = float(viewport->Height),
         .minDepth = viewport->MinZ,
         .maxDepth = viewport->MaxZ
     });

    device->viewport.X = viewport->X;
    device->viewport.Y = viewport->Y;
    device->viewport.Width = viewport->Width;
    device->viewport.Height = viewport->Height;
    device->viewport.MinZ = viewport->MinZ;
    device->viewport.MaxZ = viewport->MaxZ;
}

static int BeginShaderConstantF4(GuestDevice* device, uint32_t isPixelShader, uint32_t startRegister, be<uint32_t>* cachedConstantData, be<uint32_t>* writeCombinedConstantData, uint32_t vectorCount)
{
    uint32_t* constants;
    be<uint64_t>* dirtyFlags;

    if (isPixelShader)
    {
        constants = &device->pixelShaderFloatConstants[startRegister * 4];
        dirtyFlags = &device->dirtyFlags[1];
    }
    else
    {
        constants = &device->vertexShaderFloatConstants[startRegister * 4];
        dirtyFlags = &device->dirtyFlags[0];
    }

    const uint32_t addr = g_memory.MapVirtual(constants);
    *cachedConstantData = addr;
    *writeCombinedConstantData = addr;

    const uint32_t startBit = startRegister >> 2;
    const uint32_t endBit = (startRegister + vectorCount - 1) >> 2;
    const uint64_t dirtyFlag = ~0ull << startBit >> startBit >> (63 - endBit) << (63 - endBit);
    *dirtyFlags = dirtyFlags->get() | dirtyFlag;

    return 0;
}

static void SetPredication(GuestDevice* pDevice, uint32_t PredicationMask)
{
    // Unimplemented
}

static void BeginTiling(GuestDevice* pDevice, uint32_t Flags, uint32_t Count, const D3DXBRECT* pTileRects, const void* pClearColor, float ClearZ, uint32_t ClearStencil)
{
    // Unimplemented
}

static void EndTiling(GuestDevice* pDevice, uint32_t ResolveFlags, const D3DXBRECT* pTileRects, const void* pResolveRects, void* pDestTexture, const void* pClearColor, float ClearZ, uint32_t ClearStencil, const void* pParameters)
{
    // Unimplemented
}

static void BeginZPass(GuestDevice* pDevice, uint32_t Flags)
{
    // Unimplemented
}

static void EndZPass(GuestDevice* pDevice)
{
    // Unimplemented
}

static void SetShaderGPRAllocation(GuestDevice* pDevice, uint32_t Flags, uint32_t VertexShaderCount, uint32_t PixelShaderCount)
{
    // Unimplemented
}

static void Swap(GuestDevice* pDevice, GuestTexture* pFrontBuffer, const void* pParameters) {
    Video::Present();
}

GUEST_FUNCTION_HOOK(sub_8253EC98, CreateDevice);

GUEST_FUNCTION_HOOK(sub_8253E948, AddRefDevice);
GUEST_FUNCTION_HOOK(sub_8253EAE0, ReleaseDevice);

GUEST_FUNCTION_HOOK(sub_82541A78, SetRenderState<D3DXBRS_ZENABLE>);
GUEST_FUNCTION_HOOK(sub_82541AC0, SetRenderState<D3DXBRS_ZWRITEENABLE>);
GUEST_FUNCTION_HOOK(sub_82541460, SetRenderState<D3DXBRS_ALPHATESTENABLE>);
GUEST_FUNCTION_HOOK(sub_825415C0, SetRenderState<D3DXBRS_SRCBLEND>);
GUEST_FUNCTION_HOOK(sub_82541650, SetRenderState<D3DXBRS_DESTBLEND>);
GUEST_FUNCTION_HOOK(sub_82541400, SetRenderState<D3DXBRS_CULLMODE>);
GUEST_FUNCTION_HOOK(sub_82541AF0, SetRenderState<D3DXBRS_ZFUNC>);
GUEST_FUNCTION_HOOK(sub_825418C8, SetRenderState<D3DXBRS_ALPHAREF>);
GUEST_FUNCTION_HOOK(sub_825414A0, SetRenderState<D3DXBRS_ALPHABLENDENABLE>);
GUEST_FUNCTION_HOOK(sub_82541530, SetRenderState<D3DXBRS_BLENDOP>);
GUEST_FUNCTION_HOOK(sub_82543ED0, SetRenderState<D3DXBRS_SCISSORTESTENABLE>);
GUEST_FUNCTION_HOOK(sub_82541E90, SetRenderState<D3DXBRS_SLOPESCALEDEPTHBIAS>);
GUEST_FUNCTION_HOOK(sub_82541F58, SetRenderState<D3DXBRS_DEPTHBIAS>);
GUEST_FUNCTION_HOOK(sub_82541750, SetRenderState<D3DXBRS_SRCBLENDALPHA>);
GUEST_FUNCTION_HOOK(sub_825417C0, SetRenderState<D3DXBRS_DESTBLENDALPHA>);
GUEST_FUNCTION_HOOK(sub_825416E0, SetRenderState<D3DXBRS_BLENDOPALPHA>);
GUEST_FUNCTION_HOOK(sub_82542050, SetRenderState<D3DXBRS_COLORWRITEENABLE>);
GUEST_FUNCTION_HOOK(sub_82541B30, SetRenderState<D3DXBRS_STENCILENABLE>);
GUEST_FUNCTION_HOOK(sub_82541B78, SetRenderState<D3DXBRS_TWOSIDEDSTENCILMODE>);
GUEST_FUNCTION_HOOK(sub_82541BE8, SetRenderState<D3DXBRS_STENCILFAIL>);
GUEST_FUNCTION_HOOK(sub_82541C28, SetRenderState<D3DXBRS_STENCILZFAIL>);
GUEST_FUNCTION_HOOK(sub_82541C68, SetRenderState<D3DXBRS_STENCILPASS>);
GUEST_FUNCTION_HOOK(sub_82541BB8, SetRenderState<D3DXBRS_STENCILFUNC>);
GUEST_FUNCTION_HOOK(sub_82541D78, SetRenderState<D3DXBRS_STENCILREF>);
GUEST_FUNCTION_HOOK(sub_82541D98, SetRenderState<D3DXBRS_STENCILMASK>);
GUEST_FUNCTION_HOOK(sub_82541DB8, SetRenderState<D3DXBRS_STENCILWRITEMASK>);
GUEST_FUNCTION_HOOK(sub_82541CC8, SetRenderState<D3DXBRS_CCW_STENCILFAIL>);
GUEST_FUNCTION_HOOK(sub_82541D08, SetRenderState<D3DXBRS_CCW_STENCILZFAIL>);
GUEST_FUNCTION_HOOK(sub_82541D48, SetRenderState<D3DXBRS_CCW_STENCILPASS>);
GUEST_FUNCTION_HOOK(sub_82541C98, SetRenderState<D3DXBRS_CCW_STENCILFUNC>);
GUEST_FUNCTION_HOOK(sub_82541E38, SetRenderState<D3DXBRS_CLIPPLANEENABLE>);

GUEST_FUNCTION_HOOK(sub_8253AC40, SetTexture);
GUEST_FUNCTION_HOOK(sub_82543628, SetScissorRect);

GUEST_FUNCTION_HOOK(sub_825470F8, SetVertexDeclaration);
GUEST_FUNCTION_HOOK(sub_82546EE0, SetVertexShader);
GUEST_FUNCTION_HOOK(sub_82546BD8, SetPixelShader);

GUEST_FUNCTION_HOOK(sub_82543918, SetStreamSource);
GUEST_FUNCTION_HOOK(sub_82543AC8, SetIndices);

GUEST_FUNCTION_HOOK(sub_82558E00, SetPredication);
GUEST_FUNCTION_HOOK(sub_82558F88, BeginTiling);
GUEST_FUNCTION_HOOK(sub_82559480, EndTiling);
GUEST_FUNCTION_HOOK(sub_82559928, BeginZPass);
GUEST_FUNCTION_HOOK(sub_82559C18, EndZPass);

GUEST_FUNCTION_HOOK(sub_82636BF8, BeginConditionalSurvey);
GUEST_FUNCTION_HOOK(sub_82636C08, EndConditionalSurvey);
GUEST_FUNCTION_HOOK(sub_82636C10, BeginConditionalRendering);
GUEST_FUNCTION_HOOK(sub_82636C18, EndConditionalRendering);

GUEST_FUNCTION_HOOK(sub_82543CF0, SetClipPlane);

GUEST_FUNCTION_HOOK(sub_826FEC28, DrawPrimitive);
GUEST_FUNCTION_HOOK(sub_826FF030, DrawIndexedPrimitive);
GUEST_FUNCTION_HOOK(sub_826FE5C0, DrawPrimitiveUP);

GUEST_FUNCTION_HOOK(sub_825575B8, StretchRect);

GUEST_FUNCTION_HOOK(sub_82543B58, GetRenderTarget);
GUEST_FUNCTION_HOOK(sub_82543BA0, GetDepthStencilSurface);
GUEST_FUNCTION_HOOK(sub_82543EE0, SetRenderTarget);
GUEST_FUNCTION_HOOK(sub_82544210, SetDepthStencilSurface);

GUEST_FUNCTION_HOOK(sub_82555B30, Clear);

GUEST_FUNCTION_HOOK(sub_825436F0, SetViewport);

GUEST_FUNCTION_HOOK(sub_825466E8, BeginShaderConstantF4);

GUEST_FUNCTION_HOOK(sub_82547278, SetShaderGPRAllocation);

GUEST_FUNCTION_HOOK(sub_825586B0, Swap);
