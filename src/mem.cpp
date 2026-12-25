// mem.cpp
#include "mem.h"
#include "cpu.h"
#include "EMCU.h"
#include <string.h>

#define UART_FIFO_LEN 255

static emem_map_t _mem_map;
static uint8_t* _uart_rx_fifo;
static uint8_t* _uart_tx_fifo;
static uint8_t _rx_fifo_wr_index;
static uint8_t _rx_fifo_rd_index;
static uint8_t _tx_fifo_wr_index;
static uint8_t _tx_fifo_rd_index;
static uint8_t _rx_fifo_len;
static uint8_t _tx_fifo_len;
static uint32_t _ticks_elapsed;
static uint16_t _psx_pad_buttons;
static uint16_t _tone;
static uint8_t _vblank;
static bool _reset_vblank;

void mem_init()
{
	_mem_map.ram.base = RAM_BASE;
	_mem_map.ram.max  = RAM_MAX;
	_mem_map.ram.size = RAM_SIZE;
	_mem_map.ram.segment = new uint8_t[RAM_SIZE];
	memset(_mem_map.ram.segment, 0x00, RAM_SIZE);

	_mem_map.sdram.base = SDRAM_BASE;
	_mem_map.sdram.max = SDRAM_MAX;
	_mem_map.sdram.size = SDRAM_SIZE;
	_mem_map.sdram.segment = new uint8_t[SDRAM_SIZE];
	memset(_mem_map.sdram.segment, 0x00, SDRAM_SIZE);

	_mem_map.vmem.base = VMEM_BASE;
	_mem_map.vmem.max  = VMEM_MAX;
	_mem_map.vmem.size = VMEM_SIZE;
	_mem_map.vmem.segment = new uint8_t[VMEM_SIZE];
	memset(_mem_map.vmem.segment, 0x00, VMEM_SIZE);

	_mem_map.palette.base = PALETTE_BASE;
	_mem_map.palette.max = PALETTE_MAX;
	_mem_map.palette.size = PALETTE_SIZE;
	_mem_map.palette.segment = new uint8_t[PALETTE_SIZE];

	_uart_rx_fifo = new uint8_t[UART_FIFO_LEN +3];
	_uart_tx_fifo = new uint8_t[UART_FIFO_LEN +3];

	_mem_map.uart.base = UART_BASE;
	_mem_map.uart.max = UART_MAX;
	_mem_map.uart.size = UART_SIZE;
	_mem_map.uart.segment = NULL;

	_mem_map.ticks.base = TICKS_BASE;
	_mem_map.ticks.max = TICKS_MAX;
	_mem_map.ticks.size = TICKS_SIZE;
	_mem_map.ticks.segment = reinterpret_cast<uint8_t*>(&_ticks_elapsed);

	_mem_map.pspad.base = PSPAD_BASE;
	_mem_map.pspad.max = PSPAD_MAX;
	_mem_map.pspad.size = PSPAD_SIZE;
	_mem_map.pspad.segment = reinterpret_cast<uint8_t*>(&_psx_pad_buttons);

	_mem_map.vblank.base = VBLANK_BASE;
	_mem_map.vblank.max = VBLANK_MAX;
	_mem_map.vblank.size = VBLANK_SIZE;
	_mem_map.vblank.segment = reinterpret_cast<uint8_t*>(&_vblank);

	_mem_map.tone.base = TONE_BASE;
	_mem_map.tone.max  = TONE_MAX;
	_mem_map.tone.size = TONE_SIZE;
	_mem_map.tone.segment = reinterpret_cast<uint8_t*>(&_tone);

	_rx_fifo_wr_index = 0;
	_rx_fifo_rd_index = 0;
	_tx_fifo_wr_index = 0;
	_tx_fifo_rd_index = 0;
	_rx_fifo_len = 0;
	_tx_fifo_len = 0;
	_ticks_elapsed = 0;
	_psx_pad_buttons = 0;
	_tone = 0;
	_vblank = 0;
	_reset_vblank = false;
}

