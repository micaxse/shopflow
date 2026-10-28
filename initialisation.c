#include <stdlib.h>
#include <string.h>
#include "initialisation.h"
#include "produit.h"
#include "client.h"
#include "commande.h"

/* Cree une commande a partir d'un modele et la rattache a son client */
int ajouterCommandeDemo(Boutique *b, CommandeDemo *modele)
{
    Client *client = trouverClient(b, modele->idClient);
    Commande c;
    Produit *p;

    if (client == NULL)
        return 0;
    initialiserCommande(&c, b->numeroSuivant, client, modele->date);

    for (int i = 0; i < modele->nbLignes; i++)
    {
        p = trouverProduit(b, modele->lignes[i].reference);
        if (p == NULL || !ajouterLigne(&c, p, modele->lignes[i].quantite))
        {
            libererCommande(&c);
            return 0;
        }
    }

    c.statut = modele->statut;
    if (!rattacherCommande(client, &c))
    {
        libererCommande(&c);
        return 0;
    }

    /* Pas de points de fidelite pour une commande annulee */
    if (c.statut != ANNULEE)
        client->pointsFidelite = client->pointsFidelite + pointsCommande(&c);
    b->numeroSuivant++;
    return 1;
}

/* Jeu de donnees : 8 produits (4 categories, 2 en alerte), 5 clients, 6 commandes */
int initialiserDonneesTest(Boutique *b)
{
    /* Catalogue (PRD-0002 et PRD-0007 en alerte de stock) */
    Produit produits[] = {
        {"PRD-0001", "Clavier_mecanique", "Informatique", 79.90, 42, 10, 1},
        {"PRD-0002", "Souris_sans_fil", "Informatique", 24.50, 8, 15, 1},
        {"PRD-0003", "Ecran_27_pouces", "Informatique", 199.00, 6, 5, 1},
        {"PRD-0004", "Casque_audio", "Audio", 89.90, 25, 10, 1},
        {"PRD-0005", "Enceinte_Bluetooth", "Audio", 59.90, 12, 8, 1},
        {"PRD-0006", "Cable_HDMI_2m", "Accessoires", 9.90, 120, 30, 1},
        {"PRD-0007", "Hub_USB-C_7_ports", "Accessoires", 49.90, 4, 10, 1},
        {"PRD-0008", "Disque_SSD_1To", "Stockage", 109.00, 18, 6, 1}
    };

    /* Clients : l'identifiant est attribue par le compteur de la boutique */
    Client clients[] = {
        {0, "Bernard", "Julie", "j.bernard@mail.fr", "0612345678",
         {"12_rue_de_la_Paix", "Paris", "75002", "France"}, 0, 0, NULL, 1},
        {0, "Martin", "Lucas", "l.martin@mail.fr", "0623456789",
         {"5_avenue_Jean_Jaures", "Lyon", "69007", "France"}, 0, 0, NULL, 1},
        {0, "Dubois", "Emma", "e.dubois@mail.fr", "0634567890",
         {"8_boulevard_Victor_Hugo", "Nice", "06000", "France"}, 0, 0, NULL, 1},
        {0, "Petit", "Hugo", "h.petit@mail.fr", "0645678901",
         {"27_rue_Nationale", "Lille", "59000", "France"}, 0, 0, NULL, 1},
        {0, "Leroy", "Chloe", "c.leroy@mail.fr", "0656789012",
         {"3_place_du_Capitole", "Toulouse", "31000", "France"}, 0, 0, NULL, 1}
    };

    /* Commandes : 4 statuts, n1001 et n1003 a 3 lignes, n1002 au-dela de 600 EUR HT */
    CommandeDemo commandes[] = {
        {1, {12, 3, 2026}, LIVREE, 3,
         {{"PRD-0001", 2}, {"PRD-0006", 3}, {"PRD-0002", 4}}},
        {2, {20, 4, 2026}, LIVREE, 2,
         {{"PRD-0003", 3}, {"PRD-0008", 1}}},
        {3, {5, 6, 2026}, EXPEDIEE, 3,
         {{"PRD-0004", 1}, {"PRD-0005", 1}, {"PRD-0006", 2}}},
        {4, {15, 9, 2026}, EN_COURS, 1,
         {{"PRD-0007", 1}}},
        {5, {2, 10, 2026}, ANNULEE, 1,
         {{"PRD-0008", 2}}},
        {1, {20, 10, 2026}, EN_COURS, 2,
         {{"PRD-0002", 2}, {"PRD-0004", 1}}}
    };

    int nbProduits = sizeof(produits) / sizeof(produits[0]);
    int nbClients = sizeof(clients) / sizeof(clients[0]);
    int nbCommandes = sizeof(commandes) / sizeof(commandes[0]);

    strcpy(b->nom, "ShopFlow");
    b->produits = NULL;
    b->nbProduits = 0;
    b->clients = NULL;
    b->nbClients = 0;
    b->numeroSuivant = PREMIER_NUMERO_COMMANDE;
    b->idClientSuivant = 1;

    for (int i = 0; i < nbProduits; i++)
    {
        if (!ajouterProduitCatalogue(b, &produits[i]))
            return 0;
    }

    for (int i = 0; i < nbClients; i++)
    {
        clients[i].idClient = b->idClientSuivant;
        if (!ajouterClientRepertoire(b, &clients[i]))
            return 0;
        b->idClientSuivant++;
    }

    for (int i = 0; i < nbCommandes; i++)
    {
        if (!ajouterCommandeDemo(b, &commandes[i]))
            return 0;
    }

    return 1;
}

/* Liberation complete : lignes, puis commandes, puis clients et produits */
void detruireBoutique(Boutique *b)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
            libererCommande(&b->clients[i].commandes[j]);
        free(b->clients[i].commandes);
        b->clients[i].commandes = NULL;
        b->clients[i].nbCommandes = 0;
    }

    free(b->clients);
    b->clients = NULL;
    b->nbClients = 0;

    free(b->produits);
    b->produits = NULL;
    b->nbProduits = 0;
}
