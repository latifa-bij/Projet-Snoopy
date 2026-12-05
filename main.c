#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "jeu.h"
#include "terminal.h"
#include "menu.h"
#include "scores.h"
#include "niveaux.h"

/* Texte des règles du jeu (menu 1) */
static const char *REGLES =
    "  - Recupere les oiseaux aux coins du niveau.\n"
    "  - Tu as 3 vies et 120 secondes par niveau.\n"
    "  - La balle rebondit en diagonale et traverse tout : evite-la !\n"
    "  - Les blocs [] se poussent UNE seule fois.\n"
    "  - Les blocs jaunes se cassent avec ESPACE.\n"
    "  - Score du niveau = temps restant x 100.\n"
    "  - Deplacement : fleches. ESPACE = casser. P = pause.\n"
    "  - S = sauvegarder la partie. M = retour au menu.";

/*
 * jouer_partie : enchaîne les niveaux à partir de l'indice 'depart'
 *   (0 = niveau 1). Les niveaux dont le fichier n'existe pas encore sont
 *   sautés. Les vies et le score se cumulent d'un niveau à l'autre.
 *   IN : depart -> indice du premier niveau à jouer
 *   IN : reprise -> NULL, ou l'état d'une partie chargée (pour le niveau 'depart')
 *   IN : vies, score -> valeurs de départ (VIES_DEPART et 0 pour une nouvelle partie)
 */
static void jouer_partie(int depart, Jeu *reprise, int vies, int score)
{
    int i, k, res, joue = 0;
    char texte[200], nom[NOM_MAX];

    for (i = depart; i < NB_NIVEAUX; i++) {
        if (!niveau_existe(i)) continue;              /* niveau pas encore créé */
        res = jouer_niveau(NIVEAUX[i].fichier, i + 1, &vies, &score,
                           (i == depart) ? reprise : NULL);
        joue = 1;

        if (res == RES_QUITTER) return;
        if (res == RES_SAUVEGARDE) {
            afficher_page("SAUVEGARDE", "  Partie sauvegardee. Retour au menu.");
            return;
        }
        if (res == RES_ERREUR) {
            afficher_page("ERREUR", "  Impossible de lire le fichier du niveau.");
            return;
        }
        if (res == RES_GAMEOVER) {
            afficher_page("GAME OVER", "  Tu as perdu toutes tes vies...");
            return;
        }
        /* Victoire : on annonce le mot de passe du niveau suivant (s'il existe) */
        for (k = i + 1; k < NB_NIVEAUX && !niveau_existe(k); k++) { }
        if (k < NB_NIVEAUX) {
            snprintf(texte, sizeof(texte),
                     "  Score total : %d points.\n  Mot de passe du niveau %d : %s",
                     score, k + 1, NIVEAUX[k].mot_de_passe);
            afficher_page("NIVEAU TERMINE", texte);
        }
    }

    if (!joue) {
        afficher_page("AUCUN NIVEAU", "  Aucun fichier de niveau trouve dans le dossier.");
        return;
    }
    /* Tous les niveaux sont finis : on enregistre le score */
    ecran_effacer();
    printf("\n  Bravo, partie terminee ! Score : %d points.\n  Ton nom (sans espaces) : ", score);
    if (scanf("%31s", nom) != 1) nom[0] = '\0';
    enregistrer_score(nom, score);
    snprintf(texte, sizeof(texte), "  Score enregistre : %d points.", score);
    afficher_page("VICTOIRE", texte);
}

/* Demande un nom de fichier et reprend la partie sauvegardée (menu 3). */
static void charger_une_partie(void)
{
    char nom[64];
    Jeu etat;
    int vies, score;

    printf("\nNom du fichier de sauvegarde : ");
    if (scanf("%63s", nom) != 1) return;
    if (!charger_partie(nom, &etat, &vies, &score) ||
        etat.numero > NB_NIVEAUX || !niveau_existe(etat.numero - 1)) {
        afficher_page("CHARGER", "  Fichier de sauvegarde introuvable ou invalide.");
        return;
    }
    jouer_partie(etat.numero - 1, &etat, vies, score);   /* reprend puis enchaine */
}

/* Demande un mot de passe et lance le niveau correspondant (menu 4). */
static void saisir_mot_de_passe(void)
{
    char saisie[64];
    int i, n;

    printf("\nMot de passe : ");
    if (scanf("%63s", saisie) != 1) return;
    for (i = 0; saisie[i]; i++) saisie[i] = (char)toupper((unsigned char)saisie[i]);

    for (n = 0; n < NB_NIVEAUX; n++) {
        if (strcmp(saisie, NIVEAUX[n].mot_de_passe) == 0) {
            if (niveau_existe(n)) jouer_partie(n, NULL, VIES_DEPART, 0);
            else afficher_page("NIVEAU ABSENT", "  Ce niveau n'a pas encore ete ajoute au dossier.");
            return;
        }
    }
    afficher_page("MOT DE PASSE", "  Mot de passe inconnu.");
}

int main(void)
{
    int choix;

    do {
        choix = menu_principal();
        switch (choix) {
            case MENU_REGLES:       afficher_page("REGLES DU JEU", REGLES); break;
            case MENU_NOUVEAU_JEU:  jouer_partie(0, NULL, VIES_DEPART, 0); break;
            case MENU_CHARGER:      charger_une_partie(); break;
            case MENU_MOT_DE_PASSE: saisir_mot_de_passe(); break;
            case MENU_SCORES:       afficher_scores(); break;
        }
    } while (choix != MENU_QUITTER);

    printf("\nA bientot !\n");
    return 0;
}
