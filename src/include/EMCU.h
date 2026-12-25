#pragma once

#ifdef __cplusplus
#include "mem.h"
#include "cpu.h"
extern "C" {
#include <stddef.h>
#include <stdint.h>
#else
#include "mem.h"
#include "cpu.h"
#endif

typedef enum
{
	// Standard pad
	PAD_SELECT = 1 << 0,
	PAD_L3 = 1 << 1,
	PAD_R3 = 1 << 2,
	PAD_START = 1 << 3,
	PAD_UP = 1 << 4,
	PAD_RIGHT = 1 << 5,
	PAD_DOWN = 1 << 6,
	PAD_LEFT = 1 << 7,
	PAD_L2 = 1 << 8,
	PAD_R2 = 1 << 9,
	PAD_L1 = 1 << 10,
	PAD_R1 = 1 << 11,
	PAD_TRIANGLE = 1 << 12,
	PAD_CIRCLE = 1 << 13,
	PAD_CROSS = 1 << 14,
	PAD_SQUARE = 1 << 15,
} psx_pad_buttons;

typedef uint16_t psx_pad_buttons_t;

void EMCU_printf(char* string, void* vmem, size_t& x, size_t& y); // Deprecated
bool EMCU_IsKeyPressed(int key);
int  EMCU_init(emem_elf_hdr_t* firmware=nullptr);
uint32_t EMCU_GetTicks();
uint32_t EMCU_Sleep(uint32_t millis);
void EMCU_ReceiveSerialByte(uint8_t byte_rx);
uint8_t EMCU_TransmitSerialByte(bool* readDone);
uint8_t EMCU_UartRxAvailable();
uint8_t EMCU_UartTxAvailable();
void EMCU_SetPadButtonsState(psx_pad_buttons_t buttons_state);
psx_pad_buttons_t EMCU_GetPadButtonsState();
bool EMCU_IsVBlank();
void EMCU_SetVBlank();
uint16_t EMCU_CurrentTone();
void EMCU_Play(uint16_t tone);

#ifdef __cplusplus
}
#endif

