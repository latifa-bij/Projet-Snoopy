#ifndef JEU_H
#define JEU_H

#include "niveau.h"

/* ---- Réglages du jeu (modifiables ici) ---- */
#define TEMPS_NIVEAU   120   /* durée d'un niveau en secondes          */
#define MS_TICK        50    /* durée d'un "tour" de boucle en ms      */
#define TICKS_BALLE    4     /* la balle avance tous les 4 tours (200 ms) */
#define VIES_DEPART    3

/* Résultats possibles de jouer_niveau() */
#define RES_VICTOIRE   1
#define RES_GAMEOVER   2
#define RES_QUITTER    3
#define RES_ERREUR     4
#define RES_SAUVEGARDE 5   /* le joueur a sauvegardé (touche S) */

/* Toutes les informations d'une partie en cours */
typedef struct {
    char plateau[NB_LIGNES][NB_COLONNES];      /* décor (sans Snoopy ni balle) */
    char deja_pousse[NB_LIGNES][NB_COLONNES];  /* 1 = bloc déjà poussé une fois */
    int sl, sc;      /* position de Snoopy (ligne, colonne)        */
    int dl, dc;      /* dernière direction de Snoopy (pour casser)  */
    int bl, bc;      /* position de la balle (bl = -1 : pas de balle) */
    int bdl, bdc;    /* direction diagonale de la balle (+1 / -1)   */
    int numero;      /* numéro du niveau (pour l'affichage)         */
    int oiseaux;     /* oiseaux restant à récupérer                 */
    int oiseaux_total; /* nombre d'oiseaux au départ                */
    int vies;
    int temps;       /* secondes restantes                          */
    int ticks;       /* compteur de tours de boucle                 */
    int pause;       /* 1 = jeu en pause                            */
} Jeu;

/*
 * jouer_niveau : lance un niveau complet (affichage + clavier + timer).
 *   IN     : fichier -> fichier texte du niveau
 *   IN     : numero  -> numéro du niveau (1, 2, 3...), pour l'affichage
 *   IN/OUT : vies    -> vies du joueur (diminue quand il est touché)
 *   IN/OUT : score   -> score total (augmente à la victoire)
 *   IN     : reprise -> NULL pour commencer le niveau à zéro, ou l'état
 *                       d'une partie chargée pour la reprendre
 *   Retour : RES_VICTOIRE, RES_GAMEOVER, RES_QUITTER, RES_SAUVEGARDE ou RES_ERREUR
 */
int jouer_niveau(const char *fichier, int numero, int *vies, int *score, Jeu *reprise);

/*
 * sauvegarder_partie : écrit l'état de la partie dans un fichier texte.
 *   IN : j, vies, score -> état à enregistrer
 *   IN : nom_fichier    -> nom du fichier de sauvegarde
 *   Retour : 1 si réussi, 0 sinon
 */
int sauvegarder_partie(const Jeu *j, int vies, int score, const char *nom_fichier);

/*
 * charger_partie : relit un fichier de sauvegarde.
 *   IN  : nom_fichier -> fichier à lire
 *   OUT : j, vies, score -> état restauré (la partie démarre en pause)
 *   Retour : 1 si réussi, 0 si le fichier est absent ou invalide
 */
int charger_partie(const char *nom_fichier, Jeu *j, int *vies, int *score);

#endif
