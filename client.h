#ifndef CLIENT_H
#define CLIENT_H

#include "types.h"

int indiceClient(Boutique *b, int idClient);
Client *trouverClient(Boutique *b, int idClient);
Client *demanderClientActif(Boutique *b);
int emailExiste(Boutique *b, char *email, int idIgnore);
int ajouterClientRepertoire(Boutique *b, Client *client);
void chiffreAffairesClient(Client *client, float *totalHT, float *totalTTC);
void afficherAdresse(Adresse *a);
void saisirAdresse(Adresse *a);
void saisirCoordonnees(Boutique *b, Client *c);

void ajouterClient(Boutique *b);
void modifierClient(Boutique *b);
void supprimerClient(Boutique *b);
void afficherListeClients(Boutique *b);
void afficherClient(Boutique *b);

#endif
