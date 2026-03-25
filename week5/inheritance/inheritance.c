/**
 * CS50 - Semaine 5 : Inheritance
 *
 * Simulation de l'heritage genetique des groupes sanguins.
 * Chaque personne possede deux alleles (A, B ou O) qui determinent
 * son groupe sanguin. Un enfant herite un allele aleatoire de chaque parent.
 *
 * Le programme genere un arbre genealogique sur 3 generations en utilisant
 * la recursivite : chaque personne a deux parents, sauf la generation la
 * plus ancienne dont les alleles sont generes aleatoirement.
 *
 * Concepts cles : structures, pointeurs, allocation dynamique (malloc/free),
 * recursivite, arbre genealogique.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * Structure representant une personne dans l'arbre genealogique.
 * - parents[2] : pointeurs vers les deux parents (NULL pour la generation la plus ancienne)
 * - alleles[2] : les deux alleles du groupe sanguin ('A', 'B' ou 'O')
 */
typedef struct person
{
    struct person *parents[2];
    char alleles[2];
} person;

/* Nombre de generations a simuler */
const int GENERATIONS = 3;

/* Nombre d'espaces pour l'indentation de chaque generation dans l'affichage */
const int INDENT_LENGTH = 4;

/* Declarations des fonctions */
person *create_family(int generations);
void print_family(person *p, int generation);
void free_family(person *p);
char random_allele();

int main(void)
{
    /* Initialisation du generateur de nombres aleatoires avec le temps actuel */
    srand(time(0));

    /* Creation recursive de l'arbre genealogique complet */
    person *p = create_family(GENERATIONS);

    /* Affichage de l'arbre genealogique avec les groupes sanguins */
    print_family(p, 0);

    /* Liberation de toute la memoire allouee pour l'arbre */
    free_family(p);
}

/**
 * Cree recursivement une famille sur le nombre de generations donne.
 * Retourne un pointeur vers la personne creee (racine du sous-arbre).
 */
person *create_family(int generations)
{
    /* Allocation memoire pour une nouvelle personne */
    person *p = malloc(sizeof(person));
    if (p == NULL)
    {
        return NULL;
    }

    /* Cas recursif : s'il reste des generations a creer, on cree les parents */
    if (generations > 1)
    {
        /* Creation recursive des deux parents */
        p->parents[0] = create_family(generations - 1);
        p->parents[1] = create_family(generations - 1);

        /* L'enfant herite un allele aleatoire de chaque parent */
        /* rand() % 2 choisit l'allele 0 ou 1 du parent */
        p->alleles[0] = p->parents[0]->alleles[rand() % 2];
        p->alleles[1] = p->parents[1]->alleles[rand() % 2];
    }
    /* Cas de base : generation la plus ancienne, pas de parents */
    else
    {
        p->parents[0] = NULL;
        p->parents[1] = NULL;

        /* Alleles generes aleatoirement pour les ancetres les plus anciens */
        p->alleles[0] = random_allele();
        p->alleles[1] = random_allele();
    }

    return p;
}

/**
 * Libere recursivement la memoire de toute la famille.
 * Parcours post-ordre : on libere d'abord les parents, puis la personne.
 */
void free_family(person *p)
{
    /* Cas de base : pointeur NULL, rien a liberer */
    if (p == NULL)
    {
        return;
    }

    /* Liberation recursive des deux parents d'abord */
    free_family(p->parents[0]);
    free_family(p->parents[1]);

    /* Puis liberation de la personne elle-meme */
    free(p);
}

/**
 * Affiche l'arbre genealogique avec indentation selon la generation.
 * Generation 0 = enfant, 1 = parent, 2+ = grand-parent.
 */
void print_family(person *p, int generation)
{
    /* Cas de base : pointeur NULL */
    if (p == NULL)
    {
        return;
    }

    /* Indentation proportionnelle au niveau de generation */
    for (int i = 0; i < generation * INDENT_LENGTH; i++)
    {
        printf(" ");
    }

    /* Affichage du role (enfant, parent, grand-parent) et du groupe sanguin */
    if (generation == 0)
    {
        printf("Child (Generation %i): blood type %c%c\n", generation, p->alleles[0], p->alleles[1]);
    }
    else if (generation == 1)
    {
        printf("Parent (Generation %i): blood type %c%c\n", generation, p->alleles[0], p->alleles[1]);
    }
    else
    {
        printf("Grandparent (Generation %i): blood type %c%c\n", generation, p->alleles[0],
               p->alleles[1]);
    }

    /* Affichage recursif des parents (generation suivante) */
    print_family(p->parents[0], generation + 1);
    print_family(p->parents[1], generation + 1);
}

/**
 * Genere un allele aleatoire parmi les trois possibles : A, B ou O.
 * Chaque allele a une probabilite egale de 1/3.
 */
char random_allele()
{
    int r = rand() % 3;
    if (r == 0)
    {
        return 'A';
    }
    else if (r == 1)
    {
        return 'B';
    }
    else
    {
        return 'O';
    }
}
