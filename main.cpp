#include <ncurses/ncurses.h>
#include <cstdlib>
#include <ctime>
#include <cstring>

#ifdef _WIN32
    #include <windows.h>
    #define JEDA_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define JEDA_MS(ms) usleep((ms) * 1000)
#endif
