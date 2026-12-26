// Imitates a game that hangs while starting, to check that Barrel stops it.
//   stucktest.exe hang   the main thread waits while another repeats the same memory error forever
//   stucktest.exe busy   the main thread waits while another does real work; must be left alone
#include <windows.h>
#include <cstring>

static LONG WINAPI try_again(EXCEPTION_POINTERS *) { return EXCEPTION_CONTINUE_EXECUTION; }

static DWORD WINAPI hang(void *) {
    *(volatile int *)8 = 1;
    return 0;
}

static DWORD WINAPI busy(void *) {
    for (volatile double x = 1;;) x = x * 1.0000001;
}

int main(int argc, char **argv) {
    bool stuck = argc > 1 && !strcmp(argv[1], "hang");
    AddVectoredExceptionHandler(1, try_again);
    HANDLE thread = CreateThread(nullptr, 0, stuck ? hang : busy, nullptr, 0, nullptr);
    WaitForSingleObject(thread, INFINITE);
}
