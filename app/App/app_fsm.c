//-- Include -------------------------------------------------
#include "app_fsm.h"
#include "config.h"
#include "matrice.h"
#include "button.h"
#include "stm32g4_sys.h"
#include "WS2812/stm32g4_ws2812.h"
#include "stm32g4_systick.h"
#include "stm32g4_gpio.h"
#include "stm32g4_uart.h"
#include "stm32g4_utils.h"

#include <stdio.h>
//-- Define --------------------------------------------------
#define BUFFER_RX_SIZE	10
#define TICK_PERIOD_MS	1
#define BLINK_DELAY		100	//ms

//static Boat_t soldat1 = {2,1,0,0,0};
//static Boat_t soldat2 = {2,1,0,0,0};
//static Boat_t tank1 = {2,2,0,0,0};
//static Boat_t tank2 = {2,2,0,0,0};
//static Boat_t tranchee = {5,1,0,0,0};
static bool collision = false;
Boat_t elements[5] 						= {
													{5,1,0,0,0},
													{2,2,0,0,0},
													{2,2,0,0,0},
													{2,1,0,0,0},
													{2,1,0,0,0}
												};
//-- Enum ----------------------------------------------------
typedef enum
{
	ST_INIT = 0	,
	ST_WAIT		,
	ST_RX		,
	ST_TX		,
	ST_POSER	,
	ST_ATK		,
	ST_VERIF	,
	ST_VICT		,
	ST_NB
}e_State;

//-- Prototypes ----------------------------------------------
void write_LED(bool b)
{
	HAL_GPIO_WritePin(LED_GREEN_GPIO, LED_GREEN_PIN, b);
}

//------------------------------------------------------------
//
// APP_FSM : Main Finite State Machine
//
//------------------------------------------------------------
void App_FSM(void)
{
	static e_State e_current_state 					=  ST_INIT;
	static uint32_t u32_timeout_ms 					= 0;
	static uint8_t au8_buffer_rx[BUFFER_RX_SIZE] 	= {0};
	static uint8_t u8_index_buffer					= 0;
	uint8_t u8_char_rx 								= 0;
	uint8_t selected_element     					= 0;
	switch(e_current_state)
	{
		//-- Init ----------------------------------
		case ST_INIT :
			printf("Initialization\r\n");
			HAL_Init();

				/* Initialisation des périphériques utilisés dans votre programme */
			BSP_GPIO_enable();
			BSP_UART_init(UART2_ID,115200);

				/* Indique que les printf sont dirigés vers l'UART2 */
			BSP_SYS_set_std_usart(UART2_ID, UART2_ID, UART2_ID);

				/* Initialisation du port de la led Verte (carte Nucleo) */
			BSP_GPIO_pin_config(LED_GREEN_GPIO, LED_GREEN_PIN, GPIO_MODE_OUTPUT_PP,GPIO_NOPULL,GPIO_SPEED_FREQ_HIGH,GPIO_NO_AF);

				/* Hello student */
			printf("Ca a démarré pour le moment\n");
			for(u8_index_buffer = 0u; u8_index_buffer < BUFFER_RX_SIZE ; u8_index_buffer++)
			{
				au8_buffer_rx[u8_index_buffer] = 0u;
			}
			BUTTONS_init();
			matrice_init();
			matrice_display();
			HAL_Delay(BLINK_DELAY);
			e_current_state = ST_POSER;
			break;

		//-- Wait for a new character --------------
		case ST_WAIT :
			if( BSP_UART_data_ready(UART2_ID) )
			{
				e_current_state = ST_RX;
				u8_index_buffer = 0u;
				u32_timeout_ms 	= 0u;
			}
			write_LED(true);		/* write_LED? Faites un ctrl+clic dessus pour voir... */
			HAL_Delay(BLINK_DELAY);	/* ... ça fonctionne aussi avec les macros, les variables. C'est votre nouveau meilleur ami */
			write_LED(false);
			HAL_Delay(BLINK_DELAY);
			break;

		case ST_POSER :
			collision = false;
			for (selected_element = 0; selected_element < 5; selected_element++) {
				collision = true;
				bool next = false;
				while(!next || collision == true) {
					next = false;
					if (BUTTON_left_read()) {
						if (elements[selected_element].posx > 0) {
							elements[selected_element].posx--;
						}
					}
					if (BUTTON_right_read()) {
						if (elements[selected_element].posx < 7) {
							elements[selected_element].posx++;
						}
					}
					if (BUTTON_up_read()) {
						if (elements[selected_element].posy > 0) {
							elements[selected_element].posy--;
						}
					}
					if (BUTTON_down_read()) {
						if (elements[selected_element].posy < 7) {
							elements[selected_element].posy++;
						}
					}
					if (BUTTON_center_read()) {
						next = true;
						for (int i = 0; i<100; i++) {
							if (!BUTTON_center_read()) {
								next = false;
								break;
							} else {
								HAL_Delay(10);
							}
						}
						if (next == false) {
							if (elements[selected_element].rotation == false) {
								elements[selected_element].rotation = true;
							} else {
								elements[selected_element].rotation = false;
							}
						}
					}
					matrice_init();
					for (int i = 0; i<selected_element+1; i++) {
						if (i != selected_element) {
							placer_bateau_dans_matrice(elements[i], VE);
						} else {
							collision = placer_bateau_dans_matrice(elements[i], B);
						}
					}
					matrice_display();
					HAL_Delay(200);
				}
				matrice_init();
				placer_bateau_dans_matrice(elements[selected_element], VE);
				matrice_display();
				HAL_Delay(1000);
			}
			e_current_state = ST_WAIT;
			break;
		//-- Save character received ----------------
		case ST_RX :

			// Receive and save each character
			if( BSP_UART_data_ready(UART2_ID) )
			{
				u32_timeout_ms 	= 0u;

				if(u8_index_buffer < BUFFER_RX_SIZE)
				{
					u8_char_rx = BSP_UART_get_next_byte(UART2_ID);
					au8_buffer_rx[u8_index_buffer] = u8_char_rx;
					u8_index_buffer++;
					printf("%c",u8_char_rx);
				}
				else
				{
					printf("String received = %s", au8_buffer_rx);
					e_current_state = ST_WAIT;
				}
			}

			// Timeout management
			u32_timeout_ms += TICK_PERIOD_MS;
			if(u32_timeout_ms > 2000)
			{
				e_current_state = ST_INIT;
			}

			break;

		default  :

			break;
		}
}


