#include "comms.h"

#include "matrice.h"
#include "stm32g4_uart.h"
#include "stm32g4xx_hal.h"

#include <stddef.h>

#define COMMS_UART                 UART1_ID
#define COMMS_BAUDRATE             115200u
#define COMMS_FRAME_START          0xA5u
#define COMMS_FRAME_SIZE           6u
#define COMMS_TIMEOUT_MS           5000u

typedef enum {
	COMMS_MSG_ATTACK_REQUEST = 1,
	COMMS_MSG_ATTACK_RESULT = 2,
	COMMS_MSG_ADVANCE = 3
} comms_message_t;

typedef struct {
	uint8_t type;
	uint8_t sequence;
	uint8_t data0;
	uint8_t data1;
} comms_frame_t;

static uint8_t rx_frame[COMMS_FRAME_SIZE];
static uint8_t rx_index;
static bool frame_pending;
static comms_frame_t pending_frame;
static uint8_t next_sequence;

static void send_frame(uint8_t type, uint8_t sequence, uint8_t data0, uint8_t data1)
{
	uint8_t frame[COMMS_FRAME_SIZE] = {
		COMMS_FRAME_START, type, sequence, data0, data1, 0
	};
	for (uint8_t i = 0; i < COMMS_FRAME_SIZE - 1; i++) {
		frame[COMMS_FRAME_SIZE - 1] ^= frame[i];
	}
	BSP_UART_puts(COMMS_UART, frame, COMMS_FRAME_SIZE);
}

static bool poll_frame(void)
{
	while (!frame_pending && BSP_UART_data_ready(COMMS_UART)) {
		uint8_t byte = BSP_UART_get_next_byte(COMMS_UART);
		if (rx_index == 0) {
			if (byte == COMMS_FRAME_START) {
				rx_frame[rx_index++] = byte;
			}
			continue;
		}

		rx_frame[rx_index++] = byte;
		if (rx_index == COMMS_FRAME_SIZE) {
			uint8_t checksum = 0;
			for (uint8_t i = 0; i < COMMS_FRAME_SIZE - 1; i++) {
				checksum ^= rx_frame[i];
			}
			rx_index = 0;
			if (checksum == rx_frame[COMMS_FRAME_SIZE - 1]) {
				pending_frame.type = rx_frame[1];
				pending_frame.sequence = rx_frame[2];
				pending_frame.data0 = rx_frame[3];
				pending_frame.data1 = rx_frame[4];
				frame_pending = true;
			}
		}
	}
	return frame_pending;
}

static bool take_frame(uint8_t type, comms_frame_t *frame)
{
	if (!poll_frame() || pending_frame.type != type) {
		return false;
	}
	*frame = pending_frame;
	frame_pending = false;
	return true;
}

void comms_init(void)
{
	rx_index = 0;
	frame_pending = false;
	next_sequence = 0;
	BSP_UART_init(COMMS_UART, COMMS_BAUDRATE);
}

bool verif_touche(uint8_t posx, uint8_t posy, bool *touche)
{
	if (posx >= 8 || posy >= 8 || touche == NULL) {
		return false;
	}

	uint8_t sequence = next_sequence++;
	send_frame(COMMS_MSG_ATTACK_REQUEST, sequence, posx, posy);

	uint32_t start = HAL_GetTick();
	comms_frame_t frame;
	while (HAL_GetTick() - start < COMMS_TIMEOUT_MS) {
		if (take_frame(COMMS_MSG_ATTACK_RESULT, &frame)) {
			if (frame.sequence == sequence) {
				*touche = frame.data0 != 0;
				return true;
			}
			continue;
		}
		HAL_Delay(1);
	}
	return false;
}

bool ecoute_touche(void)
{
	comms_frame_t frame;
	if (!take_frame(COMMS_MSG_ATTACK_REQUEST, &frame)) {
		return false;
	}

	bool touche = matrice_case_occupee(frame.data0, frame.data1);
	send_frame(COMMS_MSG_ATTACK_RESULT, frame.sequence, touche ? 1u : 0u, 0u);
	return true;
}

void broadcast_avance(comms_avance_t avance)
{
	send_frame(COMMS_MSG_ADVANCE, 0, (uint8_t)avance, 0);
}

bool ecoute_avance(comms_avance_t *avance)
{
	if (avance == NULL) {
		return false;
	}

	comms_frame_t frame;
	if (!take_frame(COMMS_MSG_ADVANCE, &frame)) {
		return false;
	}
	*avance = (comms_avance_t)frame.data0;
	return true;
}
