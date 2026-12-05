#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include "terminal.h"

#ifdef _WIN32
/* ======================= VERSION WINDOWS ======================= */
#include <windows.h>
#include <conio.h>

void terminal_init(void)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(CP_UTF8);                 /* affichage des symboles */
    if (GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);        /* active les couleurs ANSI */
    }
    printf("\033[?25l");                         /* cache le curseur */
    fflush(stdout);
}

void terminal_fin(void)
{
    printf("\033[0m\033[?25h");
    fflush(stdout);
}

int touche_lue(void)
{
    int c, d;
    if (!_kbhit()) return TOUCHE_AUCUNE;
    c = _getch();
    if (c == 0 || c == 224) {                    /* touche spéciale (flèches) */
        d = _getch();
        switch (d) {
            case 72: return TOUCHE_HAUT;
            case 80: return TOUCHE_BAS;
            case 75: return TOUCHE_GAUCHE;
            case 77: return TOUCHE_DROITE;
        }
        return TOUCHE_AUCUNE;
    }
    return c;
}

void pause_ms(int ms) { Sleep(ms); }

#else
/* ==================== VERSION LINUX / MAC ====================== */
#include <termios.h>
#include <unistd.h>
#include <time.h>

static struct termios ancien;
static int raw_actif = 0;

void terminal_init(void)
{
    if (tcgetattr(STDIN_FILENO, &ancien) == 0) {
        struct termios n = ancien;
        n.c_lflag &= ~(ICANON | ECHO);           /* pas d'ENTER, pas d'écho */
        n.c_cc[VMIN] = 0;                        /* lecture non bloquante */
        n.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &n);
        raw_actif = 1;
    }
    printf("\033[?25l");
    fflush(stdout);
}

void terminal_fin(void)
{
    if (raw_actif) {
        tcsetattr(STDIN_FILENO, TCSANOW, &ancien);
        raw_actif = 0;
    }
    printf("\033[0m\033[?25h");
    fflush(stdout);
}

int touche_lue(void)
{
    unsigned char c, s[2];
    if (read(STDIN_FILENO, &c, 1) <= 0) return TOUCHE_AUCUNE;
    if (c == 27) {                               /* séquence d'échappement */
        if (read(STDIN_FILENO, &s[0], 1) > 0 && s[0] == '[' &&
            read(STDIN_FILENO, &s[1], 1) > 0) {
            switch (s[1]) {
                case 'A': return TOUCHE_HAUT;
                case 'B': return TOUCHE_BAS;
                case 'D': return TOUCHE_GAUCHE;
                case 'C': return TOUCHE_DROITE;
            }
        }
        return TOUCHE_AUCUNE;
    }
    return c;
}

void pause_ms(int ms)
{
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
}
#endif

void ecran_effacer(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}
