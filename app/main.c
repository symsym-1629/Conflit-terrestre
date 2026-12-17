/**
 *******************************************************************************
 * @file 	main.c
 * @author 	jjo
 * @date 	Mar 29, 2024
 * @brief	Fichier principal de votre projet sur carte Nucléo STM32G431KB
 *******************************************************************************
 */

#include "config.h"
#include "App/app_fsm.h"
#include "stm32g4_sys.h"
#include "button.h"
#include "stm32g4_systick.h"
#include "stm32g4_gpio.h"
#include "stm32g4_uart.h"
#include "stm32g4_utils.h"
#include "WS2812/stm32g4_ws2812.h"

#include <stdio.h>

#define BLINK_DELAY		100	//ms

/**
  * @brief  Point d'entrée de votre application
  */
int main(void)
{
	/* Cette ligne doit rester la première de votre main !
	 * Elle permet d'initialiser toutes les couches basses des drivers (Hardware Abstraction Layer),
	 * condition préalable indispensable à l'exécution des lignes suivantes.
	 */
	//HAL_Init();

		/* Initialisation des périphériques utilisés dans votre programme */
	//BSP_GPIO_enable();
	//BSP_UART_init(UART2_ID,115200);
		/* Indique que les printf sont dirigés vers l'UART2 */
	//BSP_SYS_set_std_usart(UART2_ID, UART2_ID, UART2_ID);

	//BSP_GPIO_pin_config(LED_GREEN_GPIO, LED_GREEN_PIN, GPIO_MODE_OUTPUT_PP,GPIO_NOPULL,GPIO_SPEED_FREQ_HIGH,GPIO_NO_AF);
	//BUTTONS_init();
	/* Tâche de fond, boucle infinie, Infinite loop,... quelque soit son nom vous n'en sortirez jamais */
	while (1)
	{
		//if (BUTTON_center_read() == true) {
		//	HAL_GPIO_WritePin(LED_GREEN_GPIO, LED_GREEN_PIN, true);
		//} else {
		//	HAL_GPIO_WritePin(LED_GREEN_GPIO, LED_GREEN_PIN, false);
		//}
		App_FSM();
	}
}