emem_prog_err_t mem_program(emem_elf_hdr_t* elf)
{
	emem_prog_err_t return_value = EMEM_PROG_NO_ERROR;

	uint32_t elf_size = elf->elf_size;
	uint32_t text_size = elf->elf_size - elf->data_size;
	uint32_t data_size = elf->data_size;

	if (elf_size > TOTAL_MEMORY_SIZE)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_ELF_SIZE);
	}

	if (elf->text == NULL && text_size)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_NO_TEXT);
	}

	if (elf->data == NULL && data_size)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_NO_DATA);
	}

	if (return_value == EMEM_PROG_NO_ERROR)
	{
		if (text_size)
		{
			memcpy(mem(elf->text_base, emem_access_type_t::EMEM_WRITE), elf->text, text_size);
		}
		if (data_size)
		{
			memcpy(mem(elf->data_base, emem_access_type_t::EMEM_WRITE), elf->data, data_size);
		}

		cpu_set_ext_program_counter(elf->text_base);
	}

	return return_value;
}


void* mem(uint32_t address, emem_access_type_t access_type)
{
	if (address >= _mem_map.ram.base && address <= _mem_map.ram.max)
	{
		uint32_t offset = address - _mem_map.ram.base;
		return reinterpret_cast<void*>(&_mem_map.ram.segment[offset]);
	}
	else if (address >= _mem_map.sdram.base && address <= _mem_map.sdram.max)
	{
		uint32_t offset = address - _mem_map.sdram.base;
		return reinterpret_cast<void*>(&_mem_map.sdram.segment[offset]);
	}
	else if (address >= _mem_map.vmem.base && address <= _mem_map.vmem.max)
	{
		uint32_t offset = address - _mem_map.vmem.base;
		return reinterpret_cast<void*>(&_mem_map.vmem.segment[offset]);
	}
	else if (address >= _mem_map.palette.base && address <= _mem_map.palette.max)
	{
		uint32_t offset = address - _mem_map.palette.base;
		return reinterpret_cast<void*>(&_mem_map.palette.segment[offset]);
	}
	else if (address >= _mem_map.ticks.base && address <= _mem_map.ticks.max)
	{
		_ticks_elapsed = EMCU_GetTicks() * 1000;

		uint32_t offset = address - _mem_map.ticks.base;
		return reinterpret_cast<void*>(&_mem_map.ticks.segment[offset]);
	}
	else if (address >= _mem_map.pspad.base && address <= _mem_map.pspad.max && access_type == emem_access_type_t::EMEM_READ)
	{
		uint32_t offset = address - _mem_map.pspad.base;
		return reinterpret_cast<void*>(&_mem_map.pspad.segment[offset]);
	}
	else if (address >= _mem_map.uart.base && address <= _mem_map.uart.max)
	{
		void* ptr = NULL;
		if (access_type == emem_access_type_t::EMEM_READ && address == _mem_map.uart.base)
		{
			if (_rx_fifo_len)
			{
				ptr = reinterpret_cast<void*>(&_uart_rx_fifo[_rx_fifo_rd_index]);
				_rx_fifo_rd_index += 1;
				_rx_fifo_len -= 1;
			}
		}
		else if (access_type == emem_access_type_t::EMEM_WRITE && address == _mem_map.uart.base)
		{
			ptr = reinterpret_cast<void*>(&_uart_tx_fifo[_tx_fifo_wr_index]);
			_tx_fifo_wr_index += 1;
			_tx_fifo_len += 1;
		}
		else if (access_type == emem_access_type_t::EMEM_READ && address == _mem_map.uart.base + 0x01)
		{
			ptr = reinterpret_cast<void*>(&_rx_fifo_len);
		}
		else if (access_type == emem_access_type_t::EMEM_READ && address == _mem_map.uart.base + 0x02)
		{
			ptr = reinterpret_cast<void*>(&_tx_fifo_len);
		}

		return ptr;
	}
	else if (address >= _mem_map.vblank.base && address <= _mem_map.vblank.max)
	{
		if (_reset_vblank)
		{
			_vblank = 0;
		}
		else
		{
			_reset_vblank = true;
		}

		uint32_t offset = address - _mem_map.vblank.base;
		return reinterpret_cast<void*>(&_mem_map.vblank.segment[offset]);
	}
	else if (address >= _mem_map.tone.base && address <= _mem_map.tone.max)
	{
		uint32_t offset = address - _mem_map.tone.base;
		return reinterpret_cast<void*>(&_mem_map.tone.segment[offset]);
	}

	return NULL;
}

