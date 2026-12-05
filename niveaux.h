#ifndef NIVEAUX_H
#define NIVEAUX_H

/* Nombre de niveaux prévus dans le jeu (un par membre de l'équipe).
   Si l'équipe en ajoute, augmenter ce nombre ET ajouter une ligne
   dans le tableau NIVEAUX de niveaux.c. */
#define NB_NIVEAUX 4

/* Informations sur un niveau */
typedef struct {
    const char *fichier;        /* fichier texte du plateau          */
    const char *mot_de_passe;   /* mot de passe d'accès direct (MAJUSCULES) */
} InfoNiveau;

/* Tableau de tous les niveaux : NIVEAUX[0] = niveau 1, NIVEAUX[1] = niveau 2... */
extern const InfoNiveau NIVEAUX[NB_NIVEAUX];

/*
 * niveau_existe : vérifie que le fichier du niveau est présent.
 *   IN : indice -> 0 pour le niveau 1, 1 pour le niveau 2, etc.
 *   Retour : 1 si le fichier existe, 0 sinon
 */
int niveau_existe(int indice);

#endif
