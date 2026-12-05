#include <stdio.h>
#include "niveau.h"

/* Petit programme pour tester le niveau 2 tout seul */
int main(void)
{
    char plateau[NB_LIGNES][NB_COLONNES];

    if (!charger_niveau("niveau2.txt", plateau)) {
        printf("Erreur : impossible de charger niveau2.txt\n");
        return 1;
    }
    printf("=== Niveau 2 (mot de passe : %s) ===\n", MOT_DE_PASSE_NIVEAU2);
    afficher_niveau(plateau);
    printf("Oiseaux a recuperer : %d\n", compter_oiseaux(plateau));
    return 0;
}