void mem_read_map(emem_map_t* map)
{
	map->ram.base     = _mem_map.ram.base;
	map->ram.max      = _mem_map.ram.max;
	map->ram.size     = _mem_map.ram.size;
	map->ram.segment  = _mem_map.ram.segment;

	map->sdram.base = _mem_map.sdram.base;
	map->sdram.max = _mem_map.sdram.max;
	map->sdram.size = _mem_map.sdram.size;
	map->sdram.segment = _mem_map.sdram.segment;

	map->vmem.base    = _mem_map.vmem.base;
	map->vmem.max     = _mem_map.vmem.max;
	map->vmem.size    = _mem_map.vmem.size;
	map->vmem.segment = _mem_map.vmem.segment;

	map->uart.base    = _mem_map.uart.base;
	map->uart.max     = _mem_map.uart.max;
	map->uart.size    = _mem_map.uart.size;
	map->uart.segment = _mem_map.uart.segment;

	map->palette.base = _mem_map.palette.base;
	map->palette.max = _mem_map.palette.max;
	map->palette.size = _mem_map.palette.size;
	map->palette.segment = _mem_map.palette.segment;

	map->ticks.base = _mem_map.palette.base;
	map->ticks.max = _mem_map.palette.max;
	map->ticks.size = _mem_map.palette.size;
	map->ticks.segment = _mem_map.palette.segment;

	map->pspad.base = _mem_map.palette.base;
	map->pspad.max = _mem_map.palette.max;
	map->pspad.size = _mem_map.palette.size;
	map->pspad.segment = _mem_map.palette.segment;

	map->vblank.base = _mem_map.vblank.base;
	map->vblank.max = _mem_map.vblank.max;
	map->vblank.size = _mem_map.vblank.size;
	map->vblank.segment = _mem_map.vblank.segment;

	map->tone.base = _mem_map.tone.base;
	map->tone.max = _mem_map.tone.max;
	map->tone.size = _mem_map.tone.size;
	map->tone.segment = _mem_map.tone.segment;
}


uint32_t mem_vmem_stride()
{
	return VMEM_STRIDE;
}

uint32_t mem_vmem_height()
{
	return VMEM_HEIGHT;
}

uint8_t mem_dequeue_uart_tx(bool* can_read)
{
	if (_tx_fifo_len == 0)
	{
		*can_read = false;
		return 0;
	}
	else
	{
		*can_read = true;
		uint8_t byte_tx = _uart_tx_fifo[_tx_fifo_rd_index];
		_tx_fifo_rd_index += 1;
		_tx_fifo_len -= 1;

		return byte_tx;
	}
}

void mem_enqueue_uart_rx(uint8_t byte_rx)
{
	_uart_rx_fifo[_rx_fifo_wr_index] = byte_rx;
	_rx_fifo_wr_index += 1;
	_rx_fifo_len += 1;
}

uint8_t mem_uart_pending_bytes_tx()
{
	return _tx_fifo_len;
}

uint8_t mem_uart_pending_bytes_rx()
{
	return _rx_fifo_len;
}

void mem_set_psx_pad_buttons_state(uint16_t buttons_state)
{
	_psx_pad_buttons = buttons_state;
}

uint16_t mem_get_psx_pad_buttons_state()
{
	return _psx_pad_buttons;
}

void mem_set_vblank(uint8_t vblank)
{
	_reset_vblank = false;
	_vblank = vblank;
}

uint8_t mem_get_vblank()
{
	return _vblank;
}

uint16_t mem_get_tone()
{
	return _tone;
}