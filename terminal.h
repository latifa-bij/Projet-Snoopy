#ifndef TERMINAL_H
#define TERMINAL_H

/* Codes renvoyés par touche_lue() pour les flèches du clavier */
#define TOUCHE_AUCUNE  (-1)
#define TOUCHE_HAUT    1001
#define TOUCHE_BAS     1002
#define TOUCHE_GAUCHE  1003
#define TOUCHE_DROITE  1004

/* terminal_init : passe la console en mode "jeu" (touches sans ENTER,
   curseur caché, accents/symboles UTF-8). À appeler avant de jouer. */
void terminal_init(void);

/* terminal_fin : remet la console dans son état normal. */
void terminal_fin(void);

/* touche_lue : NON bloquant.
   Retour : le caractère tapé, un code TOUCHE_xxx, ou TOUCHE_AUCUNE. */
int touche_lue(void);

/* pause_ms : attend 'ms' millisecondes. IN : ms */
void pause_ms(int ms);

/* ecran_effacer : efface complètement l'écran. */
void ecran_effacer(void);

#endif
