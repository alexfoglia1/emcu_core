// mem.cpp
#include "mem.h"
#include <string.h>

static emem_map_t _mem_map;
static uint32_t* heap_map;
static uint32_t heap_highest;

void mem_init(void* base_address)
{
	_mem_map.text.base = TEXT();
	_mem_map.text.size = TEXT_SIZE;
	_mem_map.text.free = TEXT_SIZE;
	_mem_map.text.segment = reinterpret_cast<uint8_t*>(base_address);
	
	_mem_map.data.base = DATA();
	_mem_map.data.size = DATA_SIZE;
	_mem_map.data.free = DATA_SIZE;
	_mem_map.data.segment = (reinterpret_cast<uint8_t*>(base_address)) + TEXT_SIZE;

	_mem_map.stack.base = DATA();
	_mem_map.stack.size = 0;
	_mem_map.stack.free = 0;
	_mem_map.stack.segment = NULL;

	_mem_map.heap.base = DATA();
	_mem_map.heap.size = 0;
	_mem_map.heap.free = 0;
	_mem_map.heap.segment = NULL;

	_mem_map.vmem.base = VMEM();
	_mem_map.vmem.size = VMEM_SIZE;
	_mem_map.vmem.free = VMEM_SIZE;
	_mem_map.vmem.segment = (reinterpret_cast<uint8_t*>(base_address)) + TEXT_SIZE + DATA_SIZE;

	heap_map = NULL;
	heap_highest = 0;
}

emem_prog_err_t mem_program(emem_elf_hdr_t* elf)
{
	if (heap_map)
	{
		delete[] heap_map;
		heap_map = NULL;
		heap_highest = 0;

		_mem_map.heap.base = DATA();
		_mem_map.heap.segment = NULL;
		_mem_map.heap.size = 0;
		_mem_map.heap.free = 0;

		_mem_map.stack.base = DATA();
		_mem_map.stack.segment = NULL;
		_mem_map.stack.size = 0;
		_mem_map.stack.free = 0;
	}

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
		{
			memcpy(_mem_map.text.segment, elf->text, text_size);
			_mem_map.text.free = _mem_map.text.size - text_size;
		}
		if (data_size)
		{
			memcpy(_mem_map.data.segment, elf->data, data_size);
			_mem_map.data.free = _mem_map.data.size - data_size;
		}

		_mem_map.stack.size = stack_demand;
		_mem_map.stack.free = stack_demand;
		_mem_map.stack.base = _mem_map.data.base + data_size;
		_mem_map.stack.segment = &_mem_map.data.segment[data_size];

		_mem_map.heap.size = _mem_map.data.size - _mem_map.stack.size - data_size;
		_mem_map.heap.free = _mem_map.heap.size;
		_mem_map.heap.base = _mem_map.stack.base + _mem_map.stack.size;
		_mem_map.heap.segment = &_mem_map.data.segment[data_size + _mem_map.stack.size];

		heap_map = new uint32_t[_mem_map.heap.size];
		memset(heap_map, 0x00, _mem_map.heap.size * sizeof(uint32_t));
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

uint32_t heap_alloc(uint32_t size)
{
	uint32_t retval = 0xFFFFFFFF;
	if (_mem_map.heap.segment && size < _mem_map.heap.free)
	{
		for (uint32_t i = 0; i < _mem_map.heap.size; i++)
		{
			if (heap_map[i] == 0)
			{
				uint32_t available_at_i = 0;
				for (uint32_t j = 0; j < size; j++)
				{
					if (heap_map[i + j] != 0)
					{
						break;
					}
					else
					{
						available_at_i += 1;
					}
				}

				if (available_at_i == size)
				{
					if (i + size > heap_highest)
					{
						heap_highest = i + size;
					}

					heap_map[i] = size;
					for (uint32_t j = 1; j < size; j++)
						heap_map[i + j] = 0xFFFFFFFF;

					retval = _mem_map.heap.base + i;

					_mem_map.heap.free -= size;
					break;
				}
			}
		}
	}

	return retval;
}

bool heap_free(uint32_t address)
{
	if (address >= _mem_map.heap.base && address < _mem_map.heap.base + _mem_map.heap.size)
	{
		uint32_t offset = address - _mem_map.heap.base;
		if (heap_map[offset] > 0)
		{
			uint32_t allocated_size = heap_map[offset];
			
			memset(&heap_map[offset], 0x00, allocated_size * sizeof(uint32_t));
			memset(&_mem_map.heap.segment[offset], 0x00, allocated_size);

			_mem_map.heap.free += allocated_size;
			return true;
		}
	}

	return false;
}

void* mem(uint32_t address)
{
	if (address >= _mem_map.text.base && address < _mem_map.data.base)
	{
		uint32_t offset = address - _mem_map.text.base;
		return reinterpret_cast<void*>(&_mem_map.text.segment[offset]);
	}
	else if (address >= _mem_map.data.base && address < _mem_map.vmem.base)
	{
		uint32_t offset = address - _mem_map.data.base;
		return reinterpret_cast<void*>(&_mem_map.data.segment[offset]);
	}
	else if (address >= _mem_map.vmem.base && address < (_mem_map.vmem.base + _mem_map.vmem.size))
	{
		uint32_t offset = address - _mem_map.vmem.base;
		return reinterpret_cast<void*>(&_mem_map.vmem.segment[offset]);
	}

	return NULL;
}

void mem_read_elf_hdr(emem_elf_hdr_t* elf)
{
	uint32_t text_size = _mem_map.text.size - _mem_map.text.free;
	uint32_t data_size = _mem_map.data.size - _mem_map.data.free;
	uint32_t stack_size = _mem_map.stack.size;
	uint8_t* text = _mem_map.text.segment;
	uint8_t* data = _mem_map.data.segment;

	elf->elf_size = text_size + data_size;
	elf->data_size = data_size;
	elf->stack_size = stack_size;
	elf->text = text;
	elf->data = data;
}

void mem_read_map(emem_map_t* map)
{
	map->data.base = _mem_map.data.base;
	map->data.free = _mem_map.data.free;
	map->data.size = _mem_map.data.size;
	map->data.segment = _mem_map.data.segment;

	map->stack.base = _mem_map.stack.base;
	map->stack.free = _mem_map.stack.free;
	map->stack.size = _mem_map.stack.size;
	map->stack.segment = _mem_map.stack.segment;

	map->heap.base = _mem_map.heap.base;
	map->heap.free = _mem_map.heap.free;
	map->heap.size = _mem_map.heap.size;
	map->heap.segment = _mem_map.heap.segment;

	map->text.base = _mem_map.text.base;
	map->text.free = _mem_map.text.free;
	map->text.size = _mem_map.text.size;
	map->text.segment = _mem_map.text.segment;

	map->vmem.base = _mem_map.vmem.base;
	map->vmem.free = _mem_map.vmem.free;
	map->vmem.size = _mem_map.vmem.size;
	map->vmem.segment = _mem_map.vmem.segment;
}

uint32_t mem_heap_highest_address()
{
	return heap_highest;
}

void mem_read_heap_map(uint32_t* map, uint32_t highest_address)
{
	for (uint32_t i = 0; i < highest_address; i++)
	{
		map[i] = heap_map[i];
	}
}

uint32_t mem_vmem_stride()
{
	return VMEM_STRIDE;
}

uint32_t mem_vmem_height()
{
	return VMEM_HEIGHT;
}

void mem_vmem_set_dirty(bool is_dirty)
{
	_mem_map.vmem.free = is_dirty ? 0 : _mem_map.vmem.size;
}