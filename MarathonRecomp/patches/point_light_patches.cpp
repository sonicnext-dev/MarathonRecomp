#include <api/Marathon.h>
#include <mod/mod_loader.h>

// "Point Light Fixes" from Legacy of Solaris (Legacy of Solaris - Physics Compatible/Patch.mlua).
//
// The mod's patch script writes three executable patches:
//
//   WriteVirtualBytes(0x824F3F28|"99 4B 02 48 99 4B 00 E5 99 4B 00 F0 4B CA EF 80 60 00 00 00")
//   WriteVirtualBytes(0x82003AD0|"82 4F 3F 3C")
//   WriteVirtualBytes(0x824F3F3C|"81 63 00 0C 39 40 00 00 99 4B 02 48 99 4B 00 E5 99 4B 00 F0 4B D1 52 70")
//
// The intent is to make one of the game's light classes (vtable 0x82003AC0) raise and lower the
// object (0xE5) and terrain (0xF0) point light draw flags together with the light's own active
// byte (0x248), the way the sibling light class at 0x82003A60 already does (0x821A2930 sets
// 0xEF/0xF0/0xE5/0xE3, 0x821A29A0 clears them). Both classes have a two-function pair in their
// vtable:
//
//   +0x08  0x821A2E88  activate:   0x82209190(); [light+0x248] = 1; call [light+0x2C] vtable
//                                  method with f1/f3 = light+0x290/0x294; 0x82208FD0(light)
//   +0x10  0x821A2EF0  deactivate: [light+0x248] = 0; 0x822091C0() (clears 0xEA/0xFA on [this+8])
//
// The script's own edits cannot be applied as written:
//
//   * 0x824F3F28 is not free space. It is inside the light constructor sub_824F2B10, on the
//     "16-byte allocation failed" stub (`mr r4,r31`) that joins the success path at 0x824F3F2C;
//     the block the script writes there jumps into the middle of the activate method
//     (0x821A2EB4), whose first instruction dereferences r31 - zero in that function. The other
//     two writes then replace the constructor's join path (0x824F3F2C-0x824F3F53) with the
//     deactivate replacement, so simply not redirecting 0x82003AD0 does not save it either.
//   * There is no free space in the image to hold the replacement code the 0x82003AD0 table
//     entry is meant to point at.
//
// So the fix is implemented here instead, as host overrides of the two vtable methods, and the
// three script patches are dropped by the port tooling (LoS-Port/tools/port.py,
// DROPPED_EXEC_PATCHES). The extra flag writes only happen when the LoS mod is loaded; without
// it these two functions behave exactly like the original game's.
//
// The overrides reproduce the original instruction sequences rather than calling
// __imp__sub_821A2E88, because the flags have to be raised before the [light+0x2C] vtable call
// and 0x82208FD0, not after they return.

namespace
{
    constexpr const char* kLegacyOfSolarisTitle = "Legacy of Solaris - Physics Compatible";

    constexpr uint32_t kLightActive = 0x248;       // 584
    constexpr uint32_t kLightDrawOnObjects = 0xE5; // 229
    constexpr uint32_t kLightDrawOnTerrain = 0xF0; // 240
    constexpr uint32_t kLightInstance = 0xC;       // [this+0xC] = the light instance (Light*)

    bool IsPointLightFixEnabled()
    {
        // The mod list is complete before the game starts, so this is resolved once.
        static const bool s_enabled = ModLoader::IsModLoaded(kLegacyOfSolarisTitle);
        return s_enabled;
    }
}

// Light class activate (vtable slot +0x08).
PPC_FUNC_IMPL(__imp__sub_821A2E88);
PPC_FUNC(sub_821A2E88)
{
    PPC_FUNC_PROLOGUE();

    if (!IsPointLightFixEnabled())
    {
        __imp__sub_821A2E88(ctx, base);
        return;
    }

    PPCRegister temp{};
    uint32_t ea{};

    // mflr r12
    ctx.r12.u64 = ctx.lr;
    // stw r12,-8(r1)
    PPC_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    // std r31,-16(r1)
    PPC_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    // stwu r1,-96(r1)
    ea = ctx.r1.u32 - 96;
    PPC_STORE_U32(ea, ctx.r1.u32);
    ctx.r1.u32 = ea;
    // mr r31,r3
    ctx.r31.u64 = ctx.r3.u64;
    // bl 0x82209190
    ctx.lr = 0x821A2EA0;
    sub_82209190(ctx, base);
    // lis r11,-32256
    ctx.r11.s64 = -2113929216;
    // li r10,1
    ctx.r10.s64 = 1;
    // lfs f2,3544(r11)
    ctx.fpscr.disableFlushMode();
    temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 3544);
    ctx.f2.f64 = double(temp.f32);
    // lwz r11,12(r31)
    ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
    // stb r10,584(r11)
    PPC_STORE_U8(ctx.r11.u32 + kLightActive, ctx.r10.u8);
    // "Point Light Fixes": raise the object and terrain draw flags with the active byte.
    PPC_STORE_U8(ctx.r11.u32 + kLightDrawOnObjects, ctx.r10.u8);
    PPC_STORE_U8(ctx.r11.u32 + kLightDrawOnTerrain, ctx.r10.u8);
    // lwz r11,12(r31)
    ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
    // addi r3,r11,44
    ctx.r3.s64 = ctx.r11.s64 + 44;
    // lfs f3,660(r11)
    temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 660);
    ctx.f3.f64 = double(temp.f32);
    // lfs f1,656(r11)
    temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 656);
    ctx.f1.f64 = double(temp.f32);
    // lwz r11,0(r3)
    ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
    // lwz r11,0(r11)
    ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
    // mtctr r11
    ctx.ctr.u64 = ctx.r11.u64;
    // bctrl
    ctx.lr = 0x821A2ED4;
    PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    // lwz r3,12(r31)
    ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
    // bl 0x82208fd0
    ctx.lr = 0x821A2EDC;
    sub_82208FD0(ctx, base);
    // addi r1,r1,96
    ctx.r1.s64 = ctx.r1.s64 + 96;
    // lwz r12,-8(r1)
    ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 - 8);
    // mtlr r12
    ctx.lr = ctx.r12.u64;
    // ld r31,-16(r1)
    ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 - 16);
    // blr
    return;
}

// Light class deactivate (vtable slot +0x10) - the method the mod redirects through 0x82003AD0.
PPC_FUNC_IMPL(__imp__sub_821A2EF0);
PPC_FUNC(sub_821A2EF0)
{
    PPC_FUNC_PROLOGUE();

    if (!IsPointLightFixEnabled())
    {
        __imp__sub_821A2EF0(ctx, base);
        return;
    }

    // lwz r11,12(r3)
    ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + kLightInstance);
    // li r10,0
    ctx.r10.s64 = 0;
    // stb r10,584(r11)
    PPC_STORE_U8(ctx.r11.u32 + kLightActive, ctx.r10.u8);
    // "Point Light Fixes": lower the object and terrain draw flags with the active byte.
    PPC_STORE_U8(ctx.r11.u32 + kLightDrawOnObjects, ctx.r10.u8);
    PPC_STORE_U8(ctx.r11.u32 + kLightDrawOnTerrain, ctx.r10.u8);
    // b 0x822091c0
    sub_822091C0(ctx, base);
    return;
}
