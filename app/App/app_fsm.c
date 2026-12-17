//-- Include -------------------------------------------------
#include "app_fsm.h"
#include "config.h"
#include "matrice.h"
#include "comms.h"
#include "button.h"
#include "stm32g4_sys.h"
#include "WS2812/stm32g4_ws2812.h"
#include "stm32g4_systick.h"
#include "stm32g4_gpio.h"
#include "stm32g4_uart.h"
#include "stm32g4_utils.h"

#include <stdio.h>

//-- Define --------------------------------------------------
#define BLINK_DELAY_MS 100u
#define NB_BATEAUX 5u
#define NB_CASES_BATEAUX 17u

static const uint8_t player = PLAYER_ID;
static bool collision = false;
static Boat_t elements[NB_BATEAUX] = {
	{5, 1, 0, 0, false},
	{2, 2, 0, 0, false},
	{2, 2, 0, 0, false},
	{2, 1, 0, 0, false},
	{2, 1, 0, 0, false}
};

typedef enum
{
	ST_INIT = 0,
	ST_POSER,
	ST_ATTENTE_PLACEMENT,
	ST_ATTAQUE,
	ST_ATTENTE_ATTAQUE,
	ST_VICTOIRE
} e_State;

static bool verif_victoire(void)
{
	return matrice_compter_touches() == NB_CASES_BATEAUX;
}

