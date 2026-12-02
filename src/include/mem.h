#pragma once
#pragma pack(push, 1)

#include <stdint.h>
#include <stddef.h>


#define RAM_BASE    0x00000000u
#define RAM_SIZE    0x00100000u
#define RAM_MAX     (RAM_BASE + RAM_SIZE - 1u)

#define ROM_BASE    0x00100000u
#define ROM_SIZE    0x00010000u
#define ROM_MAX     (ROM_BASE + ROM_SIZE - 1u)

#define VMEM_BASE   0xF0000000u
#define VMEM_STRIDE (0x100u * 3u)
#define VMEM_HEIGHT 0x100u
#define VMEM_SIZE   (VMEM_STRIDE * VMEM_HEIGHT)
#define VMEM_MAX    (VMEM_BASE + VMEM_SIZE - 1u)

#define VMEM_FLAGS_BASE	VMEM_BASE + VMEM_SIZE
#define VMEM_FLAGS_SIZE 1u
#define VMEM_FLAGS_MAX  VMEM_FLAGS_BASE

#define TOTAL_MEMORY_SIZE (RAM_SIZE + ROM_SIZE + VMEM_SIZE + VMEM_FLAGS_SIZE)

#define VMEM_FLAG_DIRTY    (1u << 0)
#define VMEM_FLAG_VSYNC    (1u << 1)
#define VMEM_FLAG_ENABLE   (1u << 2)

typedef struct
{
	uint8_t* segment;
	uint32_t base;
	uint32_t max;
	uint32_t size;
} emem_segment_t;

typedef struct
{
	emem_segment_t ram;
	emem_segment_t rom;
	emem_segment_t vmem;
	emem_segment_t vmem_flags;
} emem_map_t;

typedef struct
{
	uint32_t elf_size;
	uint32_t data_size;
	uint32_t text_base;
	uint32_t data_base;

	uint8_t* text;
	uint8_t* data;
} emem_elf_hdr_t;

typedef enum
{
	EMEM_PROG_NO_ERROR			= 0x00,
	EMEM_PROG_ERR_ELF_SIZE      = 0x01,
	EMEM_PROG_ERR_NO_TEXT       = 0x02,
	EMEM_PROG_ERR_NO_DATA       = 0x04,
} emem_prog_err_t;

void mem_init();

void* mem(uint32_t address);

emem_prog_err_t mem_program(emem_elf_hdr_t* elf);
void mem_read_map(emem_map_t* map);
uint32_t mem_vmem_stride();
uint32_t mem_vmem_height();

#pragma pack(pop)