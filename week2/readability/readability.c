/**
 * CS50 - Semaine 2 : Readability
 * Programme qui calcule le niveau de lecture d'un texte
 * en utilisant l'indice Coleman-Liau.
 * Concepts : chaines de caracteres, formules mathematiques.
 */

#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    // Demande un texte a l'utilisateur
    string text = get_string("Text: ");

    // Compteurs de lettres, mots et phrases
    int letters = 0, words = 1, sentences = 0;

    // Parcourt chaque caractere du texte
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isalpha(text[i]))
        {
            letters++;  // Compte les lettres
        }
        else if (text[i] == ' ')
        {
            words++;  // Chaque espace separe un mot
        }
        else if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentences++;  // Fin de phrase
        }
    }

    // Calcul de l'indice Coleman-Liau
    float L = (float) letters / words * 100;  // Nombre moyen de lettres pour 100 mots
    float S = (float) sentences / words * 100; // Nombre moyen de phrases pour 100 mots

    int index = round(0.0588 * L - 0.296 * S - 15.8);

    // Affiche le niveau de lecture
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}
