#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client.h"
#include "commande.h"
#include "utils.h"

/* Indice du client dans le repertoire (actif ou non), -1 si absent */
int indiceClient(Boutique *b, int idClient)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient == idClient)
            return i;
    }
    return -1;
}

Client *trouverClient(Boutique *b, int idClient)
{
    int i = indiceClient(b, idClient);

    if (i == -1)
        return NULL;
    return &b->clients[i];
}

/* Demande un identifiant et renvoie le client s'il existe et est actif */
Client *demanderClientActif(Boutique *b)
{
    int id = lireEntier("  Identifiant du client : ", 1, 100000);
    Client *client = trouverClient(b, id);

    if (client == NULL || client->actif == 0)
    {
        printf("  Client introuvable.\n");
        return NULL;
    }
    return client;
}

/* Renvoie 1 si l'email est deja utilise par un autre client */
int emailExiste(Boutique *b, char *email, int idIgnore)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient != idIgnore && strcmp(b->clients[i].email, email) == 0)
            return 1;
    }
    return 0;
}

/* Ajoute un client a la fin du tableau dynamique */
int ajouterClientRepertoire(Boutique *b, Client *client)
{
    Client *nouveau;

    if (b->nbClients == 0)
        nouveau = (Client*) malloc(sizeof(Client));
    else
        nouveau = (Client*) realloc(b->clients, (b->nbClients + 1) * sizeof(Client));

    if (nouveau == NULL)
    {
        printf("  Memoire insuffisante.\n");
        return 0;
    }
    b->clients = nouveau;
    b->clients[b->nbClients] = *client;
    b->nbClients++;
    return 1;
}

/* Chiffre d'affaires HT et TTC du client, hors commandes annulees */
void chiffreAffairesClient(Client *client, float *totalHT, float *totalTTC)
{
    *totalHT = 0;
    *totalTTC = 0;
    for (int i = 0; i < client->nbCommandes; i++)
    {
        if (client->commandes[i].statut != ANNULEE)
        {
            *totalHT = *totalHT + client->commandes[i].montantHT;
            *totalTTC = *totalTTC + client->commandes[i].montantTTC;
        }
    }
}

void afficherAdresse(Adresse *a)
{
    printf("%s, %s %s, %s", a->rue, a->codePostal, a->ville, a->pays);
}

void saisirAdresse(Adresse *a)
{
    lireTexte("  Rue : ", a->rue);
    lireTexte("  Ville : ", a->ville);
    do
    {
        lireTexte("  Code postal (5 chiffres) : ", a->codePostal);
    } while (!estNumerique(a->codePostal, 5));
    lireTexte("  Pays : ", a->pays);
}

/* Saisie de l'email (avec '@', unique) et du telephone (10 chiffres) */
void saisirCoordonnees(Boutique *b, Client *c)
{
    int valide = 0;

    do
    {
        lireTexte("  Email : ", c->email);
        if (!contientArobase(c->email))
            printf("  L'email doit contenir '@'.\n");
        else if (emailExiste(b, c->email, c->idClient))
            printf("  Cet email est deja utilise.\n");
        else
            valide = 1;
    } while (!valide);

    do
    {
        lireTexte("  Telephone (10 chiffres) : ", c->telephone);
    } while (!estNumerique(c->telephone, 10));
}

void ajouterClient(Boutique *b)
{
    Client c;

    afficherTitre("AJOUT D'UN CLIENT");
    c.idClient = b->idClientSuivant;
    lireTexte("  Nom : ", c.nom);
    lireTexte("  Prenom : ", c.prenom);
    saisirCoordonnees(b, &c);
    saisirAdresse(&c.adresse);

    c.pointsFidelite = 0;
    c.nbCommandes = 0;
    c.commandes = NULL;
    c.actif = 1;

    if (ajouterClientRepertoire(b, &c))
    {
        b->idClientSuivant++;
        printf("  Client ajoute avec l'identifiant %d.\n", c.idClient);
    }
}

/* Modification des coordonnees et de l'adresse */
void modifierClient(Boutique *b)
{
    Client *client;

    afficherTitre("MODIFICATION D'UN CLIENT");
    client = demanderClientActif(b);
    if (client == NULL)
        return;

    saisirCoordonnees(b, client);
    saisirAdresse(&client->adresse);
    printf("  Client mis a jour.\n");
}

/* Suppression logique, refusee si le client a des commandes non annulees */
void supprimerClient(Boutique *b)
{
    Client *client;

    afficherTitre("SUPPRESSION D'UN CLIENT");
    client = demanderClientActif(b);
    if (client == NULL)
        return;

    for (int i = 0; i < client->nbCommandes; i++)
    {
        if (client->commandes[i].statut != ANNULEE)
        {
            printf("  Suppression refusee : le client a des commandes non annulees.\n");
            return;
        }
    }
    client->actif = 0;
    printf("  Client supprime.\n");
}

/* Liste des clients actifs avec nombre de commandes et chiffre d'affaires */
void afficherListeClients(Boutique *b)
{
    float totalHT;
    float totalTTC;

    afficherTitre("LISTE DES CLIENTS");
    printf("  ID\tPrenom\tNom\tEmail\tCommandes\tCA HT\tCA TTC\n");
    for (int i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].actif == 1)
        {
            chiffreAffairesClient(&b->clients[i], &totalHT, &totalTTC);
            printf("  %d\t%s\t%s\t%s\t%d\t%.2f\t%.2f\n",
                   b->clients[i].idClient, b->clients[i].prenom, b->clients[i].nom,
                   b->clients[i].email, b->clients[i].nbCommandes, totalHT, totalTTC);
        }
    }
}

/* Fiche detaillee avec l'historique des commandes */
void afficherClient(Boutique *b)
{
    Client *client;

    afficherTitre("FICHE CLIENT");
    client = demanderClientActif(b);
    if (client == NULL)
        return;

    printf("  Client %d : %s %s\n", client->idClient, client->prenom, client->nom);
    printf("  Email     : %s\n", client->email);
    printf("  Telephone : %s\n", client->telephone);
    printf("  Adresse   : ");
    afficherAdresse(&client->adresse);
    printf("\n  Fidelite  : %d point(s)\n", client->pointsFidelite);

    printf("\n  Historique des commandes :\n");
    for (int i = 0; i < client->nbCommandes; i++)
        afficherCommandeDetail(&client->commandes[i], client);
}
