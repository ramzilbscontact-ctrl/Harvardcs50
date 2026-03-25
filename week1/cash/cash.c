/**
 * CS50 - Semaine 1 : Cash
 * Programme glouton qui calcule le nombre minimum de pieces
 * pour rendre la monnaie (quarters 25c, dimes 10c, nickels 5c, pennies 1c).
 * Concepts : boucles, conditions, algorithme glouton.
 */

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Demande un montant positif en centimes
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    int coins = 0;

    // Utilise d'abord les pieces de 25 centimes (quarters)
    coins += cents / 25;
    cents %= 25;

    // Puis les pieces de 10 centimes (dimes)
    coins += cents / 10;
    cents %= 10;

    // Puis les pieces de 5 centimes (nickels)
    coins += cents / 5;
    cents %= 5;

    // Le reste en pieces de 1 centime (pennies)
    coins += cents;

    // Affiche le nombre total de pieces
    printf("%i\n", coins);
}
