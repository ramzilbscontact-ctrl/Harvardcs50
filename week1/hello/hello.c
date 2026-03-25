/**
 * CS50 - Semaine 1 : Hello
 * Programme qui demande le nom de l'utilisateur et affiche un message de bienvenue.
 * Concepts : entree/sortie standard, chaines de caracteres.
 */

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Demande le nom a l'utilisateur
    string name = get_string("What is your name? ");

    // Affiche le message de bienvenue
    printf("hello, %s\n", name);
}
