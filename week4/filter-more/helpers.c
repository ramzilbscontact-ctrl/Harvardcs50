/**
 * CS50 - Semaine 4 : Filter (version More)
 *
 * Implementation des filtres d'image avances pour le format BMP :
 * - Niveaux de gris (grayscale) : convertit l'image en noir et blanc
 * - Reflet (reflect) : retourne l'image horizontalement
 * - Flou (blur) : applique un flou de type "box blur" (moyenne 3x3)
 * - Detection de contours (edges) : applique l'operateur de Sobel
 *
 * L'operateur de Sobel detecte les contours en calculant les gradients
 * horizontaux (Gx) et verticaux (Gy) de l'intensite de chaque pixel
 * a l'aide de deux noyaux de convolution 3x3.
 */

#include "helpers.h"
#include <math.h>

/**
 * Filtre Niveaux de gris
 * Moyenne des canaux RGB pour obtenir une image en noir et blanc.
 */
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            /* Moyenne arrondie des 3 composantes RGB */
            int avg = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
        }
    }
}

/**
 * Filtre Reflet horizontal
 * Echange les pixels symetriques pour creer un effet miroir.
 */
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        /* On parcourt seulement la moitie gauche pour echanger avec la droite */
        for (int j = 0; j < width / 2; j++)
        {
            /* Echange du pixel j avec son symetrique par rapport au centre */
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp;
        }
    }
}

/**
 * Filtre Flou (Box Blur)
 * Moyenne des couleurs dans une fenetre 3x3 autour de chaque pixel.
 */
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    /* Copie de l'image pour lire les valeurs originales pendant le traitement */
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int totalRed = 0, totalGreen = 0, totalBlue = 0;
            float count = 0;

            /* Parcours des 9 pixels de la fenetre 3x3 (voisinage direct) */
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di;
                    int nj = j + dj;

                    /* On ignore les voisins qui sortent des limites de l'image */
                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        totalRed += copy[ni][nj].rgbtRed;
                        totalGreen += copy[ni][nj].rgbtGreen;
                        totalBlue += copy[ni][nj].rgbtBlue;
                        count++;
                    }
                }
            }

            /* Moyenne arrondie pour chaque canal */
            image[i][j].rgbtRed = round(totalRed / count);
            image[i][j].rgbtGreen = round(totalGreen / count);
            image[i][j].rgbtBlue = round(totalBlue / count);
        }
    }
}

/**
 * Fonction utilitaire : plafonne une valeur a 255 maximum.
 * Les valeurs RGB doivent rester dans l'intervalle [0, 255].
 */
int cap(int value)
{
    return value > 255 ? 255 : value;
}

/**
 * Filtre Detection de contours (operateur de Sobel)
 *
 * Utilise deux noyaux de convolution 3x3 :
 * - Gx detecte les variations horizontales (contours verticaux)
 * - Gy detecte les variations verticales (contours horizontaux)
 *
 * Pour chaque pixel, on calcule : sqrt(Gx^2 + Gy^2) par canal.
 * Les pixels hors limites sont traites comme noirs (valeur 0).
 */
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    /* Copie de l'image pour travailler sur les valeurs originales */
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    /* Noyau de Sobel pour le gradient horizontal (detecte les contours verticaux) */
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};

    /* Noyau de Sobel pour le gradient vertical (detecte les contours horizontaux) */
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            /* Accumulateurs pour les gradients Gx et Gy, par canal de couleur */
            int gxRed = 0, gxGreen = 0, gxBlue = 0;
            int gyRed = 0, gyGreen = 0, gyBlue = 0;

            /* Convolution : parcours de la fenetre 3x3 autour du pixel */
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di;
                    int nj = j + dj;

                    /* Les pixels hors limites contribuent 0 (noir) par defaut */
                    if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                    {
                        /* Multiplication du pixel voisin par le coefficient du noyau Gx */
                        gxRed += copy[ni][nj].rgbtRed * Gx[di + 1][dj + 1];
                        gxGreen += copy[ni][nj].rgbtGreen * Gx[di + 1][dj + 1];
                        gxBlue += copy[ni][nj].rgbtBlue * Gx[di + 1][dj + 1];

                        /* Multiplication du pixel voisin par le coefficient du noyau Gy */
                        gyRed += copy[ni][nj].rgbtRed * Gy[di + 1][dj + 1];
                        gyGreen += copy[ni][nj].rgbtGreen * Gy[di + 1][dj + 1];
                        gyBlue += copy[ni][nj].rgbtBlue * Gy[di + 1][dj + 1];
                    }
                }
            }

            /* Calcul de la magnitude du gradient : sqrt(Gx^2 + Gy^2) par canal */
            /* Le resultat est plafonne a 255 avec la fonction cap() */
            image[i][j].rgbtRed = cap(round(sqrt(gxRed * gxRed + gyRed * gyRed)));
            image[i][j].rgbtGreen = cap(round(sqrt(gxGreen * gxGreen + gyGreen * gyGreen)));
            image[i][j].rgbtBlue = cap(round(sqrt(gxBlue * gxBlue + gyBlue * gyBlue)));
        }
    }
}
