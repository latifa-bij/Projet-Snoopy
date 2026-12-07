#include <stdio.h>
#include <string.h>
#include "jeu.h"
#include "terminal.h"

/* ---------------------------------------------------------------
   APPARENCE : chaque élément = 2 caractères de large + couleur.
   Pour changer un symbole ou une couleur, modifier les lignes ci-dessous.
   (codes couleur ANSI : 30-37 texte, 40-47 fond, 90-97 clair)
   --------------------------------------------------------------- */
#define RAZ            "\033[0m"
#define FOND           "\033[48;5;236m"
#define SYM_VIDE       FOND "  " RAZ
#define SYM_SNOOPY     FOND "\033[1;97m" "\xE2\x98\xBA " RAZ   /* ☺ */
#define SYM_BALLE      FOND "\033[1;91m" "\xE2\x97\x8F " RAZ   /* ● */
#define SYM_OISEAU     FOND "\xF0\x9F\x90\xA4" RAZ
#define SYM_CASSABLE   "\033[43;30m" "\xE2\x96\x92\xE2\x96\x92" RAZ /* ▒▒ */
#define SYM_POUSSABLE  "\033[46;30m" "[]" RAZ
#define SYM_PIEGE      "\033[41;97m" "\xE2\x96\xB2\xE2\x96\xB2" RAZ
#define SYM_INVINCIBLE "\033[47;30m" "\xE2\x95\xAC\xE2\x95\xAC" RAZ
#define SYM_FLECHE     FOND "\033[96m" ">>" RAZ
#define SYM_CLIGNOTANT FOND "\033[95m" "oo" RAZ

#define TICKS_SECONDE  (1000 / MS_TICK) 
#define TICKS_CLIGNOTANT (3 * TICKS_SECONDE)
static int clignotant_visible(const Jeu *j)
{
    return ((j->ticks / TICKS_CLIGNOTANT) % 2 == 0);
}


/* ---------- Initialisation d'une partie ---------- */

/* Charge le fichier, repère Snoopy / balle / oiseaux. Retour 1 si OK. */
static int init_jeu(Jeu *j, const char *fichier, int numero, int vies)
{
    memset(j, 0, sizeof(*j));
    if (!charger_niveau(fichier, j->plateau)) return 0;

    j->numero = numero;
    j->bl = -1;                      /* par défaut : pas de balle */
    j->dl = 0; j->dc = 1;            /* Snoopy regarde à droite */
    for (int l = 0; l < NB_LIGNES; l++) {
        for (int c = 0; c < NB_COLONNES; c++) {
            char e = j->plateau[l][c];
            if (e == SNOOPY) { j->sl = l; j->sc = c; j->plateau[l][c] = VIDE; }
            else if (e == BALLE) { j->bl = l; j->bc = c; j->plateau[l][c] = VIDE; }
            else if (e == OISEAU) j->oiseaux++;
        }
    }
    j->oiseaux_total = j->oiseaux;
    /* La balle part en diagonale, vers l'intérieur du plateau */
    j->bdl = (j->bl >= NB_LIGNES - 1) ? -1 : 1;
    j->bdc = (j->bc >= NB_COLONNES - 1) ? -1 : 1;
    j->vies = vies;
    j->temps = TEMPS_NIVEAU;
    return 1;
}

/* ---------- Règles du jeu ---------- */

/* Traduit une touche en direction. Retour 1 si c'est une direction. */
static int direction_de(int t, int *dl, int *dc)
{
    switch (t) {
        case TOUCHE_HAUT:   *dl = -1; *dc = 0;  return 1;
        case TOUCHE_BAS:    *dl = 1;  *dc = 0;  return 1;
        case TOUCHE_GAUCHE: *dl = 0;  *dc = -1; return 1;
        case TOUCHE_DROITE: *dl = 0;  *dc = 1;  return 1;
    }
    return 0;
}

