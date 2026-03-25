/**
 * CS50 - Semaine 2 : Caesar
 * Programme qui chiffre un message en utilisant le chiffrement de Cesar.
 * Chaque lettre est decalee de 'key' positions dans l'alphabet.
 * Concepts : arguments en ligne de commande, manipulation de caracteres, modulo.
 */

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{
    // Verifie qu'il y a exactement un argument (la cle)
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    // Verifie que la cle ne contient que des chiffres
    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    {
        if (!isdigit(argv[1][i]))
        {
            printf("Usage: ./caesar key\n");
            return 1;
        }
    }

    // Convertit la cle en entier
    int key = atoi(argv[1]);

    // Demande le texte en clair
    string plaintext = get_string("plaintext:  ");

    // Chiffre et affiche chaque caractere
    printf("ciphertext: ");
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        if (isupper(plaintext[i]))
        {
            // Decale les majuscules en preservant la casse
            printf("%c", (plaintext[i] - 'A' + key) % 26 + 'A');
        }
        else if (islower(plaintext[i]))
        {
            // Decale les minuscules en preservant la casse
            printf("%c", (plaintext[i] - 'a' + key) % 26 + 'a');
        }
        else
        {
            // Les caracteres non-alphabetiques restent inchanges
            printf("%c", plaintext[i]);
        }
    }
    printf("\n");
}
