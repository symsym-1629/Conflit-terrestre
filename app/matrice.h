/*
 * matrice.h
 *
 *  Created on: 8 déc. 2026
 *      Author: Syméon Soullard
 */

#ifndef MATRICE_H_
#define MATRICE_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint8_t height;
	uint8_t length;
	uint8_t posx;
	uint8_t posy;
	bool rotation;
} Boat_t;

/*
 * affiche une matrice vide
 */
void placer_bateau(Boat_t boat);
void matrice_init(void);

/*
 * affiche une matrice pour un code donné
 *
 * code[] : le code à afficher
 * size : jusqu'à où afficher le code
 */
void matrice_display();

/*
 * affiche une matrice remplie d'une couleur
 *
 * color : la couleur à afficher
 */
void matrice_color(uint32_t color);

#endif /* MATRICE_H_ */
