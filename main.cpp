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

char papan[3][3];
char pemainSekarang;
int kursorBaris;
int kursorKolom;
int langkah;

int skorX = 0;
int skorO = 0;
int skorSeri = 0;

char namaPemainX[20] = "Pemain X";
char namaPemainO[20] = "Pemain O";

void resetPapan() {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            papan[r][c] = ' ';
        }
    }
    pemainSekarang = 'X';
    kursorBaris = 0;
    kursorKolom = 0;
    langkah = 0;
}

bool cekMenangUntuk(char simbol) {
    for (int i = 0; i < 3; i++) {
        if (papan[i][0] == simbol && papan[i][1] == simbol && papan[i][2] == simbol) return true;
        if (papan[0][i] == simbol && papan[1][i] == simbol && papan[2][i] == simbol) return true;
    }
    if (papan[0][0] == simbol && papan[1][1] == simbol && papan[2][2] == simbol) return true;
    if (papan[0][2] == simbol && papan[1][1] == simbol && papan[2][0] == simbol) return true;
    return false;
}
