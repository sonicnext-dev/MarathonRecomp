#include "aspect_ratio_patches.h"
#include "camera_patches.h"
#include "khronos_lua.h"

inline void InitPatches()
{
    AspectRatioPatches::Init();
    CameraPatches::Init();
    KhronosLua::Init();
}
