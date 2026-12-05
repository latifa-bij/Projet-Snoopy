#include <stdio.h>
#include "niveaux.h"
#include "niveau.h"

/* ---------------------------------------------------------------
   LISTE DES NIVEAUX : chaque membre de l'équipe complète SA ligne.
   Format : { "fichier du niveau", "MOT DE PASSE EN MAJUSCULES" }
   --------------------------------------------------------------- */
const InfoNiveau NIVEAUX[NB_NIVEAUX] = {
    { "levels/niveau1.txt", "FACILE1"             },
    { "levels/niveau2.txt", MOT_DE_PASSE_NIVEAU2  },
    { "levels/niveau3.txt", "DIFFICILE3"          },
    { "levels/niveau4.txt", "EXPERT4"             }
};

int niveau_existe(int indice)
{
    FILE *f;
    if (indice < 0 || indice >= NB_NIVEAUX) return 0;
    f = fopen(NIVEAUX[indice].fichier, "r");
    if (f == NULL) return 0;
    fclose(f);
    return 1;
}
