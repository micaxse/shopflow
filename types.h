#ifndef TYPES_H
#define TYPES_H

#define TAILLE_REF 12
#define TAILLE_DESIGNATION 60
#define TAILLE_CATEGORIE 30
#define TAILLE_RUE 80
#define TAILLE_VILLE 50
#define TAILLE_CP 6
#define TAILLE_PAYS 50
#define TAILLE_NOM 50
#define TAILLE_EMAIL 80
#define TAILLE_TEL 15

#define TAUX_TVA 20.0
#define FRAIS_PORT 5.90
#define SEUIL_PORT_GRATUIT 60.0
#define EUROS_PAR_POINT 10.0

#define PREMIER_NUMERO_COMMANDE 1001

typedef enum
{
    EN_COURS, EXPEDIEE, LIVREE, ANNULEE
} Statut;

typedef struct
{
    int jour;
    int mois;
    int annee;
} Date;

typedef struct
{
    char rue[TAILLE_RUE];
    char ville[TAILLE_VILLE];
    char codePostal[TAILLE_CP];
    char pays[TAILLE_PAYS];
} Adresse;

typedef struct
{
    char reference[TAILLE_REF];
    char designation[TAILLE_DESIGNATION];
    char categorie[TAILLE_CATEGORIE];
    float prixUnitaireHT;
    int quantiteStock;
    int seuilAlerte;
    int actif;
} Produit;

typedef struct
{
    char refProduit[TAILLE_REF];
    char designation[TAILLE_DESIGNATION];
    int quantite;
    float prixUnitaireHT;
    float sousTotalHT;
} LigneCommande;

typedef struct
{
    int numero;
    int idClient;
    Date dateCommande;
    Statut statut;
    int nbLignes;
    LigneCommande *lignes;
    float montantBrutHT;
    float tauxRemise;
    float montantRemise;
    float montantHT;
    float montantTVA;
    float montantTTC;
    float fraisPort;
    Adresse adresseLivraison;
} Commande;

typedef struct
{
    int idClient;
    char nom[TAILLE_NOM];
    char prenom[TAILLE_NOM];
    char email[TAILLE_EMAIL];
    char telephone[TAILLE_TEL];
    Adresse adresse;
    int pointsFidelite;
    int nbCommandes;
    Commande *commandes;
    int actif;
} Client;

typedef struct
{
    char nom[TAILLE_NOM];
    Produit *produits;
    int nbProduits;
    Client *clients;
    int nbClients;
    int numeroSuivant;
    int idClientSuivant;
} Boutique;

#endif
