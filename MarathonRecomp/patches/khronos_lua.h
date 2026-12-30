#pragma once

// Host implementation of the Khronos modding framework's Lua API.
//
// Legacy of Solaris and its physics mods are written against Khronos, which
// ships its API as a secondary executable (mods/*/Core.xex) that the game loads
// with XexLoadImage. MarathonRecomp does not execute a second guest image, so
// the parts of the Khronos API the scripts actually call are provided here
// instead: the native primitives are host functions (registered in the
// recompiler's indirect-call table so the guest Lua VM can call them) and the
// object model on top of them is a Lua chunk executed in every Lua state the
// game creates.
//
// See patches/AGENTS.md and docs/khronos_lua.md.

namespace KhronosLua
{
    // Registers the host-side primitives. Must run once, after g_memory exists.
    void Init();
}
