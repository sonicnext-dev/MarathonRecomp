# api/Sonicteam/RenderAction

Mapped render-action command objects — small classes each representing a device-state change or render pass, executed by the render process:

- State commands: `SetBlendMode`, `SetCullMode`, `LockBlendMode`, `LockCullMode`, `LockZMode`, `SetZMode`, `SetAutoZPass`, `SetDepthTextures`, `SetStencil*`, `SetColorWriteEnable`, `SetClip`, `SetScissorRect`, `SetScissorTest`, `SetViewport`, `ResetViewport`, `ResetScissorRect`, `ResetRenderStates`, `SetCurrentScreen`, `SetScreen`, `SetFrameBufferObject`, `SetShaderGPRAllocation`, `SetTexture`, `SetConstantShader`, `SetViewport`, `SetFovY`, `SetReflectionTextures`, `SetCSMTextures`, `SetUserClipPlaneEnable`.
- Pass commands: `ClearRenderTarget`, `ColorFill`, `CopyTexture`, `Resolve`, `Capture`, `ApplyBloom`, `MakeBloom`, `ApplySceneParams`, `ApplyDevice`, `AutoSetAspect`, `Movie`, `Rasterize`, `RasterizeBurnoutBlur`, `PrepareCalculateCSM`, `RunCommandBuffer`, `CallbackData`.

Aspect-ratio/CSD patches interact with several of these; see `api/AGENTS.md`.
