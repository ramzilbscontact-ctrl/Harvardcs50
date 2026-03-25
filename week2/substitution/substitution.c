/**
 * CS50 - Semaine 2 : Substitution
 * Programme qui chiffre un message par substitution :
 * chaque lettre est remplacee par la lettre correspondante dans la cle.
 * Concepts : tableaux, validation d'entree, manipulation de caracteres.
 */

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(int argc, string argv[])
{
    // Verifie qu'il y a exactement un argument (la cle de substitution)
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    string key = argv[1];

    // La cle doit contenir exactement 26 caracteres
    if (strlen(key) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    // Verifie que la cle ne contient que des lettres sans doublons
    for (int i = 0; i < 26; i++)
    {
        if (!isalpha(key[i]))
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        // Verifie les doublons
        for (int j = i + 1; j < 26; j++)
        {
            if (toupper(key[i]) == toupper(key[j]))
            {
                printf("Key must not contain repeated characters.\n");
                return 1;
            }
        }
    }

    // Demande le texte en clair
    string plaintext = get_string("plaintext:  ");

    // Chiffre par substitution et affiche le resultat
    printf("ciphertext: ");
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        if (isupper(plaintext[i]))
        {
            // Remplace la majuscule par la lettre correspondante dans la cle
            printf("%c", toupper(key[plaintext[i] - 'A']));
        }
        else if (islower(plaintext[i]))
        {
            // Remplace la minuscule par la lettre correspondante dans la cle
            printf("%c", tolower(key[plaintext[i] - 'a']));
        }
        else
        {
            // Les caracteres non-alphabetiques restent inchanges
            printf("%c", plaintext[i]);
        }
    }
    printf("\n");
}
