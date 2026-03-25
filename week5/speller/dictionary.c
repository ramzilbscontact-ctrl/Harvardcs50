/**
 * CS50 - Semaine 5 : Speller
 *
 * Implementation d'un correcteur orthographique utilisant une table de hachage.
 * Le dictionnaire est charge en memoire dans une table de hachage pour permettre
 * une recherche rapide de chaque mot du texte a verifier.
 *
 * Structure de donnees : table de hachage avec chainage (listes chainees)
 * pour gerer les collisions. La fonction de hachage utilise les deux premieres
 * lettres du mot pour une distribution sur 676 compartiments (26 x 26).
 *
 * Fonctions implementees :
 * - hash()   : calcule l'indice dans la table pour un mot donne
 * - load()   : charge le dictionnaire en memoire
 * - check()  : verifie si un mot existe dans le dictionnaire
 * - size()   : retourne le nombre de mots dans le dictionnaire
 * - unload() : libere toute la memoire utilisee par le dictionnaire
 */

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

/**
 * Structure d'un noeud de la liste chainee.
 * Chaque noeud contient un mot et un pointeur vers le noeud suivant.
 */
typedef struct node
{
    char word[LENGTH + 1]; /* Le mot (LENGTH + 1 pour le caractere nul '\0') */
    struct node *next;     /* Pointeur vers le prochain noeud (ou NULL) */
} node;

/* Nombre de compartiments (buckets) dans la table de hachage : 26 * 26 = 676 */
const unsigned int N = 26 * 26;

/* La table de hachage : tableau de pointeurs vers des listes chainees */
node *table[N];

/* Compteur global du nombre de mots charges dans le dictionnaire */
unsigned int word_count = 0;

/**
 * Fonction de hachage : calcule un indice a partir d'un mot.
 * Utilise les deux premieres lettres pour creer un index entre 0 et 675.
 * Premiere lettre * 26 + deuxieme lettre (insensible a la casse).
 */
unsigned int hash(const char *word)
{
    /* Calcul de l'indice base sur la premiere lettre (convertie en majuscule) */
    unsigned int h = (toupper(word[0]) - 'A') * 26;

    /* Si le mot a plus d'une lettre, ajouter la contribution de la deuxieme lettre */
    if (strlen(word) > 1)
    {
        h += toupper(word[1]) - 'A';
    }

    /* Modulo N pour rester dans les limites de la table */
    return h % N;
}

/**
 * Charge le dictionnaire en memoire.
 * Lit chaque mot du fichier dictionnaire et l'insere dans la table de hachage.
 * Retourne true si le chargement reussit, false sinon.
 */
bool load(const char *dictionary)
{
    /* Ouverture du fichier dictionnaire en lecture */
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false;
    }

    /* Tampon pour lire un mot a la fois */
    char word[LENGTH + 1];

    /* Lecture de chaque mot du dictionnaire jusqu'a la fin du fichier */
    while (fscanf(file, "%s", word) != EOF)
    {
        /* Allocation memoire pour un nouveau noeud */
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            fclose(file);
            return false;
        }

        /* Copie du mot dans le noeud */
        strcpy(n->word, word);

        /* Calcul de l'indice dans la table de hachage */
        unsigned int index = hash(word);

        /* Insertion en tete de la liste chainee (O(1)) :
         * Le nouveau noeud pointe vers l'ancien premier element,
         * puis la table pointe vers le nouveau noeud */
        n->next = table[index];
        table[index] = n;

        /* Incrementation du compteur de mots */
        word_count++;
    }

    fclose(file);
    return true;
}

/**
 * Verifie si un mot est present dans le dictionnaire.
 * La recherche est insensible a la casse (strcasecmp).
 * Retourne true si le mot est trouve, false sinon.
 */
bool check(const char *word)
{
    /* Calcul de l'indice du mot dans la table de hachage */
    unsigned int index = hash(word);

    /* Parcours de la liste chainee a cet indice */
    node *cursor = table[index];
    while (cursor != NULL)
    {
        /* Comparaison insensible a la casse entre le mot cherche et le mot du noeud */
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true; /* Mot trouve dans le dictionnaire */
        }
        cursor = cursor->next; /* Passage au noeud suivant */
    }

    return false; /* Mot non trouve : faute d'orthographe */
}

/**
 * Retourne le nombre de mots charges dans le dictionnaire.
 */
unsigned int size(void)
{
    return word_count;
}

/**
 * Libere toute la memoire utilisee par la table de hachage.
 * Parcourt chaque compartiment et libere tous les noeuds de sa liste chainee.
 * Retourne true quand la liberation est terminee.
 */
bool unload(void)
{
    /* Parcours de chaque compartiment de la table */
    for (int i = 0; i < N; i++)
    {
        node *cursor = table[i];

        /* Liberation de chaque noeud de la liste chainee */
        while (cursor != NULL)
        {
            node *tmp = cursor;      /* Sauvegarde du noeud courant */
            cursor = cursor->next;   /* Avancement au noeud suivant */
            free(tmp);               /* Liberation du noeud sauvegarde */
        }
    }

    return true;
}
