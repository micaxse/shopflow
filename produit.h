#ifndef PRODUIT_H
#define PRODUIT_H

#include "types.h"

int indiceProduit(Boutique *b, char *reference);
Produit *trouverProduit(Boutique *b, char *reference);
Produit *demanderProduitActif(Boutique *b);
int ajouterProduitCatalogue(Boutique *b, Produit *produit);
int produitUtilise(Boutique *b, char *reference);
void afficherEnteteProduits();
void afficherProduit(Produit *p);

void ajouterProduit(Boutique *b);
void modifierProduit(Boutique *b);
void supprimerProduit(Boutique *b);
void afficherCatalogue(Boutique *b);
void rechercherProduit(Boutique *b);
void afficherAlertesStock(Boutique *b);

#endif
