/*
 * matrice.c
 *
 *  Created on: 8 déc. 2026
 *      Author: Syméon Soullard
 */


#include "matrice.h"
#include "WS2812/stm32g4_ws2812.h"
#include <string.h>
#include <stdbool.h>


// couleur des chiffres
#define COLOR_POS_0   0x100000   // cyan
#define COLOR_POS_1   0x081000   // ambre
#define COLOR_POS_2   0x100800   // vert clair
#define COLOR_POS_3   0x000A08   // rose

// hexa en GRB
#define _  0   /* pixel éteint */
#define B  0x00000F   /* pixel bleu */
#define R  0x000F00	  /* pixel rouge */
#define J  0x080F00	  /* pixel doré */

// cette variable va servir de passerelle entre le remplissage et la conversion.
static uint32_t matrice_full[8][8];



// Fonctions privées

/*
 * fait la conversion du tableau 2D à un tableau à envoyer à la matrice led selon l'algo suivant
 * ajoute la ligne si elle est paire, sinon l'ajoute mais en inversée, et ce pour chaque ligne, et chaque matrice
 *
 * pixels : un pointeur vers le tableau à remplir
 */

static void conversion(uint32_t *pixels)
{
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
        	pixels[i * 8 + j] = matrice_full[i][j];
        }
    }
}

// Fonctions publiques
void placer_bateau(Boat_t boat) {
	for (int i = 0; i<boat.height; i++) {
		for (int j=0; j<boat.length; j++) {
			if (boat.rotation) {
				if (matrice_full[boat.posy+i][boat.posx+j] == B) {
					matrice_full[boat.posy+i][boat.posx+j] = R;
				} else {
					matrice_full[boat.posy+i][boat.posx+j] = B;
				}
			} else {
				if (matrice_full[boat.posy+j][boat.posx+i] == B) {
					matrice_full[boat.posy+j][boat.posx+i] = R;
				} else {
					matrice_full[boat.posy+j][boat.posx+i] = B;
				}
			}
		}
	}
}

/*
 * affiche une matrice vide
 */
void matrice_init(void)
{
	BSP_WS2812_init();
    memset(matrice_full, 0, sizeof(matrice_full));
    uint32_t pixels[64];
    conversion(pixels);
    BSP_WS2812_display(pixels, 64);
}

/*
 * affiche une matrice pour un code donné
 *
 * code[] : le code à afficher
 * size : jusqu'à où afficher le code
 */
void matrice_display()
{
    uint32_t pixels[64];
    conversion(pixels);
    BSP_WS2812_display(pixels, 64);
}

/*
 * affiche une matrice remplie d'une couleur
 *
 * color : la couleur à afficher
 */
void matrice_color(uint32_t color)
{
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                matrice_full[i][j] = color;
            }
        }
    uint32_t pixels[128];
    conversion(pixels);
    BSP_WS2812_display(pixels, 128);
}
