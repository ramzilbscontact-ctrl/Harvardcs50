/**
 * CS50 - Semaine 1 : Mario (version simple)
 * Programme qui affiche une demi-pyramide de blocs '#' alignee a droite,
 * comme dans Super Mario Bros.
 * Concepts : boucles imbriquees, validation d'entree.
 */

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Demande une hauteur entre 1 et 8
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1 || height > 8);

    // Construit la pyramide ligne par ligne
    for (int i = 0; i < height; i++)
    {
        // Affiche les espaces pour l'alignement a droite
        for (int j = 0; j < height - i - 1; j++)
        {
            printf(" ");
        }
        // Affiche les blocs '#'
        for (int j = 0; j <= i; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
