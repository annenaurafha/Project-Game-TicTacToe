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

void animasiLoading() {
    clear();
    refresh();

    int startY = 4, startX = 8;
    mvprintw(startY, startX, "+----------------------------------------+");
    mvprintw(startY + 1, startX, "|        * XOX ARENA TERMINAL *          |");
    mvprintw(startY + 2, startX, "+----------------------------------------+");
    mvprintw(startY + 4, startX + 2, "Memuat Modul Permainan...");
    mvprintw(startY + 6, startX + 2, "[                    ]");
    refresh();

    for (int i = 1; i <= 20; i++) {
        if (has_colors()) attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(startY + 6, startX + 3 + i, "=");
        if (has_colors()) attroff(COLOR_PAIR(2) | A_BOLD);

        mvprintw(startY + 8, startX + 12, "[%3d%%]", i * 5);
        refresh();
        JEDA_MS(35);
    }

    JEDA_MS(250);
    clear();
    refresh();
}


void inputNamaPemain() {
    clear();
    refresh();

    int startY = 3, startX = 6;
    mvprintw(startY, startX,     "+--------------------------------------------------+");
    mvprintw(startY + 1, startX, "|             === IDENTITAS PEMAIN ===             |");
    mvprintw(startY + 2, startX, "+--------------------------------------------------+");
    mvprintw(startY + 3, startX, "|                                                  |");
    mvprintw(startY + 4, startX, "|                                                  |");
    mvprintw(startY + 5, startX, "|                                                  |");
    mvprintw(startY + 6, startX, "+--------------------------------------------------+");
    refresh();

    curs_set(1);
    echo();

    mvprintw(startY + 3, startX + 4, "Masukkan Nama Pemain X : ");
    refresh();
    
    int curY, curX;
    getyx(stdscr, curY, curX);
    move(curY, curX);
    getnstr(namaPemainX, 15);
    if (strlen(namaPemainX) == 0) strcpy(namaPemainX, "Pemain X");

    mvprintw(startY + 5, startX + 4, "Masukkan Nama Pemain O : ");
    refresh();
    move(startY + 5, startX + 28);
    getnstr(namaPemainO, 15);
    if (strlen(namaPemainO) == 0) strcpy(namaPemainO, "Pemain O");

    noecho();
    curs_set(0);
    clear();
    refresh();
}

int tampilkanMenuUtama() {
    timeout(-1);
    int pilihan = 0;

    while (true) {
        clear();
        int maksY, maksX;
        getmaxyx(stdscr, maksY, maksX);

        if (maksY < 15 || maksX < 56) {
            mvprintw(0, 0, "Perbesar terminal (min 56x15). Tekan Q keluar.");
            refresh();
            int ch = getch();
            if (ch == 'q' || ch == 'Q') return 2;
            continue;
        }

        int startY = 2, startX = 4;
        mvprintw(startY, startX,     "+------------------------------------------------+");
        mvprintw(startY + 1, startX, "|               === XOX ARENA ===                |");
        mvprintw(startY + 2, startX, "+------------------------------------------------+");
        mvprintw(startY + 3, startX, "             Yang Kalah Jangan Marah              ");
        mvprintw(startY + 4, startX, "+------------------------------------------------+");
        mvprintw(startY + 5, startX, "|                                                |");
        mvprintw(startY + 6, startX, "|                                                |");
        mvprintw(startY + 7, startX, "+------------------------------------------------+");
        mvprintw(startY + 8, startX, "|  Gunakan Panah Atas/Bawah & Enter untuk Pilih  |");
        mvprintw(startY + 9, startX, "+------------------------------------------------+");

        if (pilihan == 0) attron(A_REVERSE | A_BOLD);
        mvprintw(startY + 5, startX + 4, " > [1] Mulai Permainan Baru (2 Pemain) ");
        if (pilihan == 0) attroff(A_REVERSE | A_BOLD);

        if (pilihan == 1) attron(A_REVERSE | A_BOLD);
        mvprintw(startY + 6, startX + 4, " > [2] Keluar Permainan                ");
        if (pilihan == 1) attroff(A_REVERSE | A_BOLD);

        refresh();

        int ch = getch();
        if (ch == 'q' || ch == 'Q') {
            return 2;
        } else if (ch == KEY_UP || ch == KEY_DOWN) {
            pilihan = 1 - pilihan;
        } else if (ch == '1') {
            return 1;
        } else if (ch == '2') {
            return 2;
        } else if (ch == '\n' || ch == KEY_ENTER || ch == 13 || ch == ' ') {
            return pilihan + 1;
        }
    }
}
