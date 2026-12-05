#include <stdio.h>
#include <string.h>
#include "scores.h"
#include "menu.h"

#define FICHIER_SCORES "scores.txt"   /* fichier où sont gardés les scores */
#define MAX_SCORES     200            /* nombre max de scores lus          */
#define NB_AFFICHES    10             /* nombre de scores affichés         */

typedef struct {
    char nom[NOM_MAX];
    int  points;
} Score;

/* Lit le fichier dans le tableau t. Retour : nombre de scores lus. */
static int lire_scores(Score t[])
{
    int n = 0;
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (f == NULL) return 0;                       /* pas encore de fichier */
    while (n < MAX_SCORES && fscanf(f, "%31s %d", t[n].nom, &t[n].points) == 2) n++;
    fclose(f);
    return n;
}

void enregistrer_score(const char *nom, int score)
{
    FILE *f = fopen(FICHIER_SCORES, "a");          /* "a" = ajouter à la fin */
    if (f == NULL) return;
    fprintf(f, "%s %d\n", (nom[0] != '\0') ? nom : "JOUEUR", score);
    fclose(f);
}

void afficher_scores(void)
{
    Score t[MAX_SCORES], tmp;
    char texte[2048];
    int n = lire_scores(t), i, j, len = 0;

    if (n == 0) {
        afficher_page("SCORES", "  Aucun score pour l'instant.\n  Termine un niveau pour apparaitre ici !");
        return;
    }
    /* Tri par insertion : meilleur score en premier */
    for (i = 1; i < n; i++) {
        tmp = t[i];
        for (j = i - 1; j >= 0 && t[j].points < tmp.points; j--) t[j + 1] = t[j];
        t[j + 1] = tmp;
    }
    texte[0] = '\0';
    for (i = 0; i < n && i < NB_AFFICHES; i++) {
        len += snprintf(texte + len, sizeof(texte) - (size_t)len,
                        "  %2d. %-15s %6d points\n", i + 1, t[i].nom, t[i].points);
    }
    afficher_page("MEILLEURS SCORES", texte);
}
