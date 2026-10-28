#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

#define TAILLE_SAISIE 256

/* Lit une ligne au clavier et retire le '\n'. Renvoie 0 si la saisie etait trop longue. */
int lireLigne(char *buffer, int taille)
{
    size_t longueur;
    int c;

    if (fgets(buffer, taille, stdin) == NULL)
    {
        printf("\n  Fin de saisie detectee, arret du programme.\n");
        exit(EXIT_FAILURE);
    }

    longueur = strlen(buffer);
    if (longueur > 0 && buffer[longueur - 1] == '\n')
    {
        buffer[longueur - 1] = '\0';
        return 1;
    }

    /* Ligne trop longue : on vide le reste du tampon */
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 0;
}

/* Saisie d'un entier compris entre min et max (redemande tant que c'est invalide) */
int lireEntier(const char *invite, int min, int max)
{
    char saisie[TAILLE_SAISIE];
    char *fin;
    long valeur;

    while (1)
    {
        printf("%s", invite);
        if (lireLigne(saisie, TAILLE_SAISIE))
        {
            valeur = strtol(saisie, &fin, 10);
            if (fin != saisie && *fin == '\0' && valeur >= min && valeur <= max)
                return (int)valeur;
        }
        printf("  [!] Entrez un entier entre %d et %d.\n", min, max);
    }
}

/* Saisie d'un reel compris entre min et max */
float lireReel(const char *invite, float min, float max)
{
    char saisie[TAILLE_SAISIE];
    char *fin;
    float valeur;

    while (1)
    {
        printf("%s", invite);
        if (lireLigne(saisie, TAILLE_SAISIE))
        {
            valeur = strtof(saisie, &fin);
            if (fin != saisie && *fin == '\0' && valeur >= min && valeur <= max)
                return valeur;
        }
        printf("  [!] Entrez un nombre entre %.2f et %.2f.\n", min, max);
    }
}

/* Saisie d'un texte non vide de taille - 1 caracteres maximum */
void lireTexte(const char *invite, char *dest, int taille)
{
    char saisie[TAILLE_SAISIE];

    while (1)
    {
        printf("%s", invite);
        if (lireLigne(saisie, TAILLE_SAISIE) && saisie[0] != '\0' && (int)strlen(saisie) < taille)
        {
            strcpy(dest, saisie);
            return;
        }
        printf("  [!] Texte non vide de %d caracteres maximum.\n", taille - 1);
    }
}

/* Renvoie 1 pour "o", 0 pour "n" */
int lireOuiNon(const char *invite)
{
    char saisie[TAILLE_SAISIE];

    while (1)
    {
        printf("%s", invite);
        if (lireLigne(saisie, TAILLE_SAISIE))
        {
            if (strcmp(saisie, "o") == 0)
                return 1;
            if (strcmp(saisie, "n") == 0)
                return 0;
        }
        printf("  [!] Repondez par o ou n.\n");
    }
}

/* Saisie d'une date au format jj/mm/aaaa */
Date lireDate(const char *invite)
{
    char saisie[TAILLE_SAISIE];
    Date d;

    while (1)
    {
        printf("%s", invite);
        if (lireLigne(saisie, TAILLE_SAISIE)
            && sscanf(saisie, "%d/%d/%d", &d.jour, &d.mois, &d.annee) == 3
            && dateValide(d))
            return d;
        printf("  [!] Date invalide (jj/mm/aaaa, annee entre 2000 et 2100).\n");
    }
}

int estBissextile(int annee)
{
    return (annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0;
}

/* Verifie le jour selon le mois (fevrier a 29 jours les annees bissextiles) */
int dateValide(Date d)
{
    int joursParMois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxJours;

    if (d.annee < 2000 || d.annee > 2100 || d.mois < 1 || d.mois > 12)
        return 0;

    maxJours = joursParMois[d.mois - 1];
    if (d.mois == 2 && estBissextile(d.annee))
        maxJours = 29;

    return d.jour >= 1 && d.jour <= maxJours;
}

/* Vrai si le texte contient exactement "longueur" chiffres */
int estNumerique(const char *texte, int longueur)
{
    if ((int)strlen(texte) != longueur)
        return 0;
    for (int i = 0; i < longueur; i++)
        if (!isdigit((unsigned char)texte[i]))
            return 0;
    return 1;
}

/* Arrondi au centime */
float arrondir2(float valeur)
{
    return (float)((long)(valeur * 100.0f + 0.5f)) / 100.0f;
}

void afficherTitre(const char *titre)
{
    printf("\n===== %s =====\n", titre);
}

void afficherSeparateur(int largeur)
{
    printf("  ");
    for (int i = 0; i < largeur; i++)
        putchar('-');
    putchar('\n');
}
