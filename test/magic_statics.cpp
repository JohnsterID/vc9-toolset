/* Runtime check of compat/vc9_runtime_stubs.cpp's static-local stubs: each
   function-local static with a dynamic initializer is built exactly once,
   an initializer that throws is retried on the next call, and a second
   thread sees the finished object.  Exit code 0 = pass.
   Build with exceptions (-fexceptions -fcxx-exceptions) and the VC9 CRT. */
#include <stdio.h>
#include <windows.h>

static int g_a = 0, g_b = 0, g_c = 0;
struct Counted { int v; explicit Counted(int* n) : v(++*n * 100) {} };
struct Thrower { int v; Thrower() : v(0) { if (++g_c == 1) throw 1; v = 300; } };

static int get_a() { static Counted s(&g_a); return s.v; }
static int get_b() { static Counted s(&g_b); return s.v; }
static int get_c() { static Thrower s; return s.v; }

static DWORD WINAPI thread_main(LPVOID out) { *(int*)out = get_a() + get_b(); return 0; }

int main() {
    int fails = 0;
    int a1 = get_a(), a2 = get_a(), b1 = get_b(), a3 = get_a();
    if (g_a != 1 || a1 != 100 || a2 != 100 || a3 != 100) { printf("FAIL a: inits=%d values=%d,%d,%d\n", g_a, a1, a2, a3); fails++; }
    if (g_b != 1 || b1 != 100) { printf("FAIL b: inits=%d value=%d\n", g_b, b1); fails++; }
    int c1 = -1;
    try { c1 = get_c(); } catch (int) { c1 = -2; }
    int c2 = get_c(), c3 = get_c();
    if (c1 != -2 || g_c != 2 || c2 != 300 || c3 != 300) { printf("FAIL c (retry after throw): first=%d ctor runs=%d values=%d,%d\n", c1, g_c, c2, c3); fails++; }
    int t = 0;
    HANDLE h = CreateThread(0, 0, thread_main, &t, 0, 0);
    if (!h || WaitForSingleObject(h, 10000) != WAIT_OBJECT_0) { printf("FAIL thread\n"); fails++; }
    else if (t != 200 || g_a != 1 || g_b != 1) { printf("FAIL thread: value=%d inits a=%d b=%d\n", t, g_a, g_b); fails++; }
    if (h) CloseHandle(h);
    printf("%s\n", fails ? "magic statics: FAIL" : "magic statics: PASS");
    return fails;
}