/* Déplace Snoopy d'une case. Retour 1 si Snoopy meurt (bloc piégé). */
static int deplacer_snoopy(Jeu *j, int dl, int dc)
{
    int l, c, nl, nc;
    j->dl = dl; j->dc = dc;                      /* mémorise la direction */
    l = j->sl + dl; c = j->sc + dc;
    if (l < 0 || l >= NB_LIGNES || c < 0 || c >= NB_COLONNES) return 0;

    switch (j->plateau[l][c]) {
        case VIDE:
            j->sl = l; j->sc = c;
            break;
        case OISEAU:                             /* ramasse l'oiseau */
            j->plateau[l][c] = VIDE;
            j->oiseaux--;
            j->sl = l; j->sc = c;
            break;
        case PIEGE:                              /* bloc piégé : mort */
            j->sl = l; j->sc = c;
            return 1;
        case POUSSABLE:                          /* poussé UNE seule fois */
            nl = l + dl; nc = c + dc;
            if (j->deja_pousse[l][c]) break;
            if (nl < 0 || nl >= NB_LIGNES || nc < 0 || nc >= NB_COLONNES) break;
            if (j->plateau[nl][nc] != VIDE) break;
            j->plateau[nl][nc] = POUSSABLE;
            j->deja_pousse[nl][nc] = 1;
            j->plateau[l][c] = VIDE;
            j->sl = l; j->sc = c;
            break;
        case FLECHE:                             /* bloc flèche : glisse tout seul */
            nl = l + dl; nc = c + dc;
            if (j->deja_pousse[l][c]) break;     /* déjà poussé : il reste en place */
            if (nl < 0 || nl >= NB_LIGNES || nc < 0 || nc >= NB_COLONNES) break;
            if (j->plateau[nl][nc] != VIDE) break;
            /* il glisse dans la direction de la poussée jusqu'à un obstacle */
            while (nl + dl >= 0 && nl + dl < NB_LIGNES &&
                   nc + dc >= 0 && nc + dc < NB_COLONNES &&
                   j->plateau[nl + dl][nc + dc] == VIDE) {
                nl += dl; nc += dc;
            }
            j->plateau[l][c] = VIDE;
            j->plateau[nl][nc] = FLECHE;
            j->deja_pousse[nl][nc] = 1;
            j->sl = l; j->sc = c;                /* Snoopy prend la place du bloc */
            break;
        case CLIGNOTANT:                         /* traversable si invisible */
            if (!clignotant_visible(j)) {
                j->sl = l; j->sc = c;
            }
            break;    
        default:                                 /* mur, cassable... : bloqué */
            break;
    }
    return 0;
}

/* Casse le bloc cassable situé devant Snoopy (s'il y en a un). */
static void casser_bloc(Jeu *j)
{
    int l = j->sl + j->dl, c = j->sc + j->dc;
    if (l < 0 || l >= NB_LIGNES || c < 0 || c >= NB_COLONNES) return;
    if (j->plateau[l][c] == CASSABLE) j->plateau[l][c] = VIDE;
}

/* Fait avancer la balle d'une case en diagonale (rebond sur les bords). */
static void deplacer_balle(Jeu *j)
{
    if (j->bl < 0) return;                       /* pas de balle */
    if (j->bl + j->bdl < 0 || j->bl + j->bdl >= NB_LIGNES)   j->bdl = -j->bdl;
    if (j->bc + j->bdc < 0 || j->bc + j->bdc >= NB_COLONNES) j->bdc = -j->bdc;
    j->bl += j->bdl;                             /* la balle traverse tout */
    j->bc += j->bdc;
}

/* ---------- Affichage ---------- */

/* Renvoie le texte (couleur + symbole) de la case (l, c). */
static const char *cellule(const Jeu *j, int l, int c)
{
    if (l == j->sl && c == j->sc) return SYM_SNOOPY;
    if (l == j->bl && c == j->bc) return SYM_BALLE;
    switch (j->plateau[l][c]) {
        case VIDE:       return SYM_VIDE;
        case CASSABLE:   return SYM_CASSABLE;
        case POUSSABLE:  return SYM_POUSSABLE;
        case PIEGE:      return SYM_PIEGE;
        case INVINCIBLE: return SYM_INVINCIBLE;
        case FLECHE:     return SYM_FLECHE;
        case CLIGNOTANT: return clignotant_visible(j) ? SYM_CLIGNOTANT : SYM_VIDE;
        case OISEAU:     return SYM_OISEAU;
    }
    return SYM_VIDE;
}