void App_FSM(void)
{
	static e_State current_state = ST_INIT;
	static uint8_t attack_x = 0;
	static uint8_t attack_y = 0;
	static bool cursor_initialized = false;
	static bool previous_left = false;
	static bool previous_right = false;
	static bool previous_up = false;
	static bool previous_down = false;
	static bool previous_center = false;
	static bool is_winner = false;
	static bool victory_message_printed = false;
	uint8_t selected_element;

	switch (current_state)
	{
		case ST_INIT:
			printf("Initialization\r\n");
			HAL_Init();
			BSP_GPIO_enable();
			BSP_UART_init(UART2_ID, 115200);
			BSP_SYS_set_std_usart(UART2_ID, UART2_ID, UART2_ID);
			BSP_GPIO_pin_config(LED_GREEN_GPIO, LED_GREEN_PIN, GPIO_MODE_OUTPUT_PP,
					GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH, GPIO_NO_AF);
			comms_init();
			BUTTONS_init();
			matrice_init();
			matrice_display(MATRICE_BATEAUX);
			HAL_Delay(BLINK_DELAY_MS);
			current_state = ST_POSER;
			break;

		case ST_POSER:
			for (selected_element = 0; selected_element < NB_BATEAUX; selected_element++) {
				collision = true;
				bool next = false;
				while (!next || collision) {
					next = false;
					if (BUTTON_left_read() && elements[selected_element].posx > 0) {
						elements[selected_element].posx--;
					}
					if (BUTTON_right_read() && elements[selected_element].posx < 7) {
						elements[selected_element].posx++;
					}
					if (BUTTON_up_read() && elements[selected_element].posy > 0) {
						elements[selected_element].posy--;
					}
					if (BUTTON_down_read() && elements[selected_element].posy < 7) {
						elements[selected_element].posy++;
					}
					if (BUTTON_center_read()) {
						next = true;
						for (int i = 0; i < 100; i++) {
							if (!BUTTON_center_read()) {
								next = false;
								break;
							}
							HAL_Delay(10);
						}
						if (!next) {
							elements[selected_element].rotation =
									!elements[selected_element].rotation;
						}
					}

					matrice_init();
					for (uint8_t i = 0; i <= selected_element; i++) {
						if (i != selected_element) {
							placer_bateau_dans_matrice(elements[i], VE);
						} else {
							collision = placer_bateau_dans_matrice(elements[i], B);
						}
					}
					matrice_display(MATRICE_BATEAUX);
					HAL_Delay(200);
				}

				matrice_init();
				placer_bateau_dans_matrice(elements[selected_element], VE);
				matrice_display(MATRICE_BATEAUX);
				HAL_Delay(1000);
			}

			matrice_init();
			for (selected_element = 0; selected_element < NB_BATEAUX; selected_element++) {
				placer_bateau_dans_matrice(elements[selected_element], VE);
			}
			matrice_display(MATRICE_BATEAUX);
			broadcast_avance(COMMS_AVANCE_PLACEMENT_TERMINE);
			current_state = ST_ATTENTE_PLACEMENT;
			break;

		case ST_ATTENTE_PLACEMENT:
		{
			comms_avance_t avance;
			if (ecoute_avance(&avance) &&
					avance == COMMS_AVANCE_PLACEMENT_TERMINE) {
				cursor_initialized = false;
				current_state = (player == 0) ? ST_ATTAQUE : ST_ATTENTE_ATTAQUE;
			}
			HAL_Delay(10);
			break;
		}

		case ST_ATTAQUE:
		{
			comms_avance_t avance;
			if (ecoute_avance(&avance) &&
					avance == COMMS_AVANCE_PARTIE_TERMINEE) {
				is_winner = false;
				current_state = ST_VICTOIRE;
				break;
			}

			if (!cursor_initialized) {
				while (matrice_case_attaquee(attack_x, attack_y)) {
					attack_x++;
					if (attack_x >= 8) {
						attack_x = 0;
						attack_y = (attack_y + 1) % 8;
					}
				}
				cursor_initialized = true;
				matrice_display_selection(attack_x, attack_y);
			}

			bool left = BUTTON_left_read();
			bool right = BUTTON_right_read();
			bool up = BUTTON_up_read();
			bool down = BUTTON_down_read();
			bool center = BUTTON_center_read();
			if (left && !previous_left && attack_x > 0) {
				attack_x--;
			} else if (right && !previous_right && attack_x < 7) {
				attack_x++;
			} else if (up && !previous_up && attack_y > 0) {
				attack_y--;
			} else if (down && !previous_down && attack_y < 7) {
				attack_y++;
			}

			bool fire = center && !previous_center;
			previous_left = left;
			previous_right = right;
			previous_up = up;
			previous_down = down;
			previous_center = center;

			if (fire && !matrice_case_attaquee(attack_x, attack_y)) {
				bool touche;
				if (verif_touche(attack_x, attack_y, &touche)) {
					matrice_enregistrer_attaque(attack_x, attack_y, touche);
					matrice_display(MATRICE_ATTAQUE);
					if (verif_victoire()) {
						is_winner = true;
						broadcast_avance(COMMS_AVANCE_PARTIE_TERMINEE);
						current_state = ST_VICTOIRE;
						break;
					}
					cursor_initialized = false;
					current_state = ST_ATTENTE_ATTAQUE;
				} else {
					printf("UART1 attack request timed out; try again.\r\n");
				}
			} else if (left || right || up || down) {
				matrice_display_selection(attack_x, attack_y);
			}
			HAL_Delay(20);
			break;
		}

		case ST_ATTENTE_ATTAQUE:
		{
			comms_avance_t avance;
			if (ecoute_avance(&avance) &&
					avance == COMMS_AVANCE_PARTIE_TERMINEE) {
				is_winner = false;
				current_state = ST_VICTOIRE;
				break;
			}
			if (ecoute_touche()) {
				cursor_initialized = false;
				current_state = ST_ATTAQUE;
			}
			HAL_Delay(10);
			break;
		}

		case ST_VICTOIRE:
			HAL_GPIO_WritePin(LED_GREEN_GPIO, LED_GREEN_PIN, GPIO_PIN_SET);
			if (!victory_message_printed) {
				printf(is_winner ? "You win!\r\n" : "You lose.\r\n");
				victory_message_printed = true;
			}
			break;

		default:
			current_state = ST_INIT;
			break;
	}
}
