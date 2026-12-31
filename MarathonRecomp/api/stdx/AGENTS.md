# api/stdx

Mappings of the original engine's Microsoft STL-derived (`stdx`) containers and helpers:

- `vector.h`, `list.h`, `deque.h`, `map.h`, `set.h`, `basic_string.h`, `string.h`, `wstring.h` — container layouts matching the compiled game.
- `auto_ptr.h`, `xmemory.h`, `xutility.h`, `yvals.h` — allocator/utility macros and `auto_ptr`.
- `compare/string_compare.h` — comparison helper.

These mirror the guest binary's STL ABI (element sizes/types), so do not “modernise” them. See `api/AGENTS.md`.

`map.h` compares keys with `std::less<Key>`. For `xpointer<T>` keys that converts to host pointers and compares addresses, while game maps keyed by `xpointer<const char>` (e.g. `CProject::m_Scenes`) are ordered by string contents. Do not search such a map through `map.h`; walk it with a string compare. Layout: map `{_Myproxy 0, _Myhead 4, _Mysize 8}`, root is `_Myhead->_Parent`, and an empty tree has root == head. Node: `_Left` 0, `_Parent` 4, `_Right` 8, key 0x0C, value 0x10 (for 4-byte key/value), `_Color` / `_Isnil` after the pair.
