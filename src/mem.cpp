// mem.cpp
#include "mem.h"
#include <string.h>

static emem_map_t _mem_map;


void mem_init(void* base_address)
{
	_mem_map.text.size = TEXT_SIZE;
	_mem_map.text.segment = reinterpret_cast<uint8_t*>(base_address);
	
	_mem_map.data.size = DATA_SIZE;
	_mem_map.data.segment = (reinterpret_cast<uint8_t*>(base_address)) + TEXT_SIZE;

	_mem_map.stack.size = 0;
	_mem_map.stack.segment = NULL;

	_mem_map.vmem.size = VMEM_SIZE;
	_mem_map.vmem.segment = (reinterpret_cast<uint8_t*>(base_address)) + TEXT_SIZE + DATA_SIZE;
}

emem_prog_err_t mem_program(emem_elf_hdr_t* elf)
{
	emem_prog_err_t return_value = EMEM_PROG_NO_ERROR;

	uint32_t text_size = elf->elf_size - elf->data_size;

	if (text_size > _mem_map.text.size)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_TEXT_OVERFLOW);
	}

	uint32_t data_size = elf->data_size;

	if (data_size > _mem_map.data.size)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_DATA_OVERFLOW);
	}

	uint32_t stack_demand = elf->stack_size;
	uint32_t stack_available = data_size > _mem_map.data.size ? 0 : _mem_map.data.size - data_size;

	if (stack_available < stack_demand)
	{
		return_value = static_cast<emem_prog_err_t>(return_value | EMEM_PROG_ERR_STACK_SIZE);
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
		memset(_mem_map.text.segment, 0x00, _mem_map.text.size);
		memset(_mem_map.data.segment, 0x00, _mem_map.data.size);
		memset(_mem_map.vmem.segment, 0x00, _mem_map.vmem.size);

		if (text_size)
			memcpy(_mem_map.text.segment, elf->text, text_size);
		if (data_size)
			memcpy(_mem_map.data.segment, elf->data, data_size);

		_mem_map.stack.size = stack_demand;
		_mem_map.stack.segment = &_mem_map.data.segment[data_size];
	}

	return return_value;
}

void* stack(uint32_t offset)
{
	if (_mem_map.stack.segment && offset < _mem_map.stack.size)
	{
		return reinterpret_cast<void*>(&_mem_map.stack.segment[offset]);
	}

	return NULL;
}

void* mem(uint32_t address)
{
	if (address >= TEXT() && address < DATA())
	{
		uint32_t offset = address - TEXT();
		return reinterpret_cast<void*>(&_mem_map.text.segment[offset]);
	}
	else if (address >= DATA() && address < VMEM())
	{
		uint32_t offset = address - DATA();
		return reinterpret_cast<void*>(&_mem_map.data.segment[offset]);
	}
	else if (address >= VMEM() && address < TOTAL())
	{
		uint32_t offset = address - VMEM();
		return reinterpret_cast<void*>(&_mem_map.vmem.segment[offset]);
	}

	return NULL;
}