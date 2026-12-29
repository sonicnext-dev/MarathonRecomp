# api/lua50

- `lua.h` — minimal mapping of the Lua 5.0 C API/types embedded in the game (used by `LuaNode`, `LuaSystem` and `patches/lua_patches.cpp`).

Only include types actually used by the host/patches; extend with original Lua 5.0 layout details when needed.
