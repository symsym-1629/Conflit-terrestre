/*
 * matrice.h
 *
 *  Created on: 8 déc. 2026
 *      Author: Syméon Soullard
 */

#ifndef MATRICE_H_
#define MATRICE_H_

// hexa en GRB
#define _  0   /* pixel éteint */
#define B  0x00000F   /* pixel bleu */
#define R  0x000F00	  /* pixel rouge */
#define VE  0x0F0000	  /* pixel vert */
#define J  0x080F00	  /* pixel doré */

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
bool placer_bateau_dans_matrice(Boat_t boat, uint32_t color);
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
