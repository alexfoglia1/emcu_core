#pragma once
#ifdef __cplusplus
extern "C" {
#include <stddef.h>
#include <stdint.h>
#endif
	void EasyMCU_printf(char* string, void* vmem, size_t& x, size_t& y);
	bool EasyMCU_IsKeyPressed(int key);
	int  EasyMCU_init(void* font);
	uint32_t EasyMCU_GetTicks();
	uint32_t EasyMCU_Sleep(uint32_t millis);
#ifdef __cplusplus
}
#endif
