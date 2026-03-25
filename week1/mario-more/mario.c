/**
 * CS50 - Semaine 1 : Mario (version avancee)
 * Programme qui affiche une double pyramide de blocs '#' separee par un espace,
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

    // Construit la double pyramide ligne par ligne
    for (int i = 0; i < height; i++)
    {
        // Espaces pour l'alignement a droite de la pyramide gauche
        for (int j = 0; j < height - i - 1; j++)
        {
            printf(" ");
        }
        // Pyramide gauche
        for (int j = 0; j <= i; j++)
        {
            printf("#");
        }
        // Espace central entre les deux pyramides
        printf("  ");
        // Pyramide droite (miroir)
        for (int j = 0; j <= i; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
