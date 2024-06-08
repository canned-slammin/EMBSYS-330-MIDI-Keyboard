#pragma once

#ifndef MIDI_H_
#define MIDI_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include <stdint.h>
#include <stdbool.h>

#include "uart4.h"

// static midi_send_byte
int8_t midi_send_byte(uint8_t byte);
// static toggle gpio
// static midi_send_command
// static midi_set_bank
// init MIDI
// midi_set_bank_melody
// midi_set_bank_drums1
// midi_set_bank_drums2
// midi_set_volume
// midi_set_instrument
// midi_note_on
// midi_note_off


#endif /* MIDI_H_ */