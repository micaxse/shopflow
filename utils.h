#ifndef UTILS_H
#define UTILS_H

#include "types.h"

/* Saisies */
int lireEntier(char *message, int min, int max);
float lireReel(char *message, float min, float max);
void lireTexte(char *message, char *dest);
Date lireDate(char *message);

/* Verifications */
int dateValide(Date d);
int estNumerique(char *texte, int longueur);
int contientArobase(char *texte);
int contientMot(char *texte, char *mot);

/* Affichage */
void afficherTitre(char *titre);

#endif
