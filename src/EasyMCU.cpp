#include <Windows.h>
#include <stdint.h>
#include <string.h>

#include "EasyMCU.h"

#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

uint8_t* _font = NULL;

void symbol_overlay(uint8_t* image, size_t symbol_offset, size_t& x, size_t& y)
{
	if (_font == NULL) return;
	const auto font_5x5 =
		reinterpret_cast<const uint8_t(*)[5][5]>(_font);

	const size_t width = IMG_W / 3;

	if (x + 5 > width)
	{
		x = 0;
		y += 6;
	}

	if (y + 5 > IMG_H)
		return;

	for (size_t yy = 0; yy < 5; yy++)
	{
		for (size_t xx = 0; xx < 5; xx++)
		{
			if (font_5x5[symbol_offset][yy][xx] & 0x1)
			{
				size_t image_idx = (y + yy) * IMG_W + (x + xx) * 3;

				image[image_idx + 0] = 40;		// B
				image[image_idx + 1] = 255;     // G
				image[image_idx + 2] = 40;      // R
			}
		}
	}

	x += 5;
}

static void string_overlay(uint8_t* image, const char* buf, size_t& x, size_t& y)
{
	size_t _x = x;
	size_t _y = y;

	for (size_t i = 0; buf[i] != '\0'; i++)
	{
		char curChar = buf[i];

		if (curChar == '\n')
		{
			_x = 0;
			_y += 6;
			continue;
		}

		if (curChar == '\r')
		{
			_x = 0;
			continue;
		}

		if (curChar < ' ' || curChar > '~')
			continue;

		unsigned offset = curChar - ' ';

		symbol_overlay(image, offset, _x, _y);
	}

	x = _x;
	y = _y;
}

void EasyMCU_printf(char* string, void* vmem, size_t& x, size_t& y)
{
	if (vmem)
	{
		string_overlay(reinterpret_cast<uint8_t*>(vmem), string, x, y);
	}
}

bool EasyMCU_IsKeyPressed(int key)
{
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

uint32_t EasyMCU_GetTicks()
{
	return static_cast<uint32_t>(GetTickCount64());
}

uint32_t EasyMCU_Sleep(uint32_t millis)
{
	Sleep(millis);

	return 0;
}

void EasyMCU_ReceiveSerialByte(uint8_t byte_rx)
{
	extern void mem_enqueue_uart_rx(uint8_t byte_rx);
	mem_enqueue_uart_rx(byte_rx);
}

uint8_t EasyMCU_TransmitSerialByte(bool* readDone)
{
	extern uint8_t mem_dequeue_uart_tx(bool*);
	return mem_dequeue_uart_tx(readDone);
}

int EasyMCU_init(emem_elf_hdr_t* firmware)
{
	_font = NULL;

	mem_init();
	cpu_init();

	if (firmware != NULL)
	{
		mem_program(firmware);
		_font = reinterpret_cast<uint8_t*>(mem(firmware->data_base, emem_access_type_t::EMEM_READ));
	}

    return 0;
}