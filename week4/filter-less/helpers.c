/**
 * CS50 - Semaine 4 : Filter (version Less)
 *
 * Implementation des filtres d'image pour le format BMP :
 * - Niveaux de gris (grayscale) : convertit l'image en noir et blanc
 * - Sepia : applique un ton sepia vintage a l'image
 * - Reflet (reflect) : retourne l'image horizontalement (effet miroir)
 * - Flou (blur) : applique un flou de type "box blur" (moyenne 3x3)
 *
 * Chaque pixel est represente par une structure RGBTRIPLE contenant
 * les composantes Rouge, Vert et Bleu (valeurs de 0 a 255).
 */

#include "helpers.h"
#include <math.h>

/**
 * Filtre Niveaux de gris
 * Pour chaque pixel, calcule la moyenne des trois canaux RGB
 * et assigne cette valeur aux trois canaux, donnant une teinte grise.
 */
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    /* Parcours de chaque pixel de l'image (ligne par ligne, colonne par colonne) */
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            /* Calcul de la moyenne des 3 composantes RGB, arrondie au plus proche */
            /* Division par 3.0 (flottant) pour eviter la troncature entiere */
            int avg = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);

            /* Assignation de la meme valeur moyenne aux 3 canaux = gris uniforme */
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
        }
    }
}

/**
 * Filtre Sepia
 * Applique la formule de conversion sepia a chaque pixel.
 * Les coefficients proviennent d'une formule standard qui donne
 * un effet "photo ancienne" aux couleurs chaudes.
 */
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            /* Sauvegarde des valeurs originales avant transformation */
            int originalRed = image[i][j].rgbtRed;
            int originalGreen = image[i][j].rgbtGreen;
            int originalBlue = image[i][j].rgbtBlue;

            /* Application de la formule sepia : combinaison ponderee des canaux */
            int sepiaRed = round(.393 * originalRed + .769 * originalGreen + .189 * originalBlue);
            int sepiaGreen = round(.349 * originalRed + .686 * originalGreen + .168 * originalBlue);
            int sepiaBlue = round(.272 * originalRed + .534 * originalGreen + .131 * originalBlue);

            /* Plafonnement a 255 : une valeur RGB ne peut pas depasser 255 */
            image[i][j].rgbtRed = sepiaRed > 255 ? 255 : sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen > 255 ? 255 : sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue > 255 ? 255 : sepiaBlue;
        }
    }
}

/**
 * Filtre Reflet horizontal
 * Retourne l'image comme un miroir en echangeant les pixels
 * de gauche avec ceux de droite, ligne par ligne.
 */
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        /* On parcourt seulement la moitie gauche de l'image */
        for (int j = 0; j < width / 2; j++)
        {
            /* Echange du pixel a la position j avec son symetrique (width - 1 - j) */
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp;
        }
    }
}

/**
 * Filtre Flou (Box Blur)
 * Pour chaque pixel, calcule la moyenne des couleurs de ses voisins
 * dans une fenetre 3x3 (le pixel lui-meme + les 8 pixels adjacents).
 * Les pixels en bordure ont moins de voisins, la moyenne s'adapte.
 */
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    /* Creation d'une copie de l'image originale pour lire les valeurs non modifiees */
    /* Sans cette copie, les pixels deja floutes fausseraient le calcul des suivants */
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    /* Parcours de chaque pixel de l'image */
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            /* Accumulateurs pour la somme des couleurs des voisins */
            int totalRed = 0, totalGreen = 0, totalBlue = 0;
            float count = 0;

            /* Parcours de la fenetre 3x3 centree sur le pixel (i, j) */
            /* di et dj vont de -1 a +1, couvrant les 9 positions possibles */
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di; /* Coordonnee ligne du voisin */
                    int nj = j + dj; /* Coordonnee colonne du voisin */

                    /* Verification que le voisin est dans les limites de l'image */
                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        totalRed += copy[ni][nj].rgbtRed;
                        totalGreen += copy[ni][nj].rgbtGreen;
                        totalBlue += copy[ni][nj].rgbtBlue;
                        count++; /* Compteur de voisins valides */
                    }
                }
            }

            /* Calcul de la moyenne pour chaque canal et assignation au pixel */
            image[i][j].rgbtRed = round(totalRed / count);
            image[i][j].rgbtGreen = round(totalGreen / count);
            image[i][j].rgbtBlue = round(totalBlue / count);
        }
    }
}
