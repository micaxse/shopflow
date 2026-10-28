#ifndef UTILS_H
#define UTILS_H

#include "types.h"

/* Saisies securisees */
int lireLigne(char *buffer, int taille);
int lireEntier(const char *invite, int min, int max);
float lireReel(const char *invite, float min, float max);
void lireTexte(const char *invite, char *dest, int taille);
int lireOuiNon(const char *invite);
Date lireDate(const char *invite);

/* Validations */
int estBissextile(int annee);
int dateValide(Date d);
int estNumerique(const char *texte, int longueur);
float arrondir2(float valeur);

/* Affichage */
void afficherTitre(const char *titre);
void afficherSeparateur(int largeur);

#endif
