#pragma once
#pragma pack(push, 1)

#include <stdint.h>
#include <stddef.h>

#define TEXT_SIZE 0x20000 /* Maximum of 2048 instruction per program */
#define DATA_SIZE 0x40000 /* 262 KiB for data */
#define VMEM_SIZE 0x30000 /* 256 x 256 RGB pixel data */

#define TEXT()  (0)										/** Text starts at 0x00000 **/
#define DATA()  (TEXT_SIZE)								/** Data starts at 0x20000 **/
#define VMEM()  (TEXT_SIZE + DATA_SIZE)					/** VMEM starts at 0x60000 **/
#define TOTAL() (TEXT_SIZE + DATA_SIZE + VMEM_SIZE)		/** Tot. memory is 0x90000 **/

typedef struct
{
	uint8_t* segment;
	uint32_t base;
	uint32_t free;
	uint32_t size;
} emem_segment_t;

typedef struct
{
	emem_segment_t text;
	emem_segment_t data;
	emem_segment_t stack;
	emem_segment_t vmem;
} emem_map_t;

typedef struct
{
	uint32_t elf_size;
	uint32_t data_size;
	uint32_t stack_size;
	uint8_t* text;
	uint8_t* data;
} emem_elf_hdr_t;

typedef enum
{
	EMEM_PROG_NO_ERROR			= 0x00,
	EMEM_PROG_ERR_TEXT_OVERFLOW = 0x01,
	EMEM_PROG_ERR_DATA_OVERFLOW = 0x02,
	EMEM_PROG_ERR_STACK_SIZE    = 0x04,
	EMEM_PROG_ERR_NO_TEXT       = 0x08,
	EMEM_PROG_ERR_NO_DATA       = 0x10
} emem_prog_err_t;

void mem_init(void* base_address);
emem_prog_err_t mem_program(emem_elf_hdr_t* elf);
void* stack(uint32_t offset);
void* mem(uint32_t address);

void mem_read_elf_hdr(emem_elf_hdr_t* elf);
void mem_read_map(emem_map_t* map);

#pragma pack(pop)