#pragma once
#pragma pack(push, 1)

#include <stdint.h>
#include <stddef.h>


#define RAM_BASE    0x00000000u
#define RAM_SIZE    0x00010000u						//64 KiB of internal M9K 
#define SDRAM_BASE  RAM_SIZE
#define SDRAM_SIZE  0x04000000u						//64 MiB of SDRAM
#define SDRAM_MAX   (SDRAM_BASE + SDRAM_SIZE - 1u)
#define RAM_MAX     (RAM_BASE + RAM_SIZE - 1u)

#define VMEM_BASE   0xF0040000
#define VMEM_STRIDE 0x140                         // 320 px width
#define VMEM_HEIGHT 0xF0						  // 240 px height
#define VMEM_SIZE   (VMEM_STRIDE * VMEM_HEIGHT)	  // 76800 bytes
#define VMEM_MAX    (VMEM_BASE + VMEM_SIZE - 1u)

#define UART_BASE  0xF6000000u
#define UART_SIZE  3								// 3 bytes: tx/rx, rxlen, txlen
#define UART_MAX   (UART_BASE + UART_SIZE - 1u)

#define TICKS_BASE 0xF7000000u
#define TICKS_SIZE 3
#define TICKS_MAX  (TICKS_BASE + TICKS_SIZE -1u)

#define PSPAD_BASE 0xF8000000u
#define PSPAD_SIZE 2
#define PSPAD_MAX (PSPAD_BASE + PSPAD_SIZE -1u)

#define VBLANK_BASE 0xF9000000u
#define VBLANK_SIZE 1
#define VBLANK_MAX (VBLANK_BASE + VBLANK_SIZE -1u)

#define TONE_BASE 0xFA000000u
#define TONE_SIZE 2
#define TONE_MAX (TONE_BASE + TONE_SIZE -1u)

#define PALETTE_BASE 0xF0060000
#define PALETTE_SIZE 0x200
#define PALETTE_MAX (PALETTE_BASE + PALETTE_SIZE -1u)

#define TOTAL_MEMORY_SIZE (RAM_SIZE + SDRAM_SIZE + VMEM_SIZE + PALETTE_SIZE)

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
	emem_segment_t sdram;

	/** Memory mapped segments in RTL **/
	emem_segment_t uart;
	emem_segment_t ticks;
	emem_segment_t pspad;
	emem_segment_t vblank;
	emem_segment_t tone;

	/** Separated RAM **/
	emem_segment_t vmem;
	emem_segment_t palette;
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

typedef enum : uint8_t
{
	EMEM_READ = 0x00,
	EMEM_WRITE = 0x01
} emem_access_type_t;


typedef enum : uint32_t
{
	MEM_ADDR_BOOTLOADER_BASE = 0x0000,
	MEM_ADDR_BOOTLOADER_END = 0x0B52,
	MEM_ADDR_IVT_BASE = 0x0BA0,
	MEM_ADDR_IVT_END = 0x0F9F,
	MEM_ADDR_BOOT_RXBUF_BASE = 0x0FA0,
	MEM_ADDR_BOOT_RXBUF_END  = 0x0FAF,
	MEM_ADDR_APP_BASE = 0x1000,
} emem_reserved_addr_t;

void mem_init();

void* mem(uint32_t address, emem_access_type_t access_type);

emem_prog_err_t mem_program(emem_elf_hdr_t* elf);
void mem_read_map(emem_map_t* map);
uint32_t mem_vmem_stride();
uint32_t mem_vmem_height();

#pragma pack(pop)