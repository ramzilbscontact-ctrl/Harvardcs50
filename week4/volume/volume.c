/**
 * CS50 - Semaine 4 : Volume
 *
 * Programme qui modifie le volume d'un fichier audio au format WAV.
 * Un fichier WAV commence par un en-tete de 44 octets, suivi de donnees
 * audio sous forme d'echantillons 16 bits (int16_t). Pour modifier le
 * volume, on multiplie chaque echantillon par un facteur donne.
 *
 * Utilisation : ./volume input.wav output.wav facteur
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Taille de l'en-tete WAV en octets (standard : 44 octets) */
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    /* Verification du nombre d'arguments : fichier source, fichier cible, facteur */
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    /* Ouverture du fichier WAV d'entree en lecture */
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    /* Ouverture du fichier WAV de sortie en ecriture */
    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    /* Conversion de l'argument facteur de chaine en nombre flottant */
    float factor = atof(argv[3]);

    /* Lecture de l'en-tete WAV (44 octets) et copie directe dans le fichier de sortie */
    /* L'en-tete contient les metadonnees (frequence, nombre de canaux, etc.) */
    uint8_t header[HEADER_SIZE];
    fread(header, HEADER_SIZE, 1, input);
    fwrite(header, HEADER_SIZE, 1, output);

    /* Lecture de chaque echantillon audio (16 bits = 2 octets) un par un */
    int16_t buffer;
    while (fread(&buffer, sizeof(int16_t), 1, input))
    {
        /* Multiplication de l'echantillon par le facteur pour ajuster le volume */
        /* facteur > 1 = augmenter le volume, facteur < 1 = diminuer le volume */
        buffer *= factor;

        /* Ecriture de l'echantillon modifie dans le fichier de sortie */
        fwrite(&buffer, sizeof(int16_t), 1, output);
    }

    /* Fermeture des deux fichiers pour liberer les ressources */
    fclose(input);
    fclose(output);
}
