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
	void EasyMCU_printf(char* string, void* vmem, size_t& x, size_t& y);
	bool EasyMCU_IsKeyPressed(int key);
	int  EasyMCU_init(emem_elf_hdr_t* firmware=nullptr);
	uint32_t EasyMCU_GetTicks();
	uint32_t EasyMCU_Sleep(uint32_t millis);
#ifdef __cplusplus
}
#endif

