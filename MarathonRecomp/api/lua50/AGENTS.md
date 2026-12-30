# api/lua50

- `lua.h` — minimal mapping of the Lua 5.0 C API/types embedded in the game (used by `LuaNode`, `LuaSystem`, `patches/lua_patches.cpp` and `patches/khronos_lua.cpp`).

The host functions here call the guest's Lua through `GuestToHostFunction`, so the argument lists are the guest's (PowerPC) calling convention: the guest's `lua_CFunction` is `void(lua_State*)` with `r3 = L`, and `lua_pushcclosure` takes `(L, fn, n)`. `lua_pushcclosure` was fixed during the Legacy of Solaris port — it had been passing `(L, n)` and dropping `fn`, so closures built from host code could never be called.

Only include types actually used by the host/patches; extend with original Lua 5.0 layout details when needed.
