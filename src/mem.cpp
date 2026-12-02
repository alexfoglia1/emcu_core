// mem.cpp
#include "mem.h"
#include <string.h>

static emem_map_t _mem_map;

void mem_init()
{
	_mem_map.ram.base = RAM_BASE;
	_mem_map.ram.max  = RAM_MAX;
	_mem_map.ram.size = RAM_SIZE;
	_mem_map.ram.segment = new uint8_t[RAM_SIZE];
	memset(_mem_map.ram.segment, 0x00, RAM_SIZE);
	
	_mem_map.rom.base = ROM_BASE;
	_mem_map.rom.max  = ROM_MAX;
	_mem_map.rom.size = ROM_SIZE;
	_mem_map.rom.segment = new uint8_t[ROM_SIZE];
	memset(_mem_map.rom.segment, 0x00, ROM_SIZE);

	_mem_map.vmem.base = VMEM_BASE;
	_mem_map.vmem.max  = VMEM_MAX;
	_mem_map.vmem.size = VMEM_SIZE;
	_mem_map.vmem.segment = new uint8_t[VMEM_SIZE];
	memset(_mem_map.vmem.segment, 0x00, VMEM_SIZE);

	_mem_map.vmem_flags.base    = VMEM_FLAGS_BASE;
	_mem_map.vmem_flags.max	    = VMEM_FLAGS_MAX;
	_mem_map.vmem_flags.size    = VMEM_FLAGS_SIZE;
	_mem_map.vmem_flags.segment = new uint8_t[VMEM_FLAGS_SIZE];
	memset(_mem_map.vmem_flags.segment, 0x00, VMEM_FLAGS_SIZE);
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
			memcpy(mem(elf->text_base), elf->text, text_size);
		}
		if (data_size)
		{
			memcpy(mem(elf->data_base), elf->data, data_size);
		}
	}

	return return_value;
}


void* mem(uint32_t address)
{
	if (address >= _mem_map.ram.base && address <= _mem_map.ram.max)
	{
		uint32_t offset = address - _mem_map.ram.base;
		return reinterpret_cast<void*>(&_mem_map.ram.segment[offset]);
	}
	else if (address >= _mem_map.rom.base && address <= _mem_map.rom.max)
	{
		uint32_t offset = address - _mem_map.rom.base;
		return reinterpret_cast<void*>(&_mem_map.rom.segment[offset]);
	}
	else if (address >= _mem_map.vmem.base && address <= _mem_map.vmem.max)
	{
		uint32_t offset = address - _mem_map.vmem.base;
		return reinterpret_cast<void*>(&_mem_map.vmem.segment[offset]);
	}
	else if (address >= _mem_map.vmem_flags.base && address <= _mem_map.vmem_flags.max)
	{
		uint32_t offset = address - _mem_map.vmem_flags.base;
		return reinterpret_cast<void*>(&_mem_map.vmem_flags.segment[offset]);
	}

	return NULL;
}

void mem_read_map(emem_map_t* map)
{
	map->ram.base     = _mem_map.ram.base;
	map->ram.max      = _mem_map.ram.max;
	map->ram.size     = _mem_map.ram.size;
	map->ram.segment  = _mem_map.ram.segment;

	map->rom.base     = _mem_map.rom.base;
	map->rom.max      = _mem_map.rom.max;
	map->rom.size     = _mem_map.rom.size;
	map->rom.segment  = _mem_map.rom.segment;

	map->vmem.base    = _mem_map.vmem.base;
	map->vmem.max     = _mem_map.vmem.max;
	map->vmem.size    = _mem_map.vmem.size;
	map->vmem.segment = _mem_map.vmem.segment;

	map->vmem_flags.base    = _mem_map.vmem_flags.base;
	map->vmem_flags.max     = _mem_map.vmem_flags.max;
	map->vmem_flags.size    = _mem_map.vmem_flags.size;
	map->vmem_flags.segment = _mem_map.vmem_flags.segment;
}


uint32_t mem_vmem_stride()
{
	return VMEM_STRIDE;
}

uint32_t mem_vmem_height()
{
	return VMEM_HEIGHT;
}