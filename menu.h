#ifndef MENU_H
#define MENU_H

/* Numéros des choix du menu principal (ordre imposé par le sujet) */
#define MENU_REGLES        1
#define MENU_NOUVEAU_JEU   2
#define MENU_CHARGER       3
#define MENU_MOT_DE_PASSE  4
#define MENU_SCORES        5
#define MENU_QUITTER       6

/*
 * menu_principal : affiche le menu à l'écran et laisse le joueur choisir
 *   avec les flèches (ou Z/S) + ENTRÉE, ou en tapant directement 1 à 6.
 *   Retour : le numéro du choix (MENU_REGLES ... MENU_QUITTER)
 */
int menu_principal(void);

/*
 * afficher_page : efface l'écran, affiche un titre et un texte,
 *   puis attend que le joueur appuie sur une touche.
 *   IN : titre -> titre de la page
 *   IN : corps -> texte (peut contenir plusieurs lignes avec \n)
 */
void afficher_page(const char *titre, const char *corps);

#endif
