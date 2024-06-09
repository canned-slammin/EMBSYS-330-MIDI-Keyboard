#pragma once

#ifndef MIDI_H_
#define MIDI_H_

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/gpio.h>
#include <stdint.h>
#include <stdbool.h>

#include "uart4.h"

#define MIDI_BAUDRATE    (31250u)
#define MIDI_MIN_CMD_VAL (0x80) 
#define VS1053_RST_PIN   ((gpio_pin_t) 15u)

/*CMD nibbles*/
#define MIDI_NOTEOFF_CMD     ((0x8) << (1u))
#define MIDI_NOTEON_CMD      ((0x9) << (1u))
#define MIDI_AFTERTOUCH_CMD  ((0xA) << (1u))
#define MIDI_CTRLCHANGE_CMD  ((0xB) << (1u))
#define MIDI_PATCHCHANGE_CMD ((0xC) << (1u))
#define MIDI_CHNPRESSURE_CMD ((0xD) << (1u))
#define MIDI_PITCHBEND_CMD   ((0xE) << (1u))
#define MIDI_SYSMSG_CMD      ((0xF) << (1u))

int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2); // TODO this could be static
// static midi_set_bank
int8_t midi_init(void);
// midi_set_bank_melody
// midi_set_bank_drums1
// midi_set_bank_drums2
// midi_set_volume
// midi_set_instrument
// midi_note_on
// midi_note_off


#endif /* MIDI_H_ */