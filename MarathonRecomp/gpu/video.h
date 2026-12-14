#pragma once

// Enable to show debug stats related to async pipeline compiles and cache misses.
//#define ASYNC_PSO_DEBUG
// Enable to store uncached pipelines and vertex declarations to "pso_caching.txt" in the game's user directory.
//#define PSO_CACHING
// Enable to also output cached pipelines to "pso_caching.txt" to get a full set.
//#define PSO_CACHING_CLEANUP

#include <plume_render_interface.h>
#include <os/logger.h>
#include <cstdint>
#include <d3dxb.h>

#define LOAD_ZSTD_TEXTURE(name) LoadTexture(decompressZstd(name, name##_uncompressed_size).get(), name##_uncompressed_size)

static inline constexpr uint32_t PITCH_ALIGNMENT = 0x100;
static inline constexpr uint32_t PLACEMENT_ALIGNMENT = 0x200;

using namespace plume;

enum class RenderTargetType
{
    FrameBuffer,
    PostEffect,
    PostEffectAfter
};

struct Video
{
    static inline uint32_t s_viewportWidth;
    static inline uint32_t s_viewportHeight;

    static inline bool s_needsResize;
    static inline bool s_needsShadowMapResize = true;

    // TODO: unspaghettify.
    static RenderDevice* GetRenderDevice();
    static void ExecuteCopyCommandList(const std::function<void(RenderCommandList*)>& function);

    static void EnqueueImGuiDraw(const std::function<void()>& in_rEvent);
    static bool CreateHostDevice(const char *sdlVideoDriver, bool graphicsApiRetry);
    static void WaitOnSwapChain();
    static void Present();
    static bool Resize(uint32_t width, uint32_t height);
    static void StartPipelinePrecompilation();
    static void WaitForGPU();
    static void ComputeViewportDimensions();
    static bool RestoreCachedRenderTarget(std::string_view name, const RenderTargetType type);
    static void BeginCpuFrame();
    static void EndCpuFrame();
};

enum class Backend
{
    VULKAN,
    D3D12,
    METAL
};

enum
{
    TEXTURE_DESCRIPTOR_NULL_TEXTURE_2D,
    TEXTURE_DESCRIPTOR_NULL_TEXTURE_2D_ARRAY,
    TEXTURE_DESCRIPTOR_NULL_TEXTURE_CUBE,
    TEXTURE_DESCRIPTOR_NULL_COUNT
};

struct TextureDescriptorAllocator
{
    Mutex mutex;
    uint32_t capacity = TEXTURE_DESCRIPTOR_NULL_COUNT;
    std::vector<uint32_t> freed;

    uint32_t allocate()
    {
        std::lock_guard lock(mutex);

        uint32_t value;
        if (!freed.empty())
        {
            value = freed.back();
            freed.pop_back();
        }
        else
        {
            value = capacity;
            ++capacity;
        }

        return value;
    }

    void free(uint32_t value)
    {
        assert(value != NULL);
        std::lock_guard lock(mutex);
        freed.push_back(value);
    }
};

extern TextureDescriptorAllocator g_textureDescriptorAllocator;
extern std::unique_ptr<RenderDescriptorSet> g_textureDescriptorSet;

struct GuestSamplerState
{
    be<uint32_t> data[6];
};

struct GuestDevice
{
    be<uint64_t> dirtyFlags[5]; // 0x0 + 0x28

    xpointer<void> ringBuffer[3]; // 0x28 + 0xC

    be<uint32_t> refCount; // 0x34 + 0x4

    be<uint32_t> setRenderStateFunctions[0x61]; // 0x38 + 0x184
    uint32_t setSamplerStateFunctions[0x14]; // 0x1BC + 0x50

    uint8_t padding20C[0x1F4]; // 0x20C + 0x1F4

    GuestSamplerState samplerStates[0x20]; // 0x400 + 0x300

    uint32_t vertexShaderFloatConstants[0x400]; // 0x700 + 0x1000
    uint32_t pixelShaderFloatConstants[0x400]; // 0x1700 + 0x1000

    be<uint32_t> vertexShaderBoolConstants[0x4]; // 0x2700 + 0x10
    be<uint32_t> pixelShaderBoolConstants[0x4]; // 0x2710 + 0x10

    uint8_t padding2720[0x5F0]; // 0x2720 + 0x5F0
    be<uint32_t> vertexDeclaration; // 0x2D10 + 0x4
    uint8_t padding2D14[0x344]; // 0x2D14 + 0x344
    D3DXBVIEWPORT viewport; // 0x3058 + 0x18
    uint8_t padding3070[0x1F90]; // 0x3070 + 0x1F90
};

static_assert(sizeof(GuestDevice) == 0x5000);

