#ifndef SCORES_H
#define SCORES_H

/* Taille maximale d'un nom de joueur (avec le \0 final) */
#define NOM_MAX 32

/*
 * enregistrer_score : ajoute une ligne "nom score" à la fin du fichier scores.txt
 *   IN : nom   -> nom du joueur (sans espaces)
 *   IN : score -> score total obtenu
 */
void enregistrer_score(const char *nom, int score);

/*
 * afficher_scores : lit scores.txt, classe du meilleur au moins bon
 *   et affiche les 10 meilleurs dans une page du menu.
 */
void afficher_scores(void);

#endif
