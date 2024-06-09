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

#define VS1053_RST_PIN ((gpio_pin_t) 15u)
#define MIDI_BAUDRATE  (31250u)


int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2); // TODO this could be static
// static midi_set_bank
int8_t midi_init(void);
// int8_t midi_send_byte(uint8_t byte); // TODO this should be static
// midi_set_bank_melody
// midi_set_bank_drums1
// midi_set_bank_drums2
// midi_set_volume
// midi_set_instrument
// midi_note_on
// midi_note_off


#endif /* MIDI_H_ */