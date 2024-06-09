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
#define VS1053_RST_PIN   ((gpio_pin_t) 15u)

/*command nibbles*/
#define MIDI_NOTEOFF     ((0x8) << (4u))
#define MIDI_NOTEON      ((0x9) << (4u))
#define MIDI_AFTERTOUCH  ((0xA) << (4u))
#define MIDI_CTRLCHANGE  ((0xB) << (4u))
#define MIDI_PATCHCHANGE ((0xC) << (4u))
#define MIDI_CHNPRESSURE ((0xD) << (4u))
#define MIDI_PITCHBEND   ((0xE) << (4u))
#define MIDI_SYSMSG      ((0xF) << (4u))

/*parameter bytes*/
#define MIDI_BANK_SELECT (0x00)
#define MIDI_CHAN_VOLUME (0x07)

/*data bytes*/
#define MIDI_DEFAULT_BANK (0x00)
#define MIDI_DRUMS1_BANK  (0x78)
#define MIDI_DRUMS2_BANK  (0x7F)
#define MIDI_MELODY_BANK  (0x79)

int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2);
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