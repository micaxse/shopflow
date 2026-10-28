#include <stdlib.h>
#include <string.h>
#include "initialisation.h"
#include "produit.h"
#include "client.h"
#include "commande.h"

#define MAX_LIGNES_DEMO 4

typedef struct
{
    const char *reference;
    int quantite;
} LigneDemo;

typedef struct
{
    int idClient;
    Date date;
    const char *statut;
    int nbLignes;
    LigneDemo lignes[MAX_LIGNES_DEMO];
} CommandeDemo;

static int ajouterCommandeDemo(Boutique *b, const CommandeDemo *modele)
{
    Client *client = trouverClient(b, modele->idClient);
    Commande c;

    if (client == NULL || !initialiserCommande(&c, b->numeroSuivant, client, modele->date))
        return 0;

    for (int i = 0; i < modele->nbLignes; i++)
    {
        Produit *p = trouverProduit(b, modele->lignes[i].reference);
        if (p == NULL || !ajouterLigne(&c, p, modele->lignes[i].quantite))
        {
            libererCommande(&c);
            return 0;
        }
    }

    strcpy(c.statut, modele->statut);
    if (!rattacherCommande(client, &c))
    {
        libererCommande(&c);
        return 0;
    }

    if (!commandeEstStatut(&c, STATUT_ANNULEE))
        client->pointsFidelite += pointsCommande(&c);
    b->numeroSuivant++;
    return 1;
}

int initialiserDonneesTest(Boutique *b)
{
    Produit produits[] = {
        {"PRD-0001", "Clavier mecanique", "Informatique", 79.90f, 42, 10, 1},
        {"PRD-0002", "Souris sans fil", "Informatique", 24.50f, 8, 15, 1},
        {"PRD-0003", "Ecran 27 pouces", "Informatique", 199.00f, 6, 5, 1},
        {"PRD-0004", "Casque audio", "Audio", 89.90f, 25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth", "Audio", 59.90f, 12, 8, 1},
        {"PRD-0006", "Cable HDMI 2 m", "Accessoires", 9.90f, 120, 30, 1},
        {"PRD-0007", "Hub USB-C 7 ports", "Accessoires", 49.90f, 4, 10, 1},
        {"PRD-0008", "Disque SSD 1 To", "Stockage", 109.00f, 18, 6, 1}
    };

    Client clients[] = {
        {0, "Bernard", "Julie", "j.bernard@mail.fr", "0612345678",
         {"12 rue de la Paix", "Paris", "75002", "France"}, 0, 0, 0, NULL, 1},
        {0, "Martin", "Lucas", "l.martin@mail.fr", "0623456789",
         {"5 avenue Jean Jaures", "Lyon", "69007", "France"}, 0, 0, 0, NULL, 1},
        {0, "Dubois", "Emma", "e.dubois@mail.fr", "0634567890",
         {"8 boulevard Victor Hugo", "Nice", "06000", "France"}, 0, 0, 0, NULL, 1},
        {0, "Petit", "Hugo", "h.petit@mail.fr", "0645678901",
         {"27 rue Nationale", "Lille", "59000", "France"}, 0, 0, 0, NULL, 1},
        {0, "Leroy", "Chloe", "c.leroy@mail.fr", "0656789012",
         {"3 place du Capitole", "Toulouse", "31000", "France"}, 0, 0, 0, NULL, 1}
    };

    CommandeDemo commandes[] = {
        {1, {12, 3, 2026}, STATUT_LIVREE, 3,
         {{"PRD-0001", 2}, {"PRD-0006", 3}, {"PRD-0002", 4}}},
        {2, {20, 4, 2026}, STATUT_LIVREE, 2,
         {{"PRD-0003", 3}, {"PRD-0008", 1}}},
        {3, {5, 6, 2026}, STATUT_EXPEDIEE, 3,
         {{"PRD-0004", 1}, {"PRD-0005", 1}, {"PRD-0006", 2}}},
        {4, {15, 9, 2026}, STATUT_EN_COURS, 1,
         {{"PRD-0007", 1}}},
        {5, {2, 10, 2026}, STATUT_ANNULEE, 1,
         {{"PRD-0008", 2}}},
        {1, {20, 10, 2026}, STATUT_EN_COURS, 2,
         {{"PRD-0002", 2}, {"PRD-0004", 1}}}
    };

    int nbProduits = (int)(sizeof(produits) / sizeof(produits[0]));
    int nbClients = (int)(sizeof(clients) / sizeof(clients[0]));
    int nbCommandes = (int)(sizeof(commandes) / sizeof(commandes[0]));

    strcpy(b->nom, "ShopFlow");
    b->produits = NULL;
    b->nbProduits = 0;
    b->capaciteProduits = 0;
    b->clients = NULL;
    b->nbClients = 0;
    b->capaciteClients = 0;
    b->numeroSuivant = PREMIER_NUMERO_COMMANDE;
    b->idClientSuivant = 1;

    b->produits = malloc(10 * sizeof(Produit));
    if (b->produits == NULL)
        return 0;
    b->capaciteProduits = 10;

    b->clients = malloc(8 * sizeof(Client));
    if (b->clients == NULL)
        return 0;
    b->capaciteClients = 8;

    for (int i = 0; i < nbProduits; i++)
        if (!ajouterProduitCatalogue(b, &produits[i]))
            return 0;

    for (int i = 0; i < nbClients; i++)
    {
        clients[i].idClient = b->idClientSuivant;
        if (!ajouterClientRepertoire(b, &clients[i]))
            return 0;
        b->idClientSuivant++;
    }

    for (int i = 0; i < nbCommandes; i++)
        if (!ajouterCommandeDemo(b, &commandes[i]))
            return 0;

    return 1;
}

void detruireBoutique(Boutique *b)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        Client *client = &b->clients[i];
        for (int j = 0; j < client->nbCommandes; j++)
            libererCommande(&client->commandes[j]);
        free(client->commandes);
        client->commandes = NULL;
        client->nbCommandes = 0;
        client->capaciteCommandes = 0;
    }

    free(b->clients);
    b->clients = NULL;
    b->nbClients = 0;
    b->capaciteClients = 0;

    free(b->produits);
    b->produits = NULL;
    b->nbProduits = 0;
    b->capaciteProduits = 0;
}
