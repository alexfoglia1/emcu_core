#include <Windows.h>
#include <stdint.h>
#include <string.h>
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio/miniaudio.h"
#include <atomic>

#include "EMCU.h"

#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

#include "mem.h"

#include <stdint.h>
#include <string.h>

#define H 1
#define L 0
#define IMG_W VMEM_STRIDE
#define IMG_H VMEM_HEIGHT

static ma_device audioDevice;
static std::atomic<uint16_t> currentTone{ 0 };

static void audioCallback(ma_device* device,
	void* output,
	const void* input,
	ma_uint32 frameCount)
{
	static double phase = 0.0;

	int16_t* samples = static_cast<int16_t*>(output);

	constexpr double CLK_FREQ = 50000000.0;
	constexpr double PHASE_MOD = 1073741824.0;
	constexpr int16_t AMPLITUDE = 4000;

	for (ma_uint32 i = 0; i < frameCount; i++)
	{
		uint16_t tone = currentTone.load(
			std::memory_order_relaxed
		);

		if (!tone)
		{
			samples[i] = 0;
			phase = 0.0;
			continue;
		}

		phase += (tone * CLK_FREQ) /
			(PHASE_MOD * device->sampleRate);

		if (phase >= 1.0)
			phase -= 1.0;

		samples[i] = phase < 0.5
			? AMPLITUDE
			: -AMPLITUDE;
	}
}

uint32_t EMCU_GetTicks()
{
	return static_cast<uint32_t>(GetTickCount64());
}

uint32_t EMCU_Sleep(uint32_t millis)
{
	Sleep(millis);

	return 0;
}

void EMCU_ReceiveSerialByte(uint8_t byte_rx)
{
	extern void mem_enqueue_uart_rx(uint8_t byte_rx);
	mem_enqueue_uart_rx(byte_rx);
}

uint8_t EMCU_TransmitSerialByte(bool* readDone)
{
	extern uint8_t mem_dequeue_uart_tx(bool*);
	return mem_dequeue_uart_tx(readDone);
}

uint8_t EMCU_UartRxAvailable()
{
	extern uint8_t mem_uart_pending_bytes_rx();
	return mem_uart_pending_bytes_rx();
}

uint8_t EMCU_UartTxAvailable()
{
	extern uint8_t mem_uart_pending_bytes_tx();
	return mem_uart_pending_bytes_tx();
}

void EMCU_SetPadButtonsState(psx_pad_buttons_t buttons_state)
{
	extern void mem_set_psx_pad_buttons_state(uint16_t buttons_state);
	mem_set_psx_pad_buttons_state(static_cast<uint16_t>(buttons_state));
}

psx_pad_buttons_t EMCU_GetPadButtonsState()
{
	extern uint16_t mem_get_psx_pad_buttons_state();
	return static_cast<psx_pad_buttons_t>(mem_get_psx_pad_buttons_state());
}

bool EMCU_IsVBlank()
{
	extern uint8_t mem_get_vblank();
	return mem_get_vblank() > 0;
}

void EMCU_SetVBlank()
{
	extern void mem_set_vblank(uint8_t vblank);
	mem_set_vblank(1);
}

uint16_t EMCU_CurrentTone()
{
	extern uint16_t mem_get_tone();
	return mem_get_tone();
}

void EMCU_Play(uint16_t tone)
{
	currentTone.store(tone, std::memory_order_relaxed);
}

int EMCU_init(emem_elf_hdr_t* firmware)
{
	ma_device_config config =
		ma_device_config_init(ma_device_type_playback);

	config.playback.format = ma_format_s16;
	config.playback.channels = 1;
	config.sampleRate = 48000;
	config.dataCallback = audioCallback;

	if (ma_device_init(nullptr, &config, &audioDevice)
		== MA_SUCCESS)
	{
		if (ma_device_start(&audioDevice) != MA_SUCCESS)
			ma_device_uninit(&audioDevice);
	}

	mem_init();
	cpu_init();

	if (firmware != NULL)
	{
		mem_program(firmware);
	}

    return 0;
}
