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

#ifdef _WIN32
    #include <mmsystem.h>
#endif

void mulaiMusik() {
#ifdef _WIN32
    PlaySoundA("lagu.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
#endif
}

void stopMusik() {
#ifdef _WIN32
    PlaySoundA(NULL, NULL, 0);
#endif
}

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

void gambarPapan(const char* pesan) {
    erase();

    int maksY, maksX;
    getmaxyx(stdscr, maksY, maksX);

    if (maksY < 20 || maksX < 72) {
        mvprintw(0, 0, "Terminal terlalu kecil! Perbesar (min 72x20).");
        refresh();
        return;
    }

    const char* teksLengkap = " *** ARENA XOX GANDI|RAYA|ANNE *** ";
    int panjangTeks = strlen(teksLengkap);
    int lebarKotak = 55;
    
    int offset = (clock() / 200) % panjangTeks;
    char bufferRunning[100] = "";
    
    for (int i = 0; i < lebarKotak; i++) {
        bufferRunning[i] = teksLengkap[(offset + i) % panjangTeks];
    }
    bufferRunning[lebarKotak] = '\0';

    if (has_colors()) attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(1, 4, "%s", bufferRunning);
    if (has_colors()) attroff(COLOR_PAIR(1) | A_BOLD);

    int boardY = 3, boardX = 4;
    mvprintw(boardY, boardX,     "+---------------------------+");
    mvprintw(boardY + 1, boardX, "|                           |");
    mvprintw(boardY + 2, boardX, "|                           |");
    mvprintw(boardY + 3, boardX, "|                           |");
    mvprintw(boardY + 4, boardX, "|                           |");
    mvprintw(boardY + 5, boardX, "|                           |");
    mvprintw(boardY + 6, boardX, "|                           |");
    mvprintw(boardY + 7, boardX, "|                           |");
    mvprintw(boardY + 8, boardX, "+---------------------------+");

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            int y = boardY + 1 + (r * 2);
            int x = boardX + 3 + (c * 8);

            bool terpilih = (r == kursorBaris && c == kursorKolom);
            if (terpilih) attron(A_REVERSE | A_BOLD);

            if (papan[r][c] == 'X') {
                if (has_colors()) attron(COLOR_PAIR(1) | A_BOLD);
                mvprintw(y, x, "[ X ]");
                if (has_colors()) attroff(COLOR_PAIR(1) | A_BOLD);
            } else if (papan[r][c] == 'O') {
                if (has_colors()) attron(COLOR_PAIR(2) | A_BOLD);
                mvprintw(y, x, "[ O ]");
                if (has_colors()) attroff(COLOR_PAIR(2) | A_BOLD);
            } else {
                mvprintw(y, x, "[ . ]");
            }

            if (terpilih) attroff(A_REVERSE | A_BOLD);
        }
    }

    int scoreY = 3, scoreX = 35;
    mvprintw(scoreY, scoreX,     "+----------------------------------+");
    mvprintw(scoreY + 1, scoreX, "|          INFORMASI SKOR          |");
    mvprintw(scoreY + 2, scoreX, "+----------------------------------+");
    mvprintw(scoreY + 3, scoreX, "| Pemain X (%-10s) : %-3d       |", namaPemainX, skorX);
    mvprintw(scoreY + 4, scoreX, "| Pemain O (%-10s) : %-3d       |", namaPemainO, skorO);
    mvprintw(scoreY + 5, scoreX, "| Hasil Seri                 : %-3d |", skorSeri);
    mvprintw(scoreY + 6, scoreX, "+----------------------------------+");

    int ctrlY = 13, ctrlX = 4;
    mvprintw(ctrlY, ctrlX,     "+---------------------------------------------------------------+");
    mvprintw(ctrlY + 1, ctrlX, "| [Panah] Gerak | [Spasi/Enter] Pilih | [R] Ronde Baru          |");
    mvprintw(ctrlY + 2, ctrlX, "|               |                     | [M] Menu  | [Q] Keluar  |");
    mvprintw(ctrlY + 3, ctrlX, "+---------------------------------------------------------------+");

    mvprintw(18, 4, "Giliran : ");
    if (pemainSekarang == 'X') {
        if (has_colors()) attron(COLOR_PAIR(1) | A_BOLD);
        printw("[%s - X]", namaPemainX);
        if (has_colors()) attroff(COLOR_PAIR(1) | A_BOLD);
    } else {
        if (has_colors()) attron(COLOR_PAIR(2) | A_BOLD);
        printw("[%s - O]", namaPemainO);
        if (has_colors()) attroff(COLOR_PAIR(2) | A_BOLD);
    }

    mvprintw(19, 4, "Status  : %-60s", pesan);
    refresh();
}

bool prosesLangkah(int r, int c, const char*& pesan, bool& rondeSelesai) {
    if (papan[r][c] != ' ') {
        pesan = "Kotak sudah terisi! Pilih kotak kosong lain.";
        return false;
    }

    papan[r][c] = pemainSekarang;
    langkah++;

    if (cekMenangUntuk(pemainSekarang)) {
        rondeSelesai = true;
        if (pemainSekarang == 'X') {
            skorX++;
            pesan = "LUAR BIASA! PEMAIN X MENANG! Tekan R atau M.";
        } else {
            skorO++;
            pesan = "SELAMAT! PEMAIN O MENANG! Tekan R atau M.";
        }
        return true;
    }

    if (langkah == 9) {
        rondeSelesai = true;
        skorSeri++;
        pesan = "PERMAINAN SERI! Tidak ada yang menang. Tekan R atau M.";
        return true;
    }

    pemainSekarang = (pemainSekarang == 'X') ? 'O' : 'X';
    pesan = "Silakan pilih langkah selanjutnya.";
    return true;
}

int main() {
    srand((unsigned int)time(NULL));

    if (initscr() == NULL) return 1;

    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
    }

    mulaiMusik();
    
    animasiLoading();

    bool programJalan = true;
    while (programJalan) {
        int pilihanMenu = tampilkanMenuUtama();

        if (pilihanMenu == 1) {
            inputNamaPemain();
            resetPapan();

            bool selesaiRonde = false;
            const char* pesan = "Gunakan tombol panah untuk navigasi papan.";

            while (!selesaiRonde) {
                gambarPapan(pesan);

                
                timeout(150); 
                int ch = getch();

                if (ch == ERR) {
                    continue; 
                }

                if (ch == 'q' || ch == 'Q') {
                    programJalan = false;
                    break;
                }

                if (ch == 'm' || ch == 'M') {
                    break; 
                }

                if (ch == 'r' || ch == 'R') {
                    resetPapan();
                    pesan = "Ronde baru dimulai! Giliran X.";
                    continue;
                }

                if (cekMenangUntuk('X') || cekMenangUntuk('O') || langkah == 9) {
                    pesan = "Ronde selesai! Tekan R (Ronde Baru), M (Menu), atau Q (Keluar).";
                    continue;
                }

                switch (ch) {
                    case KEY_UP:
                        kursorBaris = (kursorBaris + 2) % 3;
                        pesan = "Kursor bergerak ke atas.";
                        break;
                    case KEY_DOWN:
                        kursorBaris = (kursorBaris + 1) % 3;
                        pesan = "Kursor bergerak ke bawah.";
                        break;
                    case KEY_LEFT:
                        kursorKolom = (kursorKolom + 2) % 3;
                        pesan = "Kursor bergerak ke kiri.";
                        break;
                    case KEY_RIGHT:
                        kursorKolom = (kursorKolom + 1) % 3;
                        pesan = "Kursor bergerak ke kanan.";
                        break;
                    case ' ':
                    case KEY_ENTER:
                    case 10:
                    case 13:
                        {
                            bool rondeSelesaiTemp = false;
                            prosesLangkah(kursorBaris, kursorKolom, pesan, rondeSelesaiTemp);
                        }
                        break;
                    default:
                        pesan = "Tekan tombol panah, spasi/enter, atau R/M/Q.";
                        break;
                }
            }
        } else {
            programJalan = false;
        }
    }

    stopMusik();

    endwin();
    return 0;
}