/* Dessine tout l'écran d'un coup (évite le scintillement). */
/* Dessine tout l'écran d'un coup (évite le scintillement). */
static void afficher_jeu(const Jeu *j, int score, const char *message)
{
    static char buf[16384];
    size_t n = 0;
    int largeur = NB_COLONNES * 2;
    int perimetre = 2 * largeur + 2 * NB_LIGNES;
    int barres = (j->temps * perimetre + TEMPS_NIVEAU - 1) / TEMPS_NIVEAU;
    const char *couleur = (j->temps > 40) ? "\033[32m" : (j->temps > 20) ? "\033[33m" : "\033[31m";
#define AJ(...) n += (size_t)snprintf(buf + n, sizeof(buf) - n, __VA_ARGS__)

    AJ("\033[H");
    AJ("  \033[1mLA REVANCHE DE SNOOPY - NIVEAU %d\033[0m\033[K\n", j->numero);

    /* Bord du haut */
    AJ(" %s\xE2\x95\x94", couleur);
    for (int i = 0; i < largeur; i++)
        AJ(i < barres ? "\xE2\x96\x88" : "\xE2\x96\x91");
    AJ("\xE2\x95\x97" RAZ "\033[K\n");

    /* Cotes gauche et droit */
    for (int l = 0; l < NB_LIGNES; l++) {
        int pos_g = 2 * largeur + NB_LIGNES + (NB_LIGNES - 1 - l);
        int pos_d = largeur + l;
        AJ(" %s%s" RAZ, couleur, pos_g < barres ? "\xE2\x96\x88" : "\xE2\x96\x91");
        for (int c = 0; c < NB_COLONNES; c++) AJ("%s", cellule(j, l, c));
        AJ("%s%s" RAZ "\033[K\n", couleur, pos_d < barres ? "\xE2\x96\x88" : "\xE2\x96\x91");
    }

    /* Bord du bas */
    AJ(" %s\xE2\x95\x9A", couleur);
    for (int i = 0; i < largeur; i++) {
        int pos_b = largeur + NB_LIGNES + (largeur - 1 - i);
        AJ(pos_b < barres ? "\xE2\x96\x88" : "\xE2\x96\x91");
    }
    AJ("\xE2\x95\x9D" RAZ "\033[K\n");

    AJ("  Vies : \033[91m");
    for (int i = 0; i < j->vies; i++) AJ("\xE2\x99\xA5 ");
    AJ(RAZ "  Score : %d  Temps : %3ds  Oiseaux : %d/%d\033[K\n",
       score, j->temps, j->oiseaux_total - j->oiseaux, j->oiseaux_total);
    AJ("  Fleches : bouger | ESPACE : casser | P : pause | S : sauvegarder | M : menu\033[K\n");
    AJ("  %s\033[K\033[J", message);
#undef AJ
    fputs(buf, stdout);
    fflush(stdout);
}

/* ---------- Sauvegarde et chargement ---------- */

#define ENTETE_SAUVEGARDE "SNOOPY_SAVE_1"   /* première ligne du fichier */

int sauvegarder_partie(const Jeu *j, int vies, int score, const char *nom_fichier)
{
    int l, c;
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) return 0;

    fprintf(f, "%s\n", ENTETE_SAUVEGARDE);
    fprintf(f, "niveau %d\ntemps %d\nvies %d\nscore %d\nticks %d\n",
            j->numero, j->temps, vies, score, j->ticks);
    fprintf(f, "snoopy %d %d %d %d\n", j->sl, j->sc, j->dl, j->dc);
    fprintf(f, "balle %d %d %d %d\n", j->bl, j->bc, j->bdl, j->bdc);
    fprintf(f, "oiseaux %d %d\n", j->oiseaux, j->oiseaux_total);
    fprintf(f, "plateau\n");                       /* décor restant */
    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) fputc(j->plateau[l][c], f);
        fputc('\n', f);
    }
    fprintf(f, "pousse\n");                        /* blocs déjà poussés */
    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) fputc(j->deja_pousse[l][c] ? '1' : '0', f);
        fputc('\n', f);
    }
    fclose(f);
    return 1;
}

