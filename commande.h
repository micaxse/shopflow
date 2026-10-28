#ifndef COMMANDE_H
#define COMMANDE_H

#include "types.h"

int commandeEstStatut(const Commande *c, const char *statut);
float tauxRemisePourMontant(float montantBrutHT);
void calculCommande(Commande *c);
int pointsCommande(const Commande *c);

int initialiserCommande(Commande *c, int numero, const Client *client, Date date);
void libererCommande(Commande *c);
int indiceLigne(const Commande *c, const char *reference);
int ajouterLigne(Commande *c, const Produit *produit, int quantite);
void supprimerLigne(Commande *c, int indice);
int rattacherCommande(Client *client, const Commande *c);
Commande *trouverCommande(Boutique *b, int numero, Client **proprietaire);
void afficherCommandeDetail(const Commande *c, const Client *client);

void creerCommande(Boutique *b);
void ajouterLigneCommande(Boutique *b);
void supprimerLigneCommande(Boutique *b);
void changerStatutCommande(Boutique *b);
void annulerCommande(Boutique *b);
void afficherUneCommande(Boutique *b);
void afficherToutesCommandes(Boutique *b);

#endif
