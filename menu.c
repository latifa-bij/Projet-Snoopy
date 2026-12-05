#include <stdio.h>
#include "menu.h"
#include "terminal.h"

/* ---------------------------------------------------------------
   APPARENCE DU MENU (modifiable)
   --------------------------------------------------------------- */
#define NB_CHOIX   6
#define COULEUR_TITRE  "\033[1;93m"   /* jaune gras */
#define COULEUR_CADRE  "\033[96m"     /* cyan clair */
#define SURBRILLANCE   "\033[1;30;103m" /* texte noir sur fond jaune */
#define RAZ            "\033[0m"

/* Textes des choix (sans accents pour que l'alignement reste exact) */
static const char *LIBELLES[NB_CHOIX] = {
    "1. REGLES DU JEU",
    "2. JOUER  (nouveau jeu)",
    "3. CHARGER UNE PARTIE",
    "4. MOT DE PASSE",
    "5. SCORES",
    "6. QUITTER"
};

/* Dessine tout le menu. IN : selection -> indice du choix surligné (0 à 5) */
static void dessiner_menu(int selection)
{
    printf("\033[H\n");
    printf("   " COULEUR_CADRE "\xE2\x95\x94" );
    for (int i = 0; i < 36; i++) printf("\xE2\x95\x90");
    printf("\xE2\x95\x97" RAZ "\033[K\n");

    printf("   " COULEUR_CADRE "\xE2\x95\x91" RAZ COULEUR_TITRE
           "       LA REVANCHE DE SNOOPY        " RAZ COULEUR_CADRE "\xE2\x95\x91" RAZ "\033[K\n");
    printf("   " COULEUR_CADRE "\xE2\x95\x91" RAZ "        \033[97m\xE2\x98\xBA\033[0m  "
           "\033[93m\xE2\x99\xAB \xE2\x99\xAB \xE2\x99\xAB\033[0m  \033[91m\xE2\x97\x8F\033[0m"
           "                 " COULEUR_CADRE "\xE2\x95\x91" RAZ "\033[K\n");

    printf("   " COULEUR_CADRE "\xE2\x95\xA0");
    for (int i = 0; i < 36; i++) printf("\xE2\x95\x90");
    printf("\xE2\x95\xA3" RAZ "\033[K\n");

    for (int i = 0; i < NB_CHOIX; i++) {
        printf("   " COULEUR_CADRE "\xE2\x95\x91" RAZ);
        if (i == selection) printf(SURBRILLANCE " \xE2\x96\xB6 %-32s " RAZ, LIBELLES[i]);
        else                printf("   %-32s ", LIBELLES[i]);
        printf(COULEUR_CADRE "\xE2\x95\x91" RAZ "\033[K\n");
    }

    printf("   " COULEUR_CADRE "\xE2\x95\x9A");
    for (int i = 0; i < 36; i++) printf("\xE2\x95\x90");
    printf("\xE2\x95\x9D" RAZ "\033[K\n\n");
    printf("   Fleches haut/bas + ENTREE, ou tape 1 a 6\033[K\n");
    fflush(stdout);
}

int menu_principal(void)
{
    int selection = 1;          /* "JOUER" est présélectionné */
    int t, fini = 0;

    terminal_init();
    ecran_effacer();
    dessiner_menu(selection);

    while (!fini) {
        t = touche_lue();
        if (t == TOUCHE_HAUT || t == 'z' || t == 'Z') {
            selection = (selection + NB_CHOIX - 1) % NB_CHOIX;
            dessiner_menu(selection);
        } else if (t == TOUCHE_BAS || t == 's' || t == 'S') {
            selection = (selection + 1) % NB_CHOIX;
            dessiner_menu(selection);
        } else if (t >= '1' && t <= '0' + NB_CHOIX) {
            selection = t - '1';        /* choix direct par le chiffre */
            fini = 1;
        } else if (t == '\r' || t == '\n') {
            fini = 1;                   /* ENTREE valide le choix surligné */
        }
        pause_ms(30);
    }
    terminal_fin();
    return selection + 1;
}

void afficher_page(const char *titre, const char *corps)
{
    terminal_init();
    ecran_effacer();
    printf("\n  " COULEUR_TITRE "=== %s ===" RAZ "\n\n%s\n\n", titre, corps);
    printf("  (appuie sur une touche pour revenir au menu)\n");
    fflush(stdout);
    pause_ms(300);
    while (touche_lue() != TOUCHE_AUCUNE) { }   /* vide les touches en attente */
    while (touche_lue() == TOUCHE_AUCUNE) pause_ms(30);
    terminal_fin();
}
