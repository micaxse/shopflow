#ifndef INITIALISATION_H
#define INITIALISATION_H

#include "types.h"

#define MAX_LIGNES_DEMO 4

/* Modeles de commandes de demonstration (convertis en vraies commandes dynamiques) */
typedef struct
{
    char reference[TAILLE_REF];
    int quantite;
} LigneDemo;

typedef struct
{
    int idClient;
    Date date;
    Statut statut;
    int nbLignes;
    LigneDemo lignes[MAX_LIGNES_DEMO];
} CommandeDemo;

int ajouterCommandeDemo(Boutique *b, CommandeDemo *modele);
int initialiserDonneesTest(Boutique *b);
void detruireBoutique(Boutique *b);

#endif
