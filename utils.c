#include <stdio.h>
#include <string.h>
#include "utils.h"

/* Saisie d'un entier entre min et max (redemande tant que c'est invalide) */
int lireEntier(char *message, int min, int max)
{
    int valeur;

    do
    {
        printf("%s", message);
        scanf("%d", &valeur);
        if (valeur < min || valeur > max)
            printf("  Entrez un entier entre %d et %d.\n", min, max);
    } while (valeur < min || valeur > max);

    return valeur;
}

/* Saisie d'un reel entre min et max */
float lireReel(char *message, float min, float max)
{
    float valeur;

    do
    {
        printf("%s", message);
        scanf("%f", &valeur);
        if (valeur < min || valeur > max)
            printf("  Entrez un nombre entre %.2f et %.2f.\n", min, max);
    } while (valeur < min || valeur > max);

    return valeur;
}

/* Saisie d'un mot (sans espace) */
void lireTexte(char *message, char *dest)
{
    printf("%s", message);
    scanf("%s", dest);
}

/* Saisie d'une date au format jj/mm/aaaa */
Date lireDate(char *message)
{
    Date d;

    do
    {
        printf("%s", message);
        scanf("%d/%d/%d", &d.jour, &d.mois, &d.annee);
        if (!dateValide(d))
            printf("  Date invalide.\n");
    } while (!dateValide(d));

    return d;
}

int dateValide(Date d)
{
    if (d.jour < 1 || d.jour > 31)
        return 0;
    if (d.mois < 1 || d.mois > 12)
        return 0;
    if (d.annee < 2000 || d.annee > 2100)
        return 0;
    return 1;
}

/* Renvoie 1 si le texte contient exactement "longueur" chiffres */
int estNumerique(char *texte, int longueur)
{
    int n = strlen(texte);

    if (n != longueur)
        return 0;
    for (int i = 0; i < n; i++)
    {
        if (texte[i] < '0' || texte[i] > '9')
            return 0;
    }
    return 1;
}

int contientArobase(char *texte)
{
    int n = strlen(texte);

    for (int i = 0; i < n; i++)
    {
        if (texte[i] == '@')
            return 1;
    }
    return 0;
}

/* Renvoie 1 si mot apparait dans texte */
int contientMot(char *texte, char *mot)
{
    int n = strlen(texte);
    int m = strlen(mot);
    int j;

    for (int i = 0; i + m <= n; i++)
    {
        j = 0;
        while (j < m && texte[i + j] == mot[j])
            j++;
        if (j == m)
            return 1;
    }
    return 0;
}

void afficherTitre(char *titre)
{
    printf("\n===== %s =====\n", titre);
}
