/**
 * CS50 - Semaine 3 : Runoff
 *
 * Systeme de vote a elimination successive (scrutin a votes transferables).
 * Chaque electeur classe tous les candidats par ordre de preference.
 * A chaque tour, les votes sont comptes pour le candidat prefere encore
 * en lice de chaque electeur. Si un candidat obtient la majorite absolue
 * (plus de 50%), il gagne. Sinon, le(s) candidat(s) avec le moins de
 * voix sont elimines et un nouveau tour commence. En cas d'egalite
 * parfaite entre tous les candidats restants, ils sont tous declares gagnants.
 *
 * Utilisation : ./runoff candidat1 candidat2 ... candidatN
 */

#include <cs50.h>
#include <stdio.h>
#include <string.h>

/* Limites maximales pour candidats et electeurs */
#define MAX_CANDIDATES 9
#define MAX_VOTERS 100

/* Structure representant un candidat avec son nom, ses voix, et son statut d'elimination */
typedef struct
{
    string name;
    int votes;
    bool eliminated;
} candidate;

/*
 * Tableau 2D des preferences : preferences[i][j] contient l'indice du
 * candidat classe en position j par l'electeur i.
 */
int preferences[MAX_VOTERS][MAX_CANDIDATES];

/* Tableau global des candidats */
candidate candidates[MAX_CANDIDATES];

/* Nombre total d'electeurs et de candidats */
int voter_count;
int candidate_count;

/* Prototypes des fonctions */
bool vote(int voter, int rank, string name);
void tabulate(void);
bool print_winner(void);
int find_min(void);
bool is_tie(int min);
void eliminate(int min);

int main(int argc, string argv[])
{
    /* Verification qu'au moins un candidat est fourni */
    if (argc < 2)
    {
        printf("Usage: runoff [candidate ...]\n");
        return 1;
    }

    /* Comptage et validation du nombre de candidats */
    candidate_count = argc - 1;
    if (candidate_count > MAX_CANDIDATES)
    {
        printf("Maximum number of candidates is %i\n", MAX_CANDIDATES);
        return 2;
    }

    /* Initialisation des candidats : nom, zero voix, non elimine */
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
        candidates[i].eliminated = false;
    }

    /* Demande et validation du nombre d'electeurs */
    voter_count = get_int("Number of voters: ");
    if (voter_count > MAX_VOTERS)
    {
        printf("Maximum number of voters is %i\n", MAX_VOTERS);
        return 3;
    }

    /*
     * Collecte des preferences de chaque electeur.
     * Chaque electeur doit classer TOUS les candidats par ordre de preference.
     */
    for (int i = 0; i < voter_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            /* Verification que le candidat existe */
            if (!vote(i, j, name))
            {
                printf("Invalid vote.\n");
                return 4;
            }
        }
        printf("\n");
    }

    /*
     * Boucle principale de l'election : tours successifs d'elimination.
     * Continue jusqu'a ce qu'un gagnant soit trouve ou qu'il y ait egalite.
     */
    while (true)
    {
        /* Comptage des voix pour ce tour */
        tabulate();

        /* Si un candidat a la majorite absolue, il gagne */
        if (print_winner())
        {
            break;
        }

        /* Recherche du nombre minimum de voix parmi les candidats en lice */
        int min = find_min();

        /* Verification si tous les candidats restants sont a egalite */
        bool tie = is_tie(min);

        if (tie)
        {
            /* En cas d'egalite parfaite, afficher tous les candidats restants */
            for (int i = 0; i < candidate_count; i++)
            {
                if (!candidates[i].eliminated)
                {
                    printf("%s\n", candidates[i].name);
                }
            }
            break;
        }

        /* Elimination du ou des candidats ayant le minimum de voix */
        eliminate(min);

        /* Remise a zero des compteurs de voix pour le prochain tour */
        for (int i = 0; i < candidate_count; i++)
        {
            candidates[i].votes = 0;
        }
    }
}

/**
 * vote - Enregistre la preference d'un electeur pour un rang donne.
 * Cherche le candidat par son nom et stocke son indice dans le tableau
 * des preferences.
 *
 * Retourne true si le candidat est valide, false sinon.
 */
bool vote(int voter, int rank, string name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i].name, name) == 0)
        {
            /* Stocke l'indice du candidat dans les preferences de l'electeur */
            preferences[voter][rank] = i;
            return true;
        }
    }
    return false;
}

/**
 * tabulate - Comptabilise les voix pour le tour en cours.
 * Pour chaque electeur, on attribue sa voix a son candidat prefere
 * qui n'a pas encore ete elimine. On parcourt ses preferences dans
 * l'ordre jusqu'a trouver un candidat encore en lice.
 */
void tabulate(void)
{
    for (int i = 0; i < voter_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            /* Trouver le premier candidat non elimine dans les preferences */
            if (!candidates[preferences[i][j]].eliminated)
            {
                candidates[preferences[i][j]].votes++;
                break; /* La voix est attribuee, passer a l'electeur suivant */
            }
        }
    }
}

/**
 * print_winner - Verifie si un candidat a obtenu la majorite absolue
 * (plus de 50% des voix). Si oui, affiche son nom et retourne true.
 * Sinon, retourne false pour continuer l'election.
 */
bool print_winner(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        /* Majorite absolue = plus de la moitie des electeurs */
        if (candidates[i].votes > voter_count / 2)
        {
            printf("%s\n", candidates[i].name);
            return true;
        }
    }
    return false;
}

/**
 * find_min - Trouve le nombre minimum de voix parmi les candidats
 * qui n'ont pas encore ete elimines. Sert a identifier les candidats
 * a eliminer au prochain tour.
 */
int find_min(void)
{
    /* On initialise le minimum au nombre total d'electeurs (valeur maximale possible) */
    int min = voter_count;
    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated && candidates[i].votes < min)
        {
            min = candidates[i].votes;
        }
    }
    return min;
}

/**
 * is_tie - Verifie si tous les candidats restants ont le meme nombre
 * de voix (egalite parfaite). Si un seul candidat non elimine a un
 * nombre de voix different de min, ce n'est pas une egalite.
 */
bool is_tie(int min)
{
    for (int i = 0; i < candidate_count; i++)
    {
        /* Si un candidat non elimine a un nombre de voix different, pas d'egalite */
        if (!candidates[i].eliminated && candidates[i].votes != min)
        {
            return false;
        }
    }
    return true;
}

/**
 * eliminate - Elimine tous les candidats ayant le nombre minimum de voix.
 * Marque leur champ 'eliminated' a true pour qu'ils soient ignores
 * dans les tours suivants.
 */
void eliminate(int min)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated && candidates[i].votes == min)
        {
            candidates[i].eliminated = true;
        }
    }
}