int charger_partie(const char *nom_fichier, Jeu *j, int *vies, int *score)
{
    char mot[64], ligne[64];
    int l, c, ok;
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) return 0;

    memset(j, 0, sizeof(*j));
    ok = fscanf(f, "%63s", mot) == 1 && strcmp(mot, ENTETE_SAUVEGARDE) == 0
      && fscanf(f, " niveau %d temps %d vies %d score %d ticks %d",
                &j->numero, &j->temps, vies, score, &j->ticks) == 5
      && fscanf(f, " snoopy %d %d %d %d", &j->sl, &j->sc, &j->dl, &j->dc) == 4
      && fscanf(f, " balle %d %d %d %d", &j->bl, &j->bc, &j->bdl, &j->bdc) == 4
      && fscanf(f, " oiseaux %d %d", &j->oiseaux, &j->oiseaux_total) == 2
      && fscanf(f, "%63s", mot) == 1 && strcmp(mot, "plateau") == 0;

    for (l = 0; ok && l < NB_LIGNES; l++) {
        ok = fscanf(f, "%63s", ligne) == 1 && strlen(ligne) == NB_COLONNES;
        if (ok) memcpy(j->plateau[l], ligne, NB_COLONNES);
    }
    ok = ok && fscanf(f, "%63s", mot) == 1 && strcmp(mot, "pousse") == 0;
    for (l = 0; ok && l < NB_LIGNES; l++) {
        ok = fscanf(f, "%63s", ligne) == 1 && strlen(ligne) == NB_COLONNES;
        for (c = 0; ok && c < NB_COLONNES; c++) j->deja_pousse[l][c] = (ligne[c] == '1');
    }
    fclose(f);
    if (!ok) return 0;

    /* Vérifications : on refuse un fichier aux valeurs absurdes */
    if (j->sl < 0 || j->sl >= NB_LIGNES || j->sc < 0 || j->sc >= NB_COLONNES) return 0;
    if (j->bl >= NB_LIGNES || (j->bl >= 0 && (j->bc < 0 || j->bc >= NB_COLONNES))) return 0;
    if (j->numero < 1 || j->temps <= 0 || *vies <= 0) return 0;

    j->vies = *vies;
    j->pause = 1;                    /* la partie reprend en pause */
    return 1;
}

/* ---------- Boucle principale d'un niveau ---------- */

int jouer_niveau(const char *fichier, int numero, int *vies, int *score, Jeu *reprise)
{
    Jeu j;
    int t, dl, dc, mort, premier = 1;
    char nom[64];

    terminal_init();
    for (;;) {                                   /* une boucle par "essai" */
        if (premier && reprise != NULL) {
            j = *reprise;                        /* partie chargée */
        } else if (!init_jeu(&j, fichier, numero, *vies)) {
            terminal_fin();
            printf("Erreur : impossible de charger %s\n", fichier);
            return RES_ERREUR;
        }
        premier = 0;
        ecran_effacer();
        mort = 0;

        while (!mort) {
            t = touche_lue();
            if (t == 'm' || t == 'M') { terminal_fin(); return RES_QUITTER; }
            if (t == 'p' || t == 'P') j.pause = !j.pause;

            if (t == 's' || t == 'S') {          /* sauvegarde de la partie */
                terminal_fin();
                ecran_effacer();
                printf("\n  Nom du fichier de sauvegarde : ");
                if (scanf("%63s", nom) == 1 && sauvegarder_partie(&j, *vies, *score, nom)) {
                    return RES_SAUVEGARDE;       /* retour au menu principal */
                }
                printf("  Echec de la sauvegarde, la partie continue.\n");
                fflush(stdout);
                pause_ms(1500);
                terminal_init();
                ecran_effacer();
                continue;
            }

            if (!j.pause) {
                if (direction_de(t, &dl, &dc)) {
                    if (deplacer_snoopy(&j, dl, dc)) mort = 1;
                     if (j.bl == j.sl && j.bc == j.sc) mort = 1;
                } else if (t == ' ' || t == 'c' || t == 'C') {
                    casser_bloc(&j);
                }

                /* Victoire : tous les oiseaux sont récupérés */
                if (!mort && j.oiseaux == 0) {
                    *score += j.temps * 100;     /* Sniveau = temps restant * 100 */
                    afficher_jeu(&j, *score, "\033[1;92mNIVEAU TERMINE ! Bravo !\033[0m");
                    pause_ms(2500);
                    terminal_fin();
                    return RES_VICTOIRE;
                }

                j.ticks++;
                if (j.ticks % TICKS_BALLE == 0) deplacer_balle(&j);
                if (j.ticks % TICKS_SECONDE == 0) j.temps--;

                if (j.bl == j.sl && j.bc == j.sc) mort = 1;   /* touché par la balle */
                if (j.temps <= 0) mort = 2;                   /* temps écoulé */
            }
            afficher_jeu(&j, *score, j.pause ? "\033[1;93m*** PAUSE (P pour reprendre) ***\033[0m" : "");
            if (!mort) pause_ms(MS_TICK);
        }

        /* Le joueur a perdu une vie */
        (*vies)--;
        j.vies = *vies;
        afficher_jeu(&j, *score, (mort == 2) ? "\033[1;91mTemps ecoule ! -1 vie\033[0m"
                                              : "\033[1;91mAie ! Snoopy est touche ! -1 vie\033[0m");
        pause_ms(1800);
        if (*vies <= 0) { terminal_fin(); return RES_GAMEOVER; }
    }
}
