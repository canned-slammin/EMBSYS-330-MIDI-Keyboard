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

#define MIDI_BAUDRATE  (31250u)
#define VS1053_RST_PIN ((gpio_pin_t)15u)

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
#define MIDI_DRUMS_BANK   (0x78)
#define MIDI_MELODY_BANK  (0x79)

/* notes */
#define MIDI_NOTE_G9       (127)
#define MIDI_NOTE_Gb9      (126)
#define MIDI_NOTE_F9       (125)
#define MIDI_NOTE_E9       (124)
#define MIDI_NOTE_Eb9      (123)
#define MIDI_NOTE_D9       (122)
#define MIDI_NOTE_Db9      (121)
#define MIDI_NOTE_C9       (120)
#define MIDI_NOTE_B8       (119)
#define MIDI_NOTE_Bb8      (118)
#define MIDI_NOTE_A8       (117)
#define MIDI_NOTE_Ab8      (116)
#define MIDI_NOTE_G8       (115)
#define MIDI_NOTE_Gb8      (114)
#define MIDI_NOTE_F8       (113)
#define MIDI_NOTE_E8       (112)
#define MIDI_NOTE_Eb8      (111)
#define MIDI_NOTE_D8       (110)
#define MIDI_NOTE_Db8      (109)
#define MIDI_NOTE_C8       (108)
#define MIDI_NOTE_B7       (107)
#define MIDI_NOTE_Bb7      (106)
#define MIDI_NOTE_A7       (105)
#define MIDI_NOTE_Ab7      (104)
#define MIDI_NOTE_G7       (103)
#define MIDI_NOTE_Gb7      (102)
#define MIDI_NOTE_F7       (101)
#define MIDI_NOTE_E7       (100)
#define MIDI_NOTE_Eb7      (99)
#define MIDI_NOTE_D7       (98)
#define MIDI_NOTE_Db7      (97)
#define MIDI_NOTE_C7       (96)
#define MIDI_NOTE_B6       (95)
#define MIDI_NOTE_Bb6      (94)
#define MIDI_NOTE_A6       (93)
#define MIDI_NOTE_Ab6      (92)
#define MIDI_NOTE_G6       (91)
#define MIDI_NOTE_Gb6      (90)
#define MIDI_NOTE_F6       (89)
#define MIDI_NOTE_E6       (88)
#define MIDI_NOTE_Eb6      (87)
#define MIDI_NOTE_D6       (86)
#define MIDI_NOTE_Db6      (85)
#define MIDI_NOTE_C6       (84)
#define MIDI_NOTE_B5       (83)
#define MIDI_NOTE_Bb5      (82)
#define MIDI_NOTE_A5       (81)
#define MIDI_NOTE_Ab5      (80)
#define MIDI_NOTE_G5       (79)
#define MIDI_NOTE_Gb5      (78)
#define MIDI_NOTE_F5       (77)
#define MIDI_NOTE_E5       (76)
#define MIDI_NOTE_Eb5      (75)
#define MIDI_NOTE_D5       (74)
#define MIDI_NOTE_Db5      (73)
#define MIDI_NOTE_C5       (72)
#define MIDI_NOTE_B4       (71)
#define MIDI_NOTE_Bb4      (70)
#define MIDI_NOTE_A4       (69)
#define MIDI_NOTE_Ab4      (68)
#define MIDI_NOTE_G4       (67)
#define MIDI_NOTE_Gb4      (66)
#define MIDI_NOTE_F4       (65)
#define MIDI_NOTE_E4       (64)
#define MIDI_NOTE_Eb4      (63)
#define MIDI_NOTE_D4       (62)
#define MIDI_NOTE_Db4      (61)
#define MIDI_NOTE_C4       (60)
#define MIDI_NOTE_B3       (59)
#define MIDI_NOTE_A        (58)
#define MIDI_NOTE_A3       (57)
#define MIDI_NOTE_Ab3      (56)
#define MIDI_NOTE_G3       (55)
#define MIDI_NOTE_Gb3      (54)
#define MIDI_NOTE_F3       (53)
#define MIDI_NOTE_E3       (52)
#define MIDI_NOTE_Eb3      (51)
#define MIDI_NOTE_D3       (50)
#define MIDI_NOTE_Db3      (49)
#define MIDI_NOTE_C3       (48)
#define MIDI_NOTE_B2       (47)
#define MIDI_NOTE_Bb2      (46)
#define MIDI_NOTE_A2       (45)
#define MIDI_NOTE_Ab2      (44)
#define MIDI_NOTE_G2       (43)
#define MIDI_NOTE_Gb2      (42)
#define MIDI_NOTE_F2       (41)
#define MIDI_NOTE_E2       (40)
#define MIDI_NOTE_Eb2      (39)
#define MIDI_NOTE_D2       (38)
#define MIDI_NOTE_Db2      (37)
#define MIDI_NOTE_C2       (36)
#define MIDI_NOTE_B1       (35)
#define MIDI_NOTE_Bb1      (34)
#define MIDI_NOTE_A1       (33)
#define MIDI_NOTE_Ab1      (32)
#define MIDI_NOTE_G1       (31)
#define MIDI_NOTE_Gb1      (30)
#define MIDI_NOTE_F1       (29)
#define MIDI_NOTE_E1       (28)
#define MIDI_NOTE_Eb1      (27)
#define MIDI_NOTE_D1       (26)
#define MIDI_NOTE_Db1      (25)
#define MIDI_NOTE_C1       (24)
#define MIDI_NOTE_B0       (23)
#define MIDI_NOTE_Bb0      (22)
#define MIDI_NOTE_A0       (21)
#define MIDI_NOTE_25960KHZ (20)
#define MIDI_NOTE_24500KHZ (19)
#define MIDI_NOTE_23120KHZ (18)
#define MIDI_NOTE_21830KHZ (17)
#define MIDI_NOTE_20600KHZ (16)
#define MIDI_NOTE_19450KHZ (15)
#define MIDI_NOTE_18350KHZ (14)
#define MIDI_NOTE_17320KHZ (13)
#define MIDI_NOTE_16350KHZ (12)
#define MIDI_NOTE_15430KHZ (11)
#define MIDI_NOTE_14570KHZ (10)
#define MIDI_NOTE_13750KHZ (9)
#define MIDI_NOTE_12980KHZ (8)
#define MIDI_NOTE_12250KHZ (7)
#define MIDI_NOTE_11560KHZ (6)
#define MIDI_NOTE_10910KHZ (5)
#define MIDI_NOTE_10300KHZ (4)
#define MIDI_NOTE_9720KHZ  (3)
#define MIDI_NOTE_9180KHZ  (2)
#define MIDI_NOTE_8660KHZ  (1)
#define MIDI_NOTE_8180KHZ  (0)

/*instruments*/
typedef struct {
	char *name;
	uint8_t index;
} Instrument;

int8_t midi_init(void);
int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2);
int8_t midi_set_bank(uint8_t channel, uint8_t bank);
int8_t midi_set_instrument(uint8_t channel, uint8_t bank, uint8_t instrument);
int8_t midi_set_note(uint8_t channel, uint8_t note, uint8_t on);
int8_t midi_set_volume(uint8_t channel, uint8_t volume);

#endif /* MIDI_H_ */