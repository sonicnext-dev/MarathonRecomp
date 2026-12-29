# api/boost

Minimal mapping of the Boost subset used by the original engine: smart pointers (`shared_ptr`, `weak_ptr`, `scoped_ptr`, `scoped_array`, `shared_array`, `smart_ptr`, `enable_shared_from_this`, `checked_delete`, `noncopyable`, `throw_exception`) and `detail/shared_count`.

These are compatibility declarations reflecting the game's `stdx`/Boost-era types (header-only .hpp). Keep them layout-compatible with the original (reference-counted control block layouts), since guest objects and host code share them.