struct GuestResource
{
    be<D3DXBRTYPE> type = D3DXBRTYPE_NONE;
    be<uint32_t> refCount = 1;

    uint32_t AddRef()
    {
        std::atomic_ref atomicRef(refCount.value);

        uint32_t originalValue, incrementedValue;
        do
        {
            originalValue = refCount.value;
            incrementedValue = ByteSwap(ByteSwap(originalValue) + 1);
        } while (!atomicRef.compare_exchange_weak(originalValue, incrementedValue));

        return incrementedValue;
    }

    uint32_t Release()
    {
        std::atomic_ref atomicRef(refCount.value);

        uint32_t originalValue, decrementedValue;
        do
        {
            originalValue = refCount.value;
            decrementedValue = ByteSwap(ByteSwap(originalValue) - 1);
        } while (!atomicRef.compare_exchange_weak(originalValue, decrementedValue));

        // Normally we are supposed to release here, so only use this
        // function when you know you won't be the one destructing it.
        return decrementedValue;
    }
};

struct GuestBaseTexture : GuestResource
{
    std::unique_ptr<RenderTexture> textureHolder;
    RenderTexture* texture = nullptr;
    std::unique_ptr<RenderTextureView> textureView;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t guestFormat = 0;
    RenderFormat format = RenderFormat::UNKNOWN;
    uint32_t descriptorIndex = 0;
    RenderTextureLayout layout = RenderTextureLayout::UNKNOWN;
};

// Texture/VolumeTexture
struct GuestTexture : GuestBaseTexture
{
    uint32_t depth = 0;
    uint32_t mipLevels = 1;
    RenderTextureViewDimension viewDimension = RenderTextureViewDimension::UNKNOWN;
    void* mappedMemory = nullptr;
    ankerl::unordered_dense::map<uint32_t, std::unique_ptr<RenderFramebuffer>> framebuffers;
    std::vector<std::unique_ptr<RenderTextureView>> framebufferViews;
    std::unique_ptr<GuestTexture> patchedTexture;
    struct GuestSurface* sourceSurface = nullptr;
    ankerl::unordered_dense::set<GuestSurface*> sliceSurfaces;
};

// VertexBuffer/IndexBuffer
struct GuestBuffer : GuestResource
{
    std::unique_ptr<RenderBuffer> buffer;
    void* mappedMemory = nullptr;
    uint32_t dataSize = 0;
    RenderFormat format = RenderFormat::UNKNOWN;
    uint32_t guestFormat = 0;
    bool lockedReadOnly = false;
};

// RenderTarget/DepthStencil
struct GuestSurface : GuestBaseTexture
{
    uint32_t multiSampleType = 0;
    RenderSampleCounts sampleCount = RenderSampleCount::COUNT_1;
    ankerl::unordered_dense::map<const RenderTexture*, std::unique_ptr<RenderFramebuffer>> framebuffers;
    ankerl::unordered_dense::map<GuestTexture*, uint32_t> destinationTextures;
    struct SurfaceVariant* variant = nullptr;
    GuestTexture* sliceTexture = nullptr;
    uint32_t slice = 0;
};

struct GuestVertexDeclaration : GuestResource
{
    XXH64_hash_t hash = 0;
    std::unique_ptr<RenderInputElement[]> inputElements;
    std::unique_ptr<D3DXBVERTEXELEMENT[]> vertexElements;
    uint32_t inputElementCount = 0;
    uint32_t vertexElementCount = 0;
    uint32_t swappedTexcoords = 0;
    uint32_t swappedNormals = 0;
    uint32_t swappedBinormals = 0;
    uint32_t swappedTangents = 0;
    uint32_t swappedBlendWeights = 0;
    bool hasR11G11B10Normal = false;
    bool vertexStreams[16]{};
    uint32_t indexVertexStream = 0;
};

// VertexShader/PixelShader
struct GuestShader : GuestResource
{
    Mutex mutex;
    std::unique_ptr<RenderShader> shader;
    struct ShaderCacheEntry* shaderCacheEntry = nullptr;
    ankerl::unordered_dense::map<uint32_t, std::unique_ptr<RenderShader>> linkedShaders;
#ifdef MARATHON_RECOMP_D3D12
    std::vector<ComPtr<IDxcBlob>> shaderBlobs;
    ComPtr<IDxcBlobEncoding> libraryBlob;
#endif
#ifdef ASYNC_PSO_DEBUG
    std::string name = "";
#endif
};

extern std::unique_ptr<GuestTexture> LoadTexture(const uint8_t* data, size_t dataSize, RenderComponentMapping componentMapping = RenderComponentMapping());

extern void VideoConfigValueChangedCallback(const class IConfigDef* config);
