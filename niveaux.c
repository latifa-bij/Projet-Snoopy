#include <stdio.h>
#include "niveaux.h"
#include "niveau.h"

/* ---------------------------------------------------------------
   LISTE DES NIVEAUX : chaque membre de l'équipe complète SA ligne.
   Format : { "fichier du niveau", "MOT DE PASSE EN MAJUSCULES" }
   --------------------------------------------------------------- */
const InfoNiveau NIVEAUX[NB_NIVEAUX] = {
    { "niveau1.txt", "FACILE1"     },   /* niveau 1 : à faire (membre 1) */
    { "niveau2.txt", MOT_DE_PASSE_NIVEAU2 },   /* niveau 2 : membre 2       */
    { "niveau3.txt", "DIFFICILE3"  },   /* niveau 3 : à faire (membre 3) */
    { "niveau4.txt", "EXPERT4"     }    /* niveau 4 : à faire (membre 4) */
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
