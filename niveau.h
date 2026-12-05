#ifndef NIVEAU_H
#define NIVEAU_H

#include <stdio.h>

/* ---- Dimensions du plateau (modifiables ici) ---- */
#define NB_LIGNES    10
#define NB_COLONNES  20

/* ---- Identifiants des éléments (valeurs dans le fichier texte) ---- */
#define VIDE        '0'
#define CASSABLE    '1'   /* bloc cassable                      */
#define FLECHE      '2'   /* bloc poussable à déplacement auto  */
#define PIEGE       '3'   /* bloc piégé                         */
#define INVINCIBLE  '4'   /* bloc invincible                    */
#define CLIGNOTANT  '5'   /* bloc disparition / apparition      */
#define POUSSABLE   '6'   /* bloc à pousser case par case       */
#define SNOOPY      '7'
#define BALLE       '8'
#define OISEAU      '9'

/* Mot de passe d'accès direct au niveau 2 (modifiable) */
#define MOT_DE_PASSE_NIVEAU2 "MOYEN2"

/*
 * charger_niveau
 *   IN  : nom_fichier  -> chemin du fichier texte du niveau
 *   OUT : plateau      -> matrice remplie avec les chiffres du fichier
 *   Retour : 1 si le chargement a réussi, 0 sinon
 */
int charger_niveau(const char *nom_fichier,
                   char plateau[NB_LIGNES][NB_COLONNES]);

/*
 * afficher_niveau
 *   IN : plateau -> matrice du niveau à afficher en console
 */
void afficher_niveau(char plateau[NB_LIGNES][NB_COLONNES]);

/*
 * compter_oiseaux
 *   IN : plateau
 *   Retour : nombre d'oiseaux encore présents (4 au départ)
 */
int compter_oiseaux(char plateau[NB_LIGNES][NB_COLONNES]);

#endif
