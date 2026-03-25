/**
 * CS50 - Semaine 4 : Recover
 *
 * Programme qui recupere des fichiers JPEG supprimes d'une carte memoire.
 * Les fichiers JPEG commencent toujours par les octets : 0xff 0xd8 0xff 0xe0-0xef.
 * Le programme lit une image brute de la carte memoire par blocs de 512 octets
 * (taille standard d'un bloc FAT) et detecte les en-tetes JPEG pour extraire
 * chaque image dans un fichier separe (000.jpg, 001.jpg, 002.jpg, etc.).
 *
 * Utilisation : ./recover IMAGE
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Definition d'un type BYTE pour representer un octet (8 bits) */
typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    /* Verification : exactement un argument (le fichier image de la carte) */
    if (argc != 2)
    {
        printf("Usage: ./recover IMAGE\n");
        return 1;
    }

    /* Ouverture du fichier image de la carte memoire en lecture */
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 1;
    }

    /* Tampon de lecture : un bloc de 512 octets (taille d'un secteur) */
    BYTE buffer[512];

    /* Compteur de fichiers JPEG trouves */
    int count = 0;

    /* Pointeur vers le fichier JPEG en cours d'ecriture (NULL = aucun en cours) */
    FILE *output = NULL;

    /* Nom du fichier de sortie (format : "000.jpg", "001.jpg", etc.) */
    char filename[8];

    /* Lecture de la carte memoire bloc par bloc (512 octets a la fois) */
    while (fread(buffer, 1, 512, input) == 512)
    {
        /* Detection d'un en-tete JPEG :
         * - Octets 0-2 : 0xff 0xd8 0xff (signature JPEG/JFIF)
         * - Octet 3 : les 4 bits de poids fort valent 0xe (soit 0xe0 a 0xef) */
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            /* Si un fichier JPEG etait deja en cours, on le ferme avant d'en ouvrir un nouveau */
            if (output != NULL)
            {
                fclose(output);
            }

            /* Creation du nom de fichier avec un numero a 3 chiffres (000, 001, 002...) */
            sprintf(filename, "%03i.jpg", count);

            /* Ouverture du nouveau fichier JPEG en ecriture */
            output = fopen(filename, "w");
            count++;
        }

        /* Si un fichier JPEG est ouvert, on ecrit le bloc courant dedans */
        /* Les blocs avant le premier JPEG sont ignores (output == NULL) */
        if (output != NULL)
        {
            fwrite(buffer, 1, 512, output);
        }
    }

    /* Fermeture du dernier fichier JPEG s'il existe */
    if (output != NULL)
    {
        fclose(output);
    }

    /* Fermeture du fichier image de la carte memoire */
    fclose(input);
}
