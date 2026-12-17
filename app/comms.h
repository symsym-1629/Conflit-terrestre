#ifndef COMMS_H_
#define COMMS_H_

#include <stdbool.h>
#include <stdint.h>

typedef enum {
	COMMS_AVANCE_PLACEMENT_TERMINE = 1,
	COMMS_AVANCE_PARTIE_TERMINEE = 2
} comms_avance_t;

void comms_init(void);
bool verif_touche(uint8_t posx, uint8_t posy, bool *touche);
bool ecoute_touche(void);
void broadcast_avance(comms_avance_t avance);
bool ecoute_avance(comms_avance_t *avance);

#endif /* COMMS_H_ */
