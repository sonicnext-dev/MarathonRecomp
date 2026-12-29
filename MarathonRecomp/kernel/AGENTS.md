# kernel

Emulation of the Xbox 360 kernel (`xboxkrnl.exe`), XAM (`xam.xex`), XDM and guest memory/filesystem services. Host implementations replace the recompiled guest functions.

- `xboxkrnl.cpp` — kernel exports: threads/synchronisation (`KeWaitForSingleObject`, `KeWaitForMultipleObjects`, `NtCreateThread`/`ExCreateThread`, events, semaphores, TLS, critical regions), timers/performance counters, RTL string conversion, `Nt*` file API glue, `XexGetProcedureAddress`, `XexLoadImage` (stub: can't load a second PowerPC image, needed by the Khronos mod), misc no-op stubs.
- `xam.cpp` — XAM exports: content enumeration/creation (`XamContentCreateEnumerator`, `XamContentCreateEx`, `XamContentClose`), notifications (`XamNotify*`, `XNotifyGetNext`), message boxes, input queries, user/system info. Uses the content registry defined in `xam.h`.
- `xdm.cpp` / `xdm.h` — guest kernel object/handle system (`KernelObject`, `CreateKernelObject`, `GetKernelObject`, `GetKernelHandle`, `DestroyKernelObject`, `IsKernelObject`) plus Xbox 360/Windows type and constant definitions (status codes, memory flags, file flags) used on non-Windows builds. `GuestThreadHandle`, events and semaphores derive from `KernelObject`.
- `memory.cpp` / `memory.h` — `Memory` (global `g_memory`): one flat host allocation backing guest physical memory; O1Heap for physical allocations; virtual reservation/commit bitmaps; `Translate`/`MapVirtual` between guest offsets and host pointers; guest function lookup/insertion (`PPC_LOOKUP_FUNC`).
- `misc.cpp` — hooks for recompiled CRT/misc functions (`memcpy`, `memmove`, `memset`, `cexit`, timing, output debug string).
- `io/file_system.cpp` / `file_system.h` — guest file I/O, path/case resolution, virtual content roots, mod include directories, file handle mapping.
- `function.h` — host↔guest ABI machinery: `ArgTranslator`, `GuestToHostFunction<T>`, `HostToGuestFunction`, `GUEST_FUNCTION_HOOK(subroutine, function)`; handles big-endian and float register conventions.
- `xdbf.h` — Xbox DataBase File (XDBF) wrapper for reading the XEX's resource section (e.g. embedded data).

Notes:

- Guest addresses are 32-bit offsets into `g_memory.base`; never dereference a guest pointer directly without `Translate`.
- `GuestToHostFunction` builds a temporary `PPCContext` using the current thread's `r1`/`r13`/`fpscr`, so guest calls must run with a valid context (`cpu/guest_thread.h`).
- New kernel exports are normally added as `PPC_FUNC(sub_...)` overrides or plain functions hooked via `GUEST_FUNCTION_HOOK` and `kernel/function.h`.
