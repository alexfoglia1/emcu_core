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
	void EMCU_printf(char* string, void* vmem, size_t& x, size_t& y);
	bool EMCU_IsKeyPressed(int key);
	int  EMCU_init(emem_elf_hdr_t* firmware=nullptr);
	uint32_t EMCU_GetTicks();
	uint32_t EMCU_Sleep(uint32_t millis);
	void EMCU_ReceiveSerialByte(uint8_t byte_rx);
	uint8_t EMCU_TransmitSerialByte(bool* readDone);
	uint8_t EMCU_UartRxAvailable();
	uint8_t EMCU_UartTxAvailable();
#ifdef __cplusplus
}
#endif

