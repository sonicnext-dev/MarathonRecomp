# api/lua50

- `lua.h` — minimal mapping of the Lua 5.0 C API/types embedded in the game (used by `LuaNode`, `LuaSystem`, `patches/lua_patches.cpp` and `patches/khronos_lua.cpp`).

The host functions here call the guest's Lua through `GuestToHostFunction`, so the argument lists are the guest's (PowerPC) calling convention: the guest's `lua_CFunction` is `int(lua_State*)` (`r3 = L` in, result count out), and `lua_pushcclosure` (`sub_825D5A30`) takes `(L, fn, n)`. `lua_pushcclosure` was fixed during the Legacy of Solaris port: it had been passing `(L, n)` and dropping `fn`, so closures built from host code could never be called.

`lua_CFunction` and `lua_Chunkreader` are `be<uint32_t>` guest addresses (`lua.h:53-54`). Construct them (`lua_CFunction(0x825D7D50)`); assigning `.value` stores the address unswapped.

Guest layout (Lua 5.0, big-endian): `lua_State` +0x08 `top`, +0x0C `base`, +0x10 `l_G`, +0x14 `ci`, +0x58 `errorJmp`; the panic function is at `l_G + 0x28`. A `TObject` is 16 bytes (`tt` at 0, value at 8). A C closure's function is at +0x0C.

Panics are fatal. `luaD_throw` (`sub_825D9788`) longjmps if `errorJmp` is set, otherwise calls the panic function and then `exit(1)` (`0x826E2798`). `lua_atpanic` is `sub_825D5130`. The mission VM (`sub_8249FB78`, call at 0x8249FBD4) installs `sub_8249EBC8`; `LuaSystem` (`sub_825ED208`, call at 0x825ED288) installs `sub_825ED090`. Both only read the message and return 0, so the process exits. To survive an error, run the code under `lua_pcall` or replace `luaD_throw`/the handler.

Library openers: `lua_open` `sub_825DAAA0`; `luaL_openlibs` `sub_825D9660` (calls `luaopen_base` `sub_825D9538`, then coroutine); `luaopen_table` `sub_825D7D18`; `luaopen_math` `sub_825DB498`; `luaI_openlib` `sub_825D6700`. Their `luaL_reg` tables: base 0x82049050 (25 entries), coroutine 0x82049120 (5), table 0x82048EB8 (8), math 0x82049628 (24). The image has no string library. Which state opens what: comment above the opener in `patches/khronos_lua.cpp` (~3136).

Only include types actually used by the host/patches; extend with original Lua 5.0 layout details when needed.
