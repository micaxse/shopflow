#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commande.h"
#include "client.h"
#include "produit.h"
#include "utils.h"

void afficherStatut(Statut s)
{
    switch (s)
    {
        case EN_COURS: printf("EN_COURS"); break;
        case EXPEDIEE: printf("EXPEDIEE"); break;
        case LIVREE:   printf("LIVREE");   break;
        case ANNULEE:  printf("ANNULEE");  break;
    }
}

/* Palier de remise determine sur le montant HT brut */
float tauxRemisePourMontant(float montantBrutHT)
{
    if (montantBrutHT >= 600)
        return 15;
    if (montantBrutHT >= 300)
        return 10;
    if (montantBrutHT >= 100)
        return 5;
    return 0;
}

/* Calcul en cascade : sous-totaux des lignes -> brut -> remise -> HT -> TVA -> port -> TTC */
void calculCommande(Commande *c)
{
    float brut = 0;

    for (int i = 0; i < c->nbLignes; i++)
    {
        c->lignes[i].sousTotalHT = c->lignes[i].quantite * c->lignes[i].prixUnitaireHT;
        brut = brut + c->lignes[i].sousTotalHT;
    }

    c->montantBrutHT = brut;
    c->tauxRemise = tauxRemisePourMontant(c->montantBrutHT);
    c->montantRemise = c->montantBrutHT * c->tauxRemise / 100;
    c->montantHT = c->montantBrutHT - c->montantRemise;
    c->montantTVA = c->montantHT * TAUX_TVA / 100;
    if (c->montantBrutHT >= SEUIL_PORT_GRATUIT)
        c->fraisPort = 0;
    else
        c->fraisPort = FRAIS_PORT;
    c->montantTTC = c->montantHT + c->montantTVA + c->fraisPort;
}

/* 1 point par tranche de 10 EUR TTC (port inclus) */
int pointsCommande(Commande *c)
{
    int points = c->montantTTC / EUROS_PAR_POINT;
    return points;
}

/* Prepare une commande vide EN_COURS */
void initialiserCommande(Commande *c, int numero, Client *client, Date date)
{
    c->lignes = NULL;
    c->nbLignes = 0;
    c->numero = numero;
    c->idClient = client->idClient;
    c->dateCommande = date;
    c->statut = EN_COURS;
    c->adresseLivraison = client->adresse;
    calculCommande(c);
}

void libererCommande(Commande *c)
{
    free(c->lignes);
    c->lignes = NULL;
    c->nbLignes = 0;
}

/* Indice de la ligne portant cette reference, -1 si absente */
int indiceLigne(Commande *c, char *reference)
{
    for (int i = 0; i < c->nbLignes; i++)
    {
        if (strcmp(c->lignes[i].refProduit, reference) == 0)
            return i;
    }
    return -1;
}

/* Ajoute une ligne ; si la reference existe deja, la quantite est cumulee sur la meme ligne */
int ajouterLigne(Commande *c, Produit *produit, int quantite)
{
    int i = indiceLigne(c, produit->reference);
    LigneCommande *nouveau;

    if (i != -1)
    {
        c->lignes[i].quantite = c->lignes[i].quantite + quantite;
        calculCommande(c);
        return 1;
    }

    if (c->nbLignes == 0)
        nouveau = (LigneCommande*) malloc(sizeof(LigneCommande));
    else
        nouveau = (LigneCommande*) realloc(c->lignes, (c->nbLignes + 1) * sizeof(LigneCommande));

    if (nouveau == NULL)
        return 0;
    c->lignes = nouveau;

    /* Designation et prix figes au moment de la vente */
    i = c->nbLignes;
    strcpy(c->lignes[i].refProduit, produit->reference);
    strcpy(c->lignes[i].designation, produit->designation);
    c->lignes[i].quantite = quantite;
    c->lignes[i].prixUnitaireHT = produit->prixUnitaireHT;
    c->nbLignes++;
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

/* Copie la commande dans l'historique du client */
int rattacherCommande(Client *client, Commande *c)
{
    Commande *nouveau;

    if (client->nbCommandes == 0)
        nouveau = (Commande*) malloc(sizeof(Commande));
    else
        nouveau = (Commande*) realloc(client->commandes, (client->nbCommandes + 1) * sizeof(Commande));

    if (nouveau == NULL)
        return 0;
    client->commandes = nouveau;
    client->commandes[client->nbCommandes] = *c;
    client->nbCommandes++;
    return 1;
}

/* Recherche une commande par numero dans tous les clients et renvoie aussi son proprietaire */
Commande *trouverCommande(Boutique *b, int numero, Client **proprietaire)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            if (b->clients[i].commandes[j].numero == numero)
            {
                *proprietaire = &b->clients[i];
                return &b->clients[i].commandes[j];
            }
        }
    }
    return NULL;
}

/* Remet en stock toutes les quantites de la commande */
void reintegrerStock(Boutique *b, Commande *c)
{
    Produit *p;

    for (int i = 0; i < c->nbLignes; i++)
    {
        p = trouverProduit(b, c->lignes[i].refProduit);
        if (p != NULL)
            p->quantiteStock = p->quantiteStock + c->lignes[i].quantite;
    }
}

/* Detail : lignes, remise, TVA, frais de port et total TTC */
void afficherCommandeDetail(Commande *c, Client *client)
{
    printf("\n  Commande %d du %d/%d/%d - ", c->numero,
           c->dateCommande.jour, c->dateCommande.mois, c->dateCommande.annee);
    afficherStatut(c->statut);
    printf(" - client %d (%s %s)\n", client->idClient, client->prenom, client->nom);
    printf("  Livraison : ");
    afficherAdresse(&c->adresseLivraison);
    printf("\n");

    printf("  N\tReference\tDesignation\tQte\tPU HT\tSous-total\n");
    for (int i = 0; i < c->nbLignes; i++)
    {
        printf("  %d\t%s\t%s\t%d\t%.2f\t%.2f\n", i + 1, c->lignes[i].refProduit,
               c->lignes[i].designation, c->lignes[i].quantite,
               c->lignes[i].prixUnitaireHT, c->lignes[i].sousTotalHT);
    }

    printf("  Montant brut HT : %.2f EUR\n", c->montantBrutHT);
    printf("  Remise (%.0f pourcent) : %.2f EUR\n", c->tauxRemise, c->montantRemise);
    printf("  Montant HT : %.2f EUR\n", c->montantHT);
    printf("  TVA (20 pourcent) : %.2f EUR\n", c->montantTVA);
    printf("  Frais de port : %.2f EUR\n", c->fraisPort);
    printf("  Total TTC : %.2f EUR\n", c->montantTTC);
}

/* Saisit une ligne : le stock est controle puis decremente */
int saisirUneLigne(Boutique *b, Commande *c)
{
    Produit *p = demanderProduitActif(b);
    int quantite;

    if (p == NULL)
        return 0;
    if (p->quantiteStock == 0)
    {
        printf("  Produit en rupture de stock.\n");
        return 0;
    }

    quantite = lireEntier("  Quantite : ", 1, p->quantiteStock);
    if (!ajouterLigne(c, p, quantite))
    {
        printf("  Memoire insuffisante.\n");
        return 0;
    }
    p->quantiteStock = p->quantiteStock - quantite;
    return 1;
}

Commande *demanderCommande(Boutique *b, Client **client)
{
    int numero = lireEntier("  Numero de commande : ", 1, 100000);
    Commande *c = trouverCommande(b, numero, client);

    if (c == NULL)
        printf("  Commande introuvable.\n");
    return c;
}

/* Comme demanderCommande, mais uniquement pour une commande EN_COURS */
Commande *demanderCommandeEnCours(Boutique *b, Client **client)
{
    Commande *c = demanderCommande(b, client);

    if (c != NULL && c->statut != EN_COURS)
    {
        printf("  Impossible : la commande est ");
        afficherStatut(c->statut);
        printf(".\n");
        return NULL;
    }
    return c;
}

/* Creation : choix du client, saisie des lignes, rattachement au client */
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
    initialiserCommande(&c, b->numeroSuivant, client, date);

    do
    {
        saisirUneLigne(b, &c);
    } while (lireEntier("  Autre ligne ? (1 = oui, 0 = non) : ", 0, 1) == 1);

    if (c.nbLignes == 0)
    {
        printf("  Commande vide : creation abandonnee.\n");
        libererCommande(&c);
        return;
    }

    if (!rattacherCommande(client, &c))
    {
        printf("  Memoire insuffisante.\n");
        reintegrerStock(b, &c);
        libererCommande(&c);
        return;
    }

    client->pointsFidelite = client->pointsFidelite + pointsCommande(&c);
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
        client->pointsFidelite = client->pointsFidelite + pointsCommande(c) - anciensPoints;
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
        printf("  Derniere ligne : utilisez l'annulation.\n");
        return;
    }

    afficherCommandeDetail(c, client);
    indice = lireEntier("  Numero de la ligne : ", 1, c->nbLignes) - 1;

    p = trouverProduit(b, c->lignes[indice].refProduit);
    if (p != NULL)
        p->quantiteStock = p->quantiteStock + c->lignes[indice].quantite;

    anciensPoints = pointsCommande(c);
    supprimerLigne(c, indice);
    client->pointsFidelite = client->pointsFidelite + pointsCommande(c) - anciensPoints;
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

    if (c->statut == EN_COURS)
        c->statut = EXPEDIEE;
    else if (c->statut == EXPEDIEE)
        c->statut = LIVREE;
    else
    {
        printf("  Aucun changement possible pour cette commande.\n");
        return;
    }
    printf("  Nouveau statut : ");
    afficherStatut(c->statut);
    printf("\n");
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
    client->pointsFidelite = client->pointsFidelite - pointsCommande(c);
    c->statut = ANNULEE;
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
    Commande *c;

    afficherTitre("LISTE DES COMMANDES");
    printf("  Numero\tDate\t\tClient\tStatut\t\tHT\tTTC\n");
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            c = &b->clients[i].commandes[j];
            printf("  %d\t%d/%d/%d\t%d\t", c->numero, c->dateCommande.jour,
                   c->dateCommande.mois, c->dateCommande.annee, c->idClient);
            afficherStatut(c->statut);
            printf("\t%.2f\t%.2f\n", c->montantHT, c->montantTTC);
        }
    }
}
