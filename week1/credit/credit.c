/**
 * CS50 - Semaine 1 : Credit
 * Programme qui verifie la validite d'un numero de carte bancaire
 * en utilisant l'algorithme de Luhn, puis identifie le type de carte
 * (AMEX, MASTERCARD, VISA ou INVALID).
 * Concepts : boucles, modulo, algorithme de Luhn.
 */

#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Demande le numero de carte
    long number = get_long("Number: ");

    int sum = 0;
    int nDigits = 0;
    long temp = number;

    // Applique l'algorithme de Luhn : parcourt chaque chiffre
    while (temp > 0)
    {
        int digit = temp % 10;

        // Multiplie par 2 les chiffres en position impaire (depuis la fin)
        if (nDigits % 2 == 1)
        {
            digit *= 2;
            // Si le resultat depasse 9, on soustrait 9 (equivalent a additionner les chiffres)
            if (digit > 9)
            {
                digit -= 9;
            }
        }
        sum += digit;
        nDigits++;
        temp /= 10;
    }

    // Si la somme n'est pas divisible par 10, le numero est invalide
    if (sum % 10 != 0)
    {
        printf("INVALID\n");
        return 0;
    }

    // Recupere les deux premiers chiffres pour identifier le type de carte
    long first_two = number;
    while (first_two >= 100)
    {
        first_two /= 10;
    }

    // AMEX : commence par 34 ou 37, 15 chiffres
    if ((first_two == 34 || first_two == 37) && nDigits == 15)
    {
        printf("AMEX\n");
    }
    // MASTERCARD : commence par 51-55, 16 chiffres
    else if (first_two >= 51 && first_two <= 55 && nDigits == 16)
    {
        printf("MASTERCARD\n");
    }
    // VISA : commence par 4, 13 ou 16 chiffres
    else if (first_two / 10 == 4 && (nDigits == 13 || nDigits == 16))
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
    }
}
