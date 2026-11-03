#ifndef COMMANDE_H
#define COMMANDE_H

#include "types.h"

void afficherStatut(Statut s);
float tauxRemisePourMontant(float montantBrutHT);
void calculCommande(Commande *c);
int pointsCommande(Commande *c);

void initialiserCommande(Commande *c, int numero, Client *client, Date date);
void libererCommande(Commande *c);
int indiceLigne(Commande *c, char *reference);
int ajouterLigne(Commande *c, Produit *produit, int quantite);
void supprimerLigne(Commande *c, int indice);
int rattacherCommande(Client *client, Commande *c);
Commande *trouverCommande(Boutique *b, int numero, Client **proprietaire);
void reintegrerStock(Boutique *b, Commande *c);
void afficherCommandeDetail(Commande *c, Client *client);
int saisirUneLigne(Boutique *b, Commande *c);
Commande *demanderCommande(Boutique *b, Client **client);
Commande *demanderCommandeEnCours(Boutique *b, Client **client);

void creerCommande(Boutique *b);
void ajouterLigneCommande(Boutique *b);
void supprimerLigneCommande(Boutique *b);
void changerStatutCommande(Boutique *b);
void annulerCommande(Boutique *b);
void afficherUneCommande(Boutique *b);
void afficherToutesCommandes(Boutique *b);

#endif
