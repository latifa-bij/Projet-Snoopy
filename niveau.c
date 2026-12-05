#include <stdio.h>
#include "niveau.h"

/* Caractère affiché pour un identifiant donné.
   Pour utiliser les caractères ANSI 850 du sujet, remplacer par
   par exemple 0x03 (coeur), 0xDB (carré)... */
static char symbole(char id)
{
    switch (id) {
        case VIDE:       return ' ';
        case CASSABLE:   return '#';
        case FLECHE:     return '>';
        case PIEGE:      return 'X';
        case INVINCIBLE: return '@';
        case CLIGNOTANT: return 'o';
        case POUSSABLE:  return '=';
        case SNOOPY:     return 'S';
        case BALLE:      return '*';
        case OISEAU:     return 'B';
        default:         return '?';
    }
}

int charger_niveau(const char *nom_fichier,
                   char plateau[NB_LIGNES][NB_COLONNES])
{
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        return 0;                       /* fichier introuvable */
    }
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            int c = fgetc(f);
            if (c == EOF) {             /* fichier trop court */
                fclose(f);
                return 0;
            }
            plateau[i][j] = (char)c;
        }
        fgetc(f);                       /* saute le retour à la ligne */
    }
    fclose(f);
    return 1;
}

void afficher_niveau(char plateau[NB_LIGNES][NB_COLONNES])
{
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            putchar(symbole(plateau[i][j]));
        }
        putchar('\n');
    }
}

int compter_oiseaux(char plateau[NB_LIGNES][NB_COLONNES])
{
    int n = 0;
    for (int i = 0; i < NB_LIGNES; i++)
        for (int j = 0; j < NB_COLONNES; j++)
            if (plateau[i][j] == OISEAU) n++;
    return n;
}
