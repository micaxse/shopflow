#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include "types.h"

/* Element de classement : indice dans le tableau d'origine + valeur de tri */
typedef struct
{
    int indice;
    float valeur;
} Classement;

int quantiteVendue(Boutique *b, char *reference);
void trierDecroissant(Classement *t, int n);
void cumulerChiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC);
void afficherChiffreAffaires(Boutique *b);
void afficherChiffreAffairesPeriode(Boutique *b);
void afficherPalmaresProduits(Boutique *b);
void afficherPalmaresClients(Boutique *b);

#endif
