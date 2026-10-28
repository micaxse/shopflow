#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "utils.h"
#include "produit.h"
#include "client.h"
#include "commande.h"
#include "statistique.h"
#include "initialisation.h"

/* Structure racine : toutes les donnees de l'application, en memoire uniquement */
static Boutique boutique;

/* Appelee automatiquement a la sortie : liberation complete de la memoire */
static void libererALaSortie(void)
{
    detruireBoutique(&boutique);
}

static int lireChoix(int max)
{
    return lireEntier("  Votre choix : ", 0, max);
}

/* Sous-menus : chacun boucle jusqu'au choix 0 */
static void menuProduits(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("  1. Ajouter un produit\n");
        printf("  2. Modifier un produit\n");
        printf("  3. Supprimer un produit\n");
        printf("  4. Afficher le catalogue\n");
        printf("  5. Rechercher un produit\n");
        printf("  6. Recherche multi-criteres\n");
        printf("  7. Alertes de stock\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix(7);

        switch (choix)
        {
            case 1: ajouterProduit(b);         break;
            case 2: modifierProduit(b);        break;
            case 3: supprimerProduit(b);       break;
            case 4: afficherCatalogue(b);      break;
            case 5: rechercherProduit(b);      break;
            case 6: rechercheMultiCriteres(b); break;
            case 7: afficherAlertesStock(b);   break;
            case 0:                            break;
        }
    } while (choix != 0);
}

static void menuClients(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("  1. Ajouter un client\n");
        printf("  2. Modifier un client\n");
        printf("  3. Supprimer un client\n");
        printf("  4. Afficher la liste des clients\n");
        printf("  5. Afficher la fiche d'un client\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix(5);

        switch (choix)
        {
            case 1: ajouterClient(b);        break;
            case 2: modifierClient(b);       break;
            case 3: supprimerClient(b);      break;
            case 4: afficherListeClients(b); break;
            case 5: afficherClient(b);       break;
            case 0:                          break;
        }
    } while (choix != 0);
}

static void menuCommandes(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("  1. Creer une commande\n");
        printf("  2. Afficher une commande\n");
        printf("  3. Lister toutes les commandes\n");
        printf("  4. Ajouter une ligne a une commande\n");
        printf("  5. Supprimer une ligne d'une commande\n");
        printf("  6. Faire avancer le statut\n");
        printf("  7. Annuler une commande\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix(7);

        switch (choix)
        {
            case 1: creerCommande(b);           break;
            case 2: afficherUneCommande(b);     break;
            case 3: afficherToutesCommandes(b); break;
            case 4: ajouterLigneCommande(b);    break;
            case 5: supprimerLigneCommande(b);  break;
            case 6: changerStatutCommande(b);   break;
            case 7: annulerCommande(b);         break;
            case 0:                             break;
        }
    } while (choix != 0);
}

static void menuStatistiques(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== STATISTIQUES =====\n");
        printf("  1. Chiffre d'affaires global\n");
        printf("  2. Chiffre d'affaires par periode\n");
        printf("  3. Palmares produits (top 5)\n");
        printf("  4. Palmares clients\n");
        printf("  5. Statistiques par categorie\n");
        printf("  0. Retour au menu principal\n");
        choix = lireChoix(5);

        switch (choix)
        {
            case 1: afficherChiffreAffaires(b);        break;
            case 2: afficherChiffreAffairesPeriode(b); break;
            case 3: afficherPalmaresProduits(b);       break;
            case 4: afficherPalmaresClients(b);        break;
            case 5: afficherStatistiquesCategories(b); break;
            case 0:                                    break;
        }
    } while (choix != 0);
}

int main(void)
{
    int choix;

    atexit(libererALaSortie);

    if (!initialiserDonneesTest(&boutique))
    {
        printf("  [!] Erreur d'allocation lors du chargement des donnees.\n");
        return EXIT_FAILURE;
    }

    printf("  %s - Gestion des commandes\n", boutique.nom);

    do
    {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("  1. Gestion des produits\n");
        printf("  2. Gestion des clients\n");
        printf("  3. Gestion des commandes\n");
        printf("  4. Statistiques\n");
        printf("  0. Quitter\n");
        choix = lireChoix(4);

        switch (choix)
        {
            case 1: menuProduits(&boutique);     break;
            case 2: menuClients(&boutique);      break;
            case 3: menuCommandes(&boutique);    break;
            case 4: menuStatistiques(&boutique); break;
            case 0: printf("\n  Au revoir !\n"); break;
        }
    } while (choix != 0);

    return EXIT_SUCCESS;
}
