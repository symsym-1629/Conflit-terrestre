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


static uint32_t matrice_bateaux[8][8];
static uint32_t matrice_attaque[8][8];



// Fonctions privées

/*
 * fait la conversion du tableau 2D à un tableau à envoyer à la matrice led selon l'algo suivant
 * ajoute la ligne si elle est paire, sinon l'ajoute mais en inversée, et ce pour chaque ligne, et chaque matrice
 *
 * pixels : un pointeur vers le tableau à remplir
 */

static void conversion(uint32_t matrice[8][8], uint32_t *pixels)
{
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
        	pixels[i * 8 + j] = matrice[i][j];
        }
    }
}

// Fonctions publiques
bool placer_bateau_dans_matrice(Boat_t boat, uint32_t color) {
    bool collision = false;
	for (int i = 0; i<boat.height; i++) {
		for (int j=0; j<boat.length; j++) {
			uint8_t x = boat.rotation ? boat.posx + j : boat.posx + i;
			uint8_t y = boat.rotation ? boat.posy + i : boat.posy + j;
			if (x >= 8 || y >= 8) {
				collision = true;
				continue;
			}
			if (boat.rotation) {
				if (matrice_bateaux[y][x] != 0) {
					matrice_bateaux[y][x] = R;
                    collision = true;
				} else {
					matrice_bateaux[y][x] = color;
				}
			} else {
				if (matrice_bateaux[y][x] != 0) {
					matrice_bateaux[y][x] = R;
                    collision = true;
				} else {
					matrice_bateaux[y][x] = color;
				}
			}
		}
	}
    return collision;
}

/*
 * affiche une matrice vide
 */
void matrice_init(void)
{
	BSP_WS2812_init();
    memset(matrice_bateaux, 0, sizeof(matrice_bateaux));
    memset(matrice_attaque, 0, sizeof(matrice_attaque));
    uint32_t pixels[64];
    conversion(matrice_bateaux, pixels);
    BSP_WS2812_display(pixels, 64);
}

/*
 * affiche une matrice pour un code donné
 *
 * code[] : le code à afficher
 * size : jusqu'à où afficher le code
 */
void matrice_display(matrice_type_t matrice)
{
    uint32_t pixels[64];
    conversion(matrice == MATRICE_ATTAQUE ? matrice_attaque : matrice_bateaux, pixels);
    BSP_WS2812_display(pixels, 64);
}

void matrice_display_selection(uint8_t posx, uint8_t posy)
{
	if (posx >= 8 || posy >= 8) {
		return;
	}

	uint32_t pixels[64];
	conversion(matrice_attaque, pixels);
	pixels[posy * 8 + posx] = J;
	BSP_WS2812_display(pixels, 64);
}

bool matrice_case_occupee(uint8_t posx, uint8_t posy)
{
	return posx < 8 && posy < 8 && matrice_bateaux[posy][posx] != 0;
}

bool matrice_case_attaquee(uint8_t posx, uint8_t posy)
{
	return posx >= 8 || posy >= 8 || matrice_attaque[posy][posx] != 0;
}

bool matrice_enregistrer_attaque(uint8_t posx, uint8_t posy, bool touche)
{
	if (posx >= 8 || posy >= 8 || matrice_attaque[posy][posx] != 0) {
		return false;
	}

	matrice_attaque[posy][posx] = touche ? R : B;
	return true;
}

uint8_t matrice_compter_touches(void)
{
	uint8_t touches = 0;
	for (uint8_t y = 0; y < 8; y++) {
		for (uint8_t x = 0; x < 8; x++) {
			if (matrice_attaque[y][x] == R) {
				touches++;
			}
		}
	}
	return touches;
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
                matrice_bateaux[i][j] = color;
            }
        }
    uint32_t pixels[64];
    conversion(matrice_bateaux, pixels);
    BSP_WS2812_display(pixels, 64);
}
