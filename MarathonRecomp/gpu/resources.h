#pragma once

#include "video.h"

extern std::atomic<uint32_t> g_bufferUploadCount;

uint32_t ComputeTexturePitch(GuestTexture* texture);
GuestTexture* CreateTexture(uint32_t width, uint32_t height, uint32_t depth, uint32_t levels, uint32_t usage, uint32_t format, uint32_t pool, D3DXBRTYPE type);
GuestSurface* CreateSurface(uint32_t width, uint32_t height, uint32_t format, uint32_t multiSample, const D3DXBSURFACE_PARAMETERS* params);
void DestructResource(GuestResource* resource);
uint32_t ReleaseResource(GuestResource* resource);
