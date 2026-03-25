/**
 * CS50 - Semaine 3 : Tideman
 *
 * Systeme de vote Tideman (aussi appele "Ranked Pairs" ou paires ordonnees).
 * C'est une methode de Condorcet qui garantit l'election du candidat
 * qui battrait tous les autres en duel. L'algorithme fonctionne en 4 etapes :
 *   1. Enregistrer les preferences de chaque electeur (classement complet).
 *   2. Creer des paires gagnant/perdant pour chaque confrontation directe.
 *   3. Trier les paires par force de victoire decroissante.
 *   4. Verrouiller les paires dans un graphe oriente sans creer de cycle.
 * Le gagnant est la "source" du graphe : le candidat vers lequel aucune
 * fleche ne pointe (aucun candidat ne le bat dans le graphe final).
 *
 * Utilisation : ./tideman candidat1 candidat2 ... candidatN
 */

#include <cs50.h>
#include <stdio.h>
#include <string.h>

/* Nombre maximum de candidats */
#define MAX 9

/*
 * preferences[i][j] = nombre d'electeurs qui preferent le candidat i
 * au candidat j. C'est une matrice de preferences directes.
 */
int preferences[MAX][MAX];

/*
 * locked[i][j] = true signifie qu'il existe une fleche verrouillee
 * de i vers j dans le graphe (i bat j de maniere definitive).
 */
bool locked[MAX][MAX];

/* Structure representant une paire gagnant/perdant */
typedef struct
{
    int winner;
    int loser;
} pair;

/* Tableau des noms de candidats */
string candidates[MAX];

/*
 * Tableau de toutes les paires gagnant/perdant.
 * Le nombre maximum de paires est C(n,2) = n*(n-1)/2 (combinaisons de 2 parmi n).
 */
pair pairs[MAX * (MAX - 1) / 2];

/* Nombre de paires et de candidats */
int pair_count;
int candidate_count;

/* Prototypes des fonctions */
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
bool creates_cycle(int winner, int loser);
void lock_pairs(void);
void print_winner(void);

int main(int argc, string argv[])
{
    /* Verification qu'au moins un candidat est fourni */
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    /* Comptage et validation du nombre de candidats */
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }

    /* Initialisation des noms de candidats depuis les arguments */
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    /* Initialisation des matrices de preferences et de verrouillage a zero/false */
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            preferences[i][j] = 0;
            locked[i][j] = false;
        }
    }

    pair_count = 0;

    /* Collecte des votes : chaque electeur classe tous les candidats */
    int voter_count = get_int("Number of voters: ");
    for (int i = 0; i < voter_count; i++)
    {
        /* Tableau temporaire pour stocker le classement de cet electeur */
        int ranks[candidate_count];

        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        /* Mise a jour de la matrice de preferences avec ce classement */
        record_preferences(ranks);
        printf("\n");
    }

    /*
     * Pipeline de l'algorithme Tideman :
     * 1. Creer les paires a partir de la matrice de preferences
     * 2. Trier les paires par force de victoire decroissante
     * 3. Verrouiller les paires sans creer de cycle dans le graphe
     * 4. Afficher le gagnant (la source du graphe)
     */
    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
}

/**
 * vote - Enregistre le choix d'un electeur pour un rang donne.
 * Cherche le candidat par son nom et stocke son indice dans le
 * tableau ranks[] a la position correspondant au rang.
 *
 * Retourne true si le candidat existe, false sinon.
 */
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i], name) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

/**
 * record_preferences - Met a jour la matrice de preferences globale
 * a partir du classement d'un electeur. Pour chaque paire (i, j) ou
 * le candidat ranks[i] est classe avant ranks[j], on incremente
 * preferences[ranks[i]][ranks[j]], ce qui signifie qu'un electeur de
 * plus prefere ranks[i] a ranks[j].
 */
void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            /* Le candidat au rang i est prefere a celui au rang j */
            preferences[ranks[i]][ranks[j]]++;
        }
    }
}

