#pragma once
#pragma pack(push, 1)

#include <stdint.h>
#include <stddef.h>


#define RAM_BASE    0x00000000u
#define RAM_SIZE    0x00010000u						//64 KiB of internal RAM
#define RAM_MAX     (RAM_BASE + RAM_SIZE - 1u)

#define ROM_BASE    0x00100000u						// Actually unimplemented in RTL
#define ROM_SIZE    0x00001000u
#define ROM_MAX     (ROM_BASE + ROM_SIZE - 1u)

#define VMEM_BASE   0xF0000000u						// Actually unimplemented in RTL
#define VMEM_STRIDE (0x100u * 3u)
#define VMEM_HEIGHT 0x100u
#define VMEM_SIZE   (VMEM_STRIDE * VMEM_HEIGHT)
#define VMEM_MAX    (VMEM_BASE + VMEM_SIZE - 1u)

#define UART_BASE  0x00010000u
#define UART_SIZE  3								// 3 bytes: tx/rx, rxlen, txlen
#define UART_MAX   (UART_BASE + UART_SIZE - 1u)

#define VMEM_FLAGS_BASE	VMEM_BASE + VMEM_SIZE		// Actually unimplemented in RTL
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
	/** Memory mapped segments in RTL **/
	emem_segment_t vmem;
	emem_segment_t vmem_flags;
	emem_segment_t uart;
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
	MEM_ADDR_APP_BASE = 0x1000
} emem_reserved_addr_t;

void mem_init();

void* mem(uint32_t address, emem_access_type_t access_type);

emem_prog_err_t mem_program(emem_elf_hdr_t* elf);
void mem_read_map(emem_map_t* map);
uint32_t mem_vmem_stride();
uint32_t mem_vmem_height();

#pragma pack(pop)