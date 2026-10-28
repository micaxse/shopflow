#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "commande.h"
#include "client.h"
#include "produit.h"
#include "utils.h"

#define LARGEUR_DETAIL 76

int commandeEstStatut(const Commande *c, const char *statut)
{
    return strcmp(c->statut, statut) == 0;
}

/* Palier de remise determine sur le montant HT brut */
float tauxRemisePourMontant(float montantBrutHT)
{
    if (montantBrutHT >= 600.0f)
        return 15.0f;
    if (montantBrutHT >= 300.0f)
        return 10.0f;
    if (montantBrutHT >= 100.0f)
        return 5.0f;
    return 0.0f;
}

/* Calcul en cascade : sous-totaux des lignes -> brut -> remise -> HT -> TVA -> port -> TTC */
void calculCommande(Commande *c)
{
    float brut = 0.0f;

    for (int i = 0; i < c->nbLignes; i++)
    {
        LigneCommande *ligne = &c->lignes[i];
        ligne->sousTotalHT = arrondir2(ligne->quantite * ligne->prixUnitaireHT);
        brut += ligne->sousTotalHT;
    }

    c->montantBrutHT = arrondir2(brut);
    c->tauxRemise = tauxRemisePourMontant(c->montantBrutHT);
    c->montantRemise = arrondir2(c->montantBrutHT * c->tauxRemise / 100.0f);
    c->montantHT = arrondir2(c->montantBrutHT - c->montantRemise);
    c->montantTVA = arrondir2(c->montantHT * TAUX_TVA / 100.0f);
    c->fraisPort = (c->montantBrutHT >= SEUIL_PORT_GRATUIT) ? 0.0f : FRAIS_PORT;
    c->montantTTC = arrondir2(c->montantHT + c->montantTVA + c->fraisPort);
}

/* 1 point par tranche de 10 EUR TTC (port inclus) */
int pointsCommande(const Commande *c)
{
    return (int)(c->montantTTC / EUROS_PAR_POINT);
}

/* Prepare une commande vide EN_COURS avec un tableau de lignes alloue */
int initialiserCommande(Commande *c, int numero, const Client *client, Date date)
{
    c->lignes = malloc(CAPACITE_INITIALE * sizeof(LigneCommande));
    if (c->lignes == NULL)
        return 0;

    c->capaciteLignes = CAPACITE_INITIALE;
    c->nbLignes = 0;
    c->numero = numero;
    c->idClient = client->idClient;
    c->dateCommande = date;
    strcpy(c->statut, STATUT_EN_COURS);
    c->adresseLivraison = client->adresse;
    calculCommande(c);
    return 1;
}

void libererCommande(Commande *c)
{
    free(c->lignes);
    c->lignes = NULL;
    c->nbLignes = 0;
    c->capaciteLignes = 0;
}

/* Indice de la ligne portant cette reference, -1 si absente */
int indiceLigne(const Commande *c, const char *reference)
{
    for (int i = 0; i < c->nbLignes; i++)
        if (strcmp(c->lignes[i].refProduit, reference) == 0)
            return i;
    return -1;
}

/* Ajoute une ligne ; si la reference existe deja, la quantite est cumulee sur la meme ligne */
int ajouterLigne(Commande *c, const Produit *produit, int quantite)
{
    int i = indiceLigne(c, produit->reference);
    LigneCommande *ligne;

    if (i != -1)
    {
        c->lignes[i].quantite += quantite;
        calculCommande(c);
        return 1;
    }

    if (c->nbLignes == c->capaciteLignes)
    {
        int nouvelleCapacite = (c->capaciteLignes == 0) ? CAPACITE_INITIALE : c->capaciteLignes * 2;
        LigneCommande *nouveau = realloc(c->lignes, (size_t)nouvelleCapacite * sizeof(LigneCommande));
        if (nouveau == NULL)
            return 0;
        c->lignes = nouveau;
        c->capaciteLignes = nouvelleCapacite;
    }

    /* Designation et prix figes au moment de la vente */
    ligne = &c->lignes[c->nbLignes++];
    strcpy(ligne->refProduit, produit->reference);
    strcpy(ligne->designation, produit->designation);
    ligne->quantite = quantite;
    ligne->prixUnitaireHT = produit->prixUnitaireHT;
    calculCommande(c);
    return 1;
}

/* Supprime la ligne en decalant les suivantes */
void supprimerLigne(Commande *c, int indice)
{
    for (int i = indice; i < c->nbLignes - 1; i++)
        c->lignes[i] = c->lignes[i + 1];
    c->nbLignes--;
    calculCommande(c);
}

/* Copie la commande dans l'historique du client (agrandi si besoin) */
int rattacherCommande(Client *client, const Commande *c)
{
    if (client->nbCommandes == client->capaciteCommandes)
    {
        int nouvelleCapacite = (client->capaciteCommandes == 0) ? CAPACITE_INITIALE : client->capaciteCommandes * 2;
        Commande *nouveau = realloc(client->commandes, (size_t)nouvelleCapacite * sizeof(Commande));
        if (nouveau == NULL)
            return 0;
        client->commandes = nouveau;
        client->capaciteCommandes = nouvelleCapacite;
    }
    client->commandes[client->nbCommandes++] = *c;
    return 1;
}

/* Recherche une commande par numero dans tous les clients et renvoie aussi son proprietaire */
Commande *trouverCommande(Boutique *b, int numero, Client **proprietaire)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        Client *client = &b->clients[i];
        for (int j = 0; j < client->nbCommandes; j++)
        {
            if (client->commandes[j].numero == numero)
            {
                *proprietaire = client;
                return &client->commandes[j];
            }
        }
    }
    return NULL;
}

/* Remet en stock toutes les quantites de la commande */
static void reintegrerStock(Boutique *b, const Commande *c)
{
    for (int i = 0; i < c->nbLignes; i++)
    {
        Produit *p = trouverProduit(b, c->lignes[i].refProduit);
        if (p != NULL)
            p->quantiteStock += c->lignes[i].quantite;
    }
}

/* Detail : lignes, remise, TVA, frais de port et total TTC */
void afficherCommandeDetail(const Commande *c, const Client *client)
{
    printf("\n  Commande %d du %02d/%02d/%04d - %s - client %d (%s %s)\n", c->numero,
           c->dateCommande.jour, c->dateCommande.mois, c->dateCommande.annee,
           c->statut, client->idClient, client->prenom, client->nom);
    printf("  Livraison : ");
    afficherAdresse(&c->adresseLivraison);
    printf("\n");

    afficherSeparateur(LARGEUR_DETAIL);
    printf("  %-3s %-11s %-28s %5s %10s %12s\n", "N", "Reference", "Designation", "Qte", "PU HT", "Sous-total");
    afficherSeparateur(LARGEUR_DETAIL);
    for (int i = 0; i < c->nbLignes; i++)
    {
        const LigneCommande *l = &c->lignes[i];
        printf("  %-3d %-11s %-28.28s %5d %10.2f %12.2f\n", i + 1, l->refProduit,
               l->designation, l->quantite, l->prixUnitaireHT, l->sousTotalHT);
    }
    afficherSeparateur(LARGEUR_DETAIL);

    printf("  Montant brut HT : %10.2f EUR\n", c->montantBrutHT);
    printf("  Remise (%2.0f %%)   : %10.2f EUR\n", c->tauxRemise, c->montantRemise);
    printf("  Montant HT      : %10.2f EUR\n", c->montantHT);
    printf("  TVA (20 %%)      : %10.2f EUR\n", c->montantTVA);
    printf("  Frais de port   : %10.2f EUR\n", c->fraisPort);
    printf("  Total TTC       : %10.2f EUR\n", c->montantTTC);
}

/* Saisit une ligne : le stock est controle puis decremente */
static int saisirUneLigne(Boutique *b, Commande *c)
{
    Produit *p = demanderProduitActif(b);
    int quantite;

    if (p == NULL)
        return 0;
    if (p->quantiteStock == 0)
    {
        printf("  [!] Produit en rupture de stock.\n");
        return 0;
    }

    /* Le stock restant tient deja compte des quantites deja commandees (controle cumule) */
    quantite = lireEntier("  Quantite : ", 1, p->quantiteStock);
    if (!ajouterLigne(c, p, quantite))
    {
        printf("  [!] Memoire insuffisante.\n");
        return 0;
    }
    p->quantiteStock -= quantite;
    return 1;
}

static Commande *demanderCommande(Boutique *b, Client **client)
{
    int numero = lireEntier("  Numero de commande : ", 1, INT_MAX);
    Commande *c = trouverCommande(b, numero, client);

    if (c == NULL)
        printf("  [!] Commande introuvable.\n");
    return c;
}

/* Comme demanderCommande, mais uniquement pour une commande EN_COURS */
static Commande *demanderCommandeEnCours(Boutique *b, Client **client)
{
    Commande *c = demanderCommande(b, client);

    if (c != NULL && !commandeEstStatut(c, STATUT_EN_COURS))
    {
        printf("  [!] Impossible : la commande est %s.\n", c->statut);
        return NULL;
    }
    return c;
}

/* Creation : choix du client, saisie de N lignes, rattachement au client */
void creerCommande(Boutique *b)
{
    Client *client;
    Commande c;
    Date date;

    afficherTitre("CREATION D'UNE COMMANDE");
    client = demanderClientActif(b);
    if (client == NULL)
        return;

    date = lireDate("  Date (jj/mm/aaaa) : ");
    /* Le numero est attribue par le compteur de la boutique */
    if (!initialiserCommande(&c, b->numeroSuivant, client, date))
    {
        printf("  [!] Memoire insuffisante.\n");
        return;
    }

    do
        saisirUneLigne(b, &c);
    while (lireOuiNon("  Autre ligne ? (o/n) : "));

    if (c.nbLignes == 0)
    {
        printf("  Commande vide : creation abandonnee.\n");
        libererCommande(&c);
        return;
    }

    if (!rattacherCommande(client, &c))
    {
        printf("  [!] Memoire insuffisante.\n");
        reintegrerStock(b, &c);
        libererCommande(&c);
        return;
    }

    client->pointsFidelite += pointsCommande(&c);
    b->numeroSuivant++;
    afficherCommandeDetail(&c, client);
}

/* Ajout d'une ligne (commande EN_COURS) ; les points du client suivent le nouveau total */
void ajouterLigneCommande(Boutique *b)
{
    Client *client;
    Commande *c;
    int anciensPoints;

    afficherTitre("AJOUT D'UNE LIGNE");
    c = demanderCommandeEnCours(b, &client);
    if (c == NULL)
        return;

    anciensPoints = pointsCommande(c);
    if (saisirUneLigne(b, c))
    {
        client->pointsFidelite += pointsCommande(c) - anciensPoints;
        afficherCommandeDetail(c, client);
    }
}

/* Suppression d'une ligne (commande EN_COURS) avec reintegration du stock */
void supprimerLigneCommande(Boutique *b)
{
    Client *client;
    Commande *c;
    Produit *p;
    int indice;
    int anciensPoints;

    afficherTitre("SUPPRESSION D'UNE LIGNE");
    c = demanderCommandeEnCours(b, &client);
    if (c == NULL)
        return;

    /* Une commande garde au moins une ligne */
    if (c->nbLignes == 1)
    {
        printf("  [!] Derniere ligne : utilisez l'annulation.\n");
        return;
    }

    afficherCommandeDetail(c, client);
    indice = lireEntier("  Numero de la ligne : ", 1, c->nbLignes) - 1;

    p = trouverProduit(b, c->lignes[indice].refProduit);
    if (p != NULL)
        p->quantiteStock += c->lignes[indice].quantite;

    anciensPoints = pointsCommande(c);
    supprimerLigne(c, indice);
    client->pointsFidelite += pointsCommande(c) - anciensPoints;
    afficherCommandeDetail(c, client);
}

/* Progression EN_COURS -> EXPEDIEE -> LIVREE, sans retour */
void changerStatutCommande(Boutique *b)
{
    Client *client;
    Commande *c;

    afficherTitre("CHANGEMENT DE STATUT");
    c = demanderCommande(b, &client);
    if (c == NULL)
        return;

    if (commandeEstStatut(c, STATUT_EN_COURS))
        strcpy(c->statut, STATUT_EXPEDIEE);
    else if (commandeEstStatut(c, STATUT_EXPEDIEE))
        strcpy(c->statut, STATUT_LIVREE);
    else
    {
        printf("  [!] Statut %s : aucun changement possible.\n", c->statut);
        return;
    }
    printf("  Nouveau statut : %s\n", c->statut);
}

/* Annulation (EN_COURS uniquement) : stock reintegre et points retires */
void annulerCommande(Boutique *b)
{
    Client *client;
    Commande *c;

    afficherTitre("ANNULATION D'UNE COMMANDE");
    c = demanderCommandeEnCours(b, &client);
    if (c == NULL)
        return;

    reintegrerStock(b, c);
    client->pointsFidelite -= pointsCommande(c);
    strcpy(c->statut, STATUT_ANNULEE);
    printf("  Commande annulee.\n");
}

void afficherUneCommande(Boutique *b)
{
    Client *client;
    Commande *c;

    afficherTitre("DETAIL D'UNE COMMANDE");
    c = demanderCommande(b, &client);
    if (c != NULL)
        afficherCommandeDetail(c, client);
}

/* Liste de toutes les commandes, client par client */
void afficherToutesCommandes(Boutique *b)
{
    afficherTitre("LISTE DES COMMANDES");
    printf("  %-7s %-10s %-6s %-9s %10s %10s\n", "Numero", "Date", "Client", "Statut", "HT", "TTC");
    afficherSeparateur(57);

    for (int i = 0; i < b->nbClients; i++)
    {
        const Client *client = &b->clients[i];
        for (int j = 0; j < client->nbCommandes; j++)
        {
            const Commande *c = &client->commandes[j];
            printf("  %-7d %02d/%02d/%04d %-6d %-9s %10.2f %10.2f\n",
                   c->numero, c->dateCommande.jour, c->dateCommande.mois, c->dateCommande.annee,
                   c->idClient, c->statut, c->montantHT, c->montantTTC);
        }
    }
}