/**
 * add_pairs - Cree les paires gagnant/perdant a partir de la matrice
 * de preferences. Pour chaque confrontation directe entre deux candidats,
 * si l'un est prefere a l'autre par plus d'electeurs, une paire est creee.
 * Les egalites sont ignorees (aucune paire n'est ajoutee).
 */
void add_pairs(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                /* Le candidat i bat le candidat j */
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
            else if (preferences[j][i] > preferences[i][j])
            {
                /* Le candidat j bat le candidat i */
                pairs[pair_count].winner = j;
                pairs[pair_count].loser = i;
                pair_count++;
            }
            /* Si egalite, aucune paire n'est ajoutee */
        }
    }
}

/**
 * sort_pairs - Trie les paires par force de victoire decroissante
 * en utilisant un tri a bulles (bubble sort).
 * La force de victoire est la difference entre le nombre d'electeurs
 * qui preferent le gagnant et ceux qui preferent le perdant.
 * Les victoires les plus ecrasantes sont traitees en premier.
 */
void sort_pairs(void)
{
    for (int i = 0; i < pair_count - 1; i++)
    {
        for (int j = 0; j < pair_count - i - 1; j++)
        {
            /* Calcul de la force de victoire de la paire j */
            int strength_j = preferences[pairs[j].winner][pairs[j].loser] -
                             preferences[pairs[j].loser][pairs[j].winner];

            /* Calcul de la force de victoire de la paire j+1 */
            int strength_next = preferences[pairs[j + 1].winner][pairs[j + 1].loser] -
                                preferences[pairs[j + 1].loser][pairs[j + 1].winner];

            /* Si la paire suivante a une force superieure, echanger les deux */
            if (strength_j < strength_next)
            {
                pair temp = pairs[j];
                pairs[j] = pairs[j + 1];
                pairs[j + 1] = temp;
            }
        }
    }
}

/**
 * creates_cycle - Verifie recursivement si l'ajout d'une fleche de
 * winner vers loser creerait un cycle dans le graphe verrouille.
 *
 * Principe : on part du perdant et on suit toutes les fleches existantes.
 * Si on arrive a atteindre le gagnant en suivant ces fleches, c'est qu'un
 * cycle serait forme.
 *
 * Cas de base : si loser == winner, on a boucle => cycle detecte.
 * Cas recursif : pour chaque candidat i tel que locked[loser][i] est true,
 *                on verifie si creates_cycle(winner, i).
 */
bool creates_cycle(int winner, int loser)
{
    /* Cas de base : on est revenu au point de depart => cycle */
    if (loser == winner)
    {
        return true;
    }

    /* Explorer toutes les fleches sortant du perdant */
    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[loser][i])
        {
            /* Suivre la fleche et verifier recursivement */
            if (creates_cycle(winner, i))
            {
                return true;
            }
        }
    }
    return false;
}

/**
 * lock_pairs - Verrouille les paires dans le graphe dans l'ordre
 * de force decroissante, en sautant celles qui creeraient un cycle.
 * C'est l'etape cle de l'algorithme Tideman : on construit un
 * graphe oriente acyclique (DAG) en ajoutant les victoires les
 * plus fortes en premier.
 */
void lock_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        /* Verrouiller seulement si cela ne cree pas de cycle */
        if (!creates_cycle(pairs[i].winner, pairs[i].loser))
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
        }
    }
}

/**
 * print_winner - Trouve et affiche le gagnant de l'election Tideman.
 * Le gagnant est la "source" du graphe : le candidat qui n'a aucune
 * fleche pointant vers lui (personne ne le bat dans le graphe final).
 * On cherche le candidat i tel qu'aucun locked[j][i] n'est true.
 */
void print_winner(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        bool is_source = true;

        /* Verifier si un candidat j bat le candidat i dans le graphe */
        for (int j = 0; j < candidate_count; j++)
        {
            if (locked[j][i])
            {
                is_source = false;
                break;
            }
        }

        /* Si aucune fleche ne pointe vers i, c'est la source (le gagnant) */
        if (is_source)
        {
            printf("%s\n", candidates[i]);
            return;
        }
    }
}
