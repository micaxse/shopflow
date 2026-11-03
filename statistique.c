#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "statistique.h"
#include "client.h"
#include "commande.h"
#include "utils.h"

#define TAILLE_PALMARES 5

/* Quantite totale vendue d'un produit, hors commandes annulees */
int quantiteVendue(Boutique *b, char *reference)
{
    int total = 0;
    int k;
    Commande *c;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            c = &b->clients[i].commandes[j];
            k = indiceLigne(c, reference);
            if (c->statut != ANNULEE && k != -1)
                total = total + c->lignes[k].quantite;
        }
    }
    return total;
}

/* Tri par selection, ordre decroissant de valeur */
void trierDecroissant(Classement *t, int n)
{
    int max;
    Classement temp;

    for (int i = 0; i < n - 1; i++)
    {
        max = i;
        for (int j = i + 1; j < n; j++)
        {
            if (t[j].valeur > t[max].valeur)
                max = j;
        }
        temp = t[i];
        t[i] = t[max];
        t[max] = temp;
    }
}

/* CA HT et TTC hors commandes annulees ; mois = 0 ou annee = 0 : pas de filtre */
void cumulerChiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC)
{
    Commande *c;

    *totalHT = 0;
    *totalTTC = 0;
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            c = &b->clients[i].commandes[j];
            if (c->statut != ANNULEE
                && (annee == 0 || c->dateCommande.annee == annee)
                && (mois == 0 || c->dateCommande.mois == mois))
            {
                *totalHT = *totalHT + c->montantHT;
                *totalTTC = *totalTTC + c->montantTTC;
            }
        }
    }
}

void afficherChiffreAffaires(Boutique *b)
{
    float totalHT, totalTTC;

    afficherTitre("CHIFFRE D'AFFAIRES GLOBAL");
    cumulerChiffreAffaires(b, 0, 0, &totalHT, &totalTTC);
    printf("  Total HT  : %.2f EUR\n", totalHT);
    printf("  Total TTC : %.2f EUR\n", totalTTC);
}

/* CA pour un mois donne ou pour une annee */
void afficherChiffreAffairesPeriode(Boutique *b)
{
    int choix, annee, mois = 0;
    float totalHT, totalTTC;

    afficherTitre("CHIFFRE D'AFFAIRES PAR PERIODE");
    printf("  1. Par mois\n");
    printf("  2. Par annee\n");
    choix = lireEntier("  Votre choix : ", 1, 2);
    annee = lireEntier("  Annee : ", 2000, 2100);
    if (choix == 1)
        mois = lireEntier("  Mois (1-12) : ", 1, 12);

    cumulerChiffreAffaires(b, mois, annee, &totalHT, &totalTTC);
    printf("  Total HT  : %.2f EUR\n", totalHT);
    printf("  Total TTC : %.2f EUR\n", totalTTC);
}

/* Top 5 des produits par quantite vendue */
void afficherPalmaresProduits(Boutique *b)
{
    int n = b->nbProduits;
    Classement *t = (Classement*) malloc(n * sizeof(Classement));
    Produit *p;

    afficherTitre("PALMARES PRODUITS (TOP 5)");
    if (t == NULL)
    {
        printf("  Memoire insuffisante.\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        t[i].indice = i;
        t[i].valeur = quantiteVendue(b, b->produits[i].reference);
    }
    trierDecroissant(t, n);

    printf("  Rang\tReference\tDesignation\tQte vendue\n");
    for (int i = 0; i < n && i < TAILLE_PALMARES; i++)
    {
        p = &b->produits[t[i].indice];
        printf("  %d\t%s\t%s\t%.0f\n", i + 1, p->reference, p->designation, t[i].valeur);
    }
    free(t);
    t = NULL;
}

/* Classement des clients par chiffre d'affaires HT */
void afficherPalmaresClients(Boutique *b)
{
    int n = b->nbClients;
    Classement *t = (Classement*) malloc(n * sizeof(Classement));
    float totalTTC;
    Client *client;

    afficherTitre("PALMARES CLIENTS");
    if (t == NULL)
    {
        printf("  Memoire insuffisante.\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        t[i].indice = i;
        chiffreAffairesClient(&b->clients[i], &t[i].valeur, &totalTTC);
    }
    trierDecroissant(t, n);

    printf("  Rang\tID\tPrenom\tNom\tCA HT\n");
    for (int i = 0; i < n; i++)
    {
        client = &b->clients[t[i].indice];
        printf("  %d\t%d\t%s\t%s\t%.2f\n", i + 1, client->idClient,
               client->prenom, client->nom, t[i].valeur);
    }
    free(t);
    t = NULL;
}
