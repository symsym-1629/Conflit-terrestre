#ifndef MATRICE_H_
#define MATRICE_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint8_t height;
	uint8_t length;
} Boat_t;

Boat_t soldat = {2,1};
Boat_t tank = {2,2};
Boat_t tranchee = {5,1};

/*
 * affiche une matrice vide
 */
void placer_bateau(Boat_t boat, uint8_t posx, uint8_t posy, bool rotation);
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
