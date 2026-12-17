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

typedef enum {
	MATRICE_BATEAUX = 0,
	MATRICE_ATTAQUE
} matrice_type_t;

/*
 * affiche une matrice vide
 */
bool placer_bateau_dans_matrice(Boat_t boat, uint32_t color);
void matrice_init(void);

/* Display either the boat-placement grid or the attack-history grid. */
void matrice_display(matrice_type_t matrice);
void matrice_display_selection(uint8_t posx, uint8_t posy);

bool matrice_case_occupee(uint8_t posx, uint8_t posy);
bool matrice_case_attaquee(uint8_t posx, uint8_t posy);
bool matrice_enregistrer_attaque(uint8_t posx, uint8_t posy, bool touche);
uint8_t matrice_compter_touches(void);

/*
 * affiche une matrice remplie d'une couleur
 *
 * color : la couleur à afficher
 */
void matrice_color(uint32_t color);

#endif /* MATRICE_H_ */
