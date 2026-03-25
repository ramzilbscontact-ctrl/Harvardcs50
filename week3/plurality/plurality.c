/**
 * CS50 - Semaine 3 : Plurality
 *
 * Systeme de vote a la pluralite (scrutin majoritaire uninominal a un tour).
 * Chaque electeur vote pour un seul candidat. Le candidat ayant recu
 * le plus de voix remporte l'election. En cas d'egalite, tous les
 * candidats a egalite sont affiches comme gagnants.
 *
 * Utilisation : ./plurality candidat1 candidat2 ... candidatN
 */

#include <cs50.h>
#include <stdio.h>
#include <string.h>

/* Nombre maximum de candidats autorises */
#define MAX 9

/* Structure representant un candidat avec son nom et son nombre de voix */
typedef struct
{
    string name;
    int votes;
} candidate;

/* Tableau global des candidats et nombre total de candidats */
candidate candidates[MAX];
int candidate_count;

/* Prototypes des fonctions */
bool vote(string name);
void print_winner(void);

int main(int argc, string argv[])
{
    /* Verification qu'au moins un candidat est fourni en argument */
    if (argc < 2)
    {
        printf("Usage: plurality [candidate ...]\n");
        return 1;
    }

    /* Le nombre de candidats correspond aux arguments (sans le nom du programme) */
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }

    /* Initialisation de chaque candidat : nom depuis argv, votes a zero */
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    /* Demande du nombre d'electeurs et collecte de chaque vote */
    int voter_count = get_int("Number of voters: ");
    for (int i = 0; i < voter_count; i++)
    {
        string name = get_string("Vote: ");

        /* Si le vote est invalide (candidat inexistant), on avertit l'electeur */
        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    /* Affichage du ou des gagnants */
    print_winner();
}

/**
 * vote - Enregistre un vote pour le candidat dont le nom correspond.
 * Parcourt le tableau des candidats et incremente le compteur de voix
 * du candidat correspondant.
 *
 * Retourne true si le vote est valide, false si le candidat n'existe pas.
 */
bool vote(string name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        /* Comparaison du nom saisi avec le nom du candidat */
        if (strcmp(candidates[i].name, name) == 0)
        {
            candidates[i].votes++;
            return true;
        }
    }
    return false;
}

/**
 * print_winner - Affiche le ou les gagnants de l'election.
 * Etape 1 : Trouver le nombre maximum de voix.
 * Etape 2 : Afficher tous les candidats ayant ce nombre de voix
 *           (gestion des egalites).
 */
void print_winner(void)
{
    /* Premiere passe : trouver le score le plus eleve */
    int max_votes = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes > max_votes)
        {
            max_votes = candidates[i].votes;
        }
    }

    /* Deuxieme passe : afficher tous les candidats ayant le score maximum */
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == max_votes)
        {
            printf("%s\n", candidates[i].name);
        }
    }
}
