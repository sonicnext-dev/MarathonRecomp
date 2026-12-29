# cpu

Guest (PowerPC) execution support.

- `guest_thread.{h,cpp}` — `GuestThreadContext` (per-thread `PPCContext` + stack), `GuestThreadParams`, `GuestThreadHandle` (a kernel object usable with `KeWaitForSingleObject`), and `GuestThread::Start` / `GetCurrentThreadId` / `SetLastError`. Spawns a host thread that executes recompiled guest functions; also hooks `XSetThreadProcessor`.
- `ppc_context.h` — thread-local `PPCContext*` accessor (`GetPPCContext`, `SetPPCContext`). Generated code stores the active context here.
- `guest_stack_var.h` — RAII helper that allocates a temporary on the *guest* stack (moves `r1`); strictly local-variable use (returning it leaks guest stack).

Notes:

- `GuestThreadContext` initialises the PPC registers/stack and sets up the TLS pointer; `GuestThread::Start` returns to the entry point after setup.
- `CURRENT_THREAD_HANDLE` (`uint32_t(-2)`) identifies the current thread in kernel calls.
- Host↔guest call translation and `PPCContext` are defined in `kernel/function.h` and the generated `ppc_context.h` (from XenonRecomp).
