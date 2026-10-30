#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produit.h"
#include "commande.h"
#include "utils.h"

/* Indice du produit dans le catalogue (actif ou non), -1 si absent */
int indiceProduit(Boutique *b, char *reference)
{
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
            return i;
    }
    return -1;
}

Produit *trouverProduit(Boutique *b, char *reference)
{
    int i = indiceProduit(b, reference);

    if (i == -1)
        return NULL;
    return &b->produits[i];
}

/* Demande une reference et renvoie le produit s'il existe et est actif */
Produit *demanderProduitActif(Boutique *b)
{
    char reference[TAILLE_REF];
    Produit *p;

    lireTexte("  Reference du produit : ", reference);
    p = trouverProduit(b, reference);
    if (p == NULL || p->actif == 0)
    {
        printf("  Produit introuvable.\n");
        return NULL;
    }
    return p;
}

/* Ajoute un produit a la fin du tableau dynamique */
int ajouterProduitCatalogue(Boutique *b, Produit *produit)
{
    Produit *nouveau;

    if (b->nbProduits == 0)
        nouveau = (Produit*) malloc(sizeof(Produit));
    else
        nouveau = (Produit*) realloc(b->produits, (b->nbProduits + 1) * sizeof(Produit));

    if (nouveau == NULL)
    {
        printf("  Memoire insuffisante.\n");
        return 0;
    }
    b->produits = nouveau;
    b->produits[b->nbProduits] = *produit;
    b->nbProduits++;
    return 1;
}

/* Renvoie 1 si le produit figure dans une commande non annulee */
int produitUtilise(Boutique *b, char *reference)
{
    Commande *c;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            c = &b->clients[i].commandes[j];
            if (c->statut != ANNULEE && indiceLigne(c, reference) != -1)
                return 1;
        }
    }
    return 0;
}

void afficherEnteteProduits()
{
    printf("  Reference\tDesignation\tCategorie\tPrix HT\tStock\tSeuil\tValeur\n");
}

void afficherProduit(Produit *p)
{
    printf("  %s\t%s\t%s\t%.2f\t%d\t%d\t%.2f\n",
           p->reference, p->designation, p->categorie, p->prixUnitaireHT,
           p->quantiteStock, p->seuilAlerte, p->prixUnitaireHT * p->quantiteStock);
}

void ajouterProduit(Boutique *b)
{
    Produit p;

    afficherTitre("AJOUT D'UN PRODUIT");
    lireTexte("  Reference : ", p.reference);
    /* L'unicite porte aussi sur les produits supprimes */
    if (indiceProduit(b, p.reference) != -1)
    {
        printf("  Cette reference existe deja.\n");
        return;
    }

    lireTexte("  Designation : ", p.designation);
    lireTexte("  Categorie : ", p.categorie);
    p.prixUnitaireHT = lireReel("  Prix unitaire HT : ", 0.01, 100000);
    p.quantiteStock = lireEntier("  Quantite en stock : ", 0, 1000000);
    p.seuilAlerte = lireEntier("  Seuil d'alerte : ", 0, 1000000);
    p.actif = 1;

    if (ajouterProduitCatalogue(b, &p))
        printf("  Produit ajoute.\n");
}

/* Modification du prix, du stock et du seuil d'alerte */
void modifierProduit(Boutique *b)
{
    Produit *p;

    afficherTitre("MODIFICATION D'UN PRODUIT");
    p = demanderProduitActif(b);
    if (p == NULL)
        return;

    p->prixUnitaireHT = lireReel("  Nouveau prix unitaire HT : ", 0.01, 100000);
    p->quantiteStock = lireEntier("  Nouveau stock : ", 0, 1000000);
    p->seuilAlerte = lireEntier("  Nouveau seuil d'alerte : ", 0, 1000000);
    printf("  Produit mis a jour.\n");
}

/* Suppression logique, refusee si le produit est dans une commande non annulee */
void supprimerProduit(Boutique *b)
{
    Produit *p;

    afficherTitre("SUPPRESSION D'UN PRODUIT");
    p = demanderProduitActif(b);
    if (p == NULL)
        return;

    if (produitUtilise(b, p->reference))
    {
        printf("  Suppression refusee : produit present dans une commande non annulee.\n");
        return;
    }
    p->actif = 0;
    printf("  Produit supprime.\n");
}

/* Catalogue des produits actifs avec valorisation du stock */
void afficherCatalogue(Boutique *b)
{
    float valeurTotale = 0;

    afficherTitre("CATALOGUE");
    afficherEnteteProduits();
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1)
        {
            afficherProduit(&b->produits[i]);
            valeurTotale = valeurTotale + b->produits[i].prixUnitaireHT * b->produits[i].quantiteStock;
        }
    }
    printf("  Valorisation du stock : %.2f EUR HT\n", valeurTotale);
}

/* Recherche par reference exacte ou par mot-cle dans la designation */
void rechercherProduit(Boutique *b)
{
    char saisie[TAILLE_DESIGNATION];
    int mode;
    int correspond;
    int trouves = 0;

    afficherTitre("RECHERCHE D'UN PRODUIT");
    printf("  1. Par reference\n");
    printf("  2. Par mot-cle\n");
    mode = lireEntier("  Votre choix : ", 1, 2);
    lireTexte("  Recherche : ", saisie);

    afficherEnteteProduits();
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (mode == 1)
            correspond = (strcmp(b->produits[i].reference, saisie) == 0);
        else
            correspond = contientMot(b->produits[i].designation, saisie);

        if (b->produits[i].actif == 1 && correspond)
        {
            afficherProduit(&b->produits[i]);
            trouves++;
        }
    }
    printf("  %d produit(s) trouve(s).\n", trouves);
}

/* Produits dont le stock est inferieur ou egal au seuil d'alerte */
void afficherAlertesStock(Boutique *b)
{
    afficherTitre("ALERTES DE STOCK");
    afficherEnteteProduits();
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && b->produits[i].quantiteStock <= b->produits[i].seuilAlerte)
            afficherProduit(&b->produits[i]);
    }
}
