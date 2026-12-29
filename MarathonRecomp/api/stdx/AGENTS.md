# api/stdx

Mappings of the original engine's Microsoft STL-derived (`stdx`) containers and helpers:

- `vector.h`, `list.h`, `deque.h`, `map.h`, `set.h`, `basic_string.h`, `string.h`, `wstring.h` — container layouts matching the compiled game.
- `auto_ptr.h`, `xmemory.h`, `xutility.h`, `yvals.h` — allocator/utility macros and `auto_ptr`.
- `compare/string_compare.h` — comparison helper.

These mirror the guest binary's STL ABI (element sizes/types), so do not “modernise” them. See `api/AGENTS.md`.
