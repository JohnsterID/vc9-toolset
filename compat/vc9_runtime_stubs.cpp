/*
 * vc9_runtime_stubs.cpp — Link-time stubs for symbols that modern clang
 *                          emits but the VC9 CRT/C++ runtime lacks.
 *
 * Compile:
 *   clang++ --target=i686-pc-windows-msvc -c vc9_runtime_stubs.cpp
 *
 * Link the resulting .obj alongside your other objects.
 *
 * When to use:
 *   - C programs that only use CRT + Win32 typically don't need this.
 *   - C++ programs (iostream, string, vector, exceptions) almost always do.
 */

extern "C" {

void exit(int status);

/* clang's C++ EH personality references __std_terminate (VC14+ CRT).
   VC9 only ships _terminate / terminate().  Provide a minimal stub. */
void __std_terminate() { exit(1); }

/* Thread-safe static-local initialization (VC14+ CRT, aka "magic statics").
   clang emits calls to these unless -fms-compatibility-version is below 19
   (-U_MSC_VER -D_MSC_VER=1500 changes only the macro).  The stubs are
   single-threaded, like VC9's own static locals; for real multi-threaded
   use, replace them with atomics.

   Code clang emits (MSVC ABI), with the guard at 0 in BSS:
       if (guard > _Init_thread_epoch) {            // not initialised yet
           _Init_thread_header(&guard);
           if (guard == -1) { <init>; _Init_thread_footer(&guard); }
       }
   The VC14 CRT starts every thread's epoch at INT_MIN and gives a finished
   guard a value that is not above it, so later calls skip the block.  An
   epoch of 0 would skip the initializer on the first call and leave the
   object zeroed.

   _Init_thread_epoch MUST be __declspec(thread) because the compiler
   accesses it via TLS (fs:__tls_array + __tls_index + @SECREL32).
   A plain int in .bss would cause the @SECREL32 relocation to read
   from the wrong offset inside the TLS block at runtime.             */
#define VC9_INIT_EPOCH_START (-2147483647 - 1)
__declspec(thread) int _Init_thread_epoch = VC9_INIT_EPOCH_START;
void _Init_thread_header(int* p) { if (*p == 0) *p = -1; }
void _Init_thread_footer(int* p) { *p = VC9_INIT_EPOCH_START; }
void _Init_thread_abort(int* p)  { *p = 0; }

} /* extern "C" */

/* clang 19 and later emit sized delete (C++14 N3778) by default from C++14
   on: the scalar form, and the array form for delete[] of a type with a
   destructor (the array cookie gives the size).  VC9 libs only have the
   unsized overloads.  -fno-sized-deallocation (clang) or /Zc:sizedDealloc-
   (clang-cl) avoids the calls instead.  These forward to the unsized
   operators rather than free(), so a replaced global operator delete still
   receives every block.
   decltype(sizeof(0)) gives unsigned int on x86, unsigned __int64 on x64. */
void operator delete(void* p, decltype(sizeof(0))) noexcept {
    ::operator delete(p);
}
void operator delete[](void* p, decltype(sizeof(0))) noexcept {
    ::operator delete[](p);
}
