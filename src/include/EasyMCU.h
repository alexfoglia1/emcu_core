#pragma once
#ifdef __cplusplus
extern "C" {
#include <stddef.h>
#endif
	void EasyMCU_printf(char* string, void* vmem, size_t& x, size_t& y);
	int EasyMCU_init(void);
#ifdef __cplusplus
}
#endif
