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
struct instrument {
	char *name;
	uint8_t index;
};

struct instrument melody_list[] = {
	[0].name = "Acoustic Grand Piano",
	[0].index = 1,
	[1].name = "Bright Acoustic Piano",
	[1].index = 2,
	[2].name = "Electric Grand Piano",
	[2].index = 3,
	[3].name = "Honky-tonk Piano",
	[3].index = 4,
	[4].name = "Electric Piano 1",
	[4].index = 5,
	[5].name = "Electric Piano 2",
	[5].index = 6,
	[6].name = "Harpsichord",
	[6].index = 7,
	[7].name = "Clavi",
	[7].index = 8,
	[8].name = "Celesta",
	[8].index = 9,
	[9].name = "Glockenspiel",
	[9].index = 10,
	[10].name = "Music Box",
	[10].index = 11,
	[11].name = "Vibraphone",
	[11].index = 12,
	[12].name = "Marimba",
	[12].index = 13,
	[13].name = "Xylophone",
	[13].index = 14,
	[14].name = "Tubular Bells",
	[14].index = 15,
	[15].name = "Dulcimer",
	[15].index = 16,
	[16].name = "Drawbar Organ",
	[16].index = 17,
	[17].name = "Percussive Organ",
	[17].index = 18,
	[18].name = "Rock Organ",
	[18].index = 19,
	[19].name = "Church Organ",
	[19].index = 20,
	[20].name = "Reed Organ",
	[20].index = 21,
	[21].name = "Accordion",
	[21].index = 22,
	[22].name = "Harmonica",
	[22].index = 23,
	[23].name = "Tango Accordion",
	[23].index = 24,
	[24].name = "Acoustic Guitar",
	[24].index = 25,
	[25].name = "Acoustic Guitar",
	[25].index = 26,
	[26].name = "Electric Guitar 1",
	[26].index = 27,
	[27].name = "Electric Guitar 2",
	[27].index = 28,
	[28].name = "Electric Guitar 3",
	[28].index = 29,
	[29].name = "Overdriven Guitar",
	[29].index = 30,
	[30].name = "Distortion Guitar",
	[30].index = 31,
	[31].name = "Guitar Harmonics",
	[31].index = 32,
	[32].name = "Acoustic Bass",
	[32].index = 33,
	[33].name = "Electric Bass 1",
	[33].index = 34,
	[34].name = "Electric Bass 2",
	[34].index = 35,
	[35].name = "Fretless Bass",
	[35].index = 36,
	[36].name = "Slap Bass 1",
	[36].index = 37,
	[37].name = "Slap Bass 2",
	[37].index = 38,
	[38].name = "Synth Bass 1",
	[38].index = 39,
	[39].name = "Synth Bass 2",
	[39].index = 40,
	[40].name = "Violin 1",
	[40].index = 41,
	[41].name = "Viola",
	[41].index = 42,
	[42].name = "Cello",
	[42].index = 43,
	[43].name = "Contrabass",
	[43].index = 44,
	[44].name = "Tremolo Strings",
	[44].index = 45,
	[45].name = "Pizzicato Strings",
	[45].index = 46,
	[46].name = "Orchestral Harp",
	[46].index = 47,
	[47].name = "Timpani",
	[47].index = 48,
	[48].name = "String Ensembles 1",
	[48].index = 49,
	[49].name = "String Ensembles 2",
	[49].index = 50,
	[50].name = "Synth Strings 1",
	[50].index = 51,
	[51].name = "Synth Strings 2",
	[51].index = 52,
	[52].name = "Choir Aahs",
	[52].index = 53,
	[53].name = "Voice Oohs",
	[53].index = 54,
	[54].name = "Synth Voice",
	[54].index = 55,
	[55].name = "Orchestra Hit",
	[55].index = 56,
	[56].name = "Trumpet",
	[56].index = 57,
	[57].name = "Trombone",
	[57].index = 58,
	[58].name = "Tuba",
	[58].index = 59,
	[59].name = "Muted Trumpet",
	[59].index = 60,
	[60].name = "French Horn",
	[60].index = 61,
	[61].name = "Brass Section",
	[61].index = 62,
	[62].name = "Synth Brass",
	[62].index = 63,
	[63].name = "Synth Brass",
	[63].index = 64,
	[64].name = "Soprano Sax",
	[64].index = 65,
	[65].name = "Alto Sax",
	[65].index = 66,
	[66].name = "Tenor Sax",
	[66].index = 67,
	[67].name = "Baritone Sax",
	[67].index = 68,
	[68].name = "Oboe",
	[68].index = 69,
	[69].name = "English Horn",
	[69].index = 70,
	[70].name = "Bassoon",
	[70].index = 71,
	[71].name = "Clarinet",
	[71].index = 72,
	[72].name = "Piccolo",
	[72].index = 73,
	[73].name = "Flute",
	[73].index = 74,
	[74].name = "Recorder",
	[74].index = 75,
	[75].name = "Pan Flute",
	[75].index = 76,
	[76].name = "Blown Bottle",
	[76].index = 77,
	[77].name = "Shakuhachi",
	[77].index = 78,
	[78].name = "Whistle",
	[78].index = 79,
	[79].name = "Ocarina",
	[79].index = 80,
	[80].name = "Square Lead",
	[80].index = 81,
	[81].name = "Saw Lead",
	[81].index = 82,
	[82].name = "Calliope Lead",
	[82].index = 83,
	[83].name = "Chiff Lead",
	[83].index = 84,
	[84].name = "Charang Lead",
	[84].index = 85,
	[85].name = "Voice Lead",
	[85].index = 86,
	[86].name = "Fifths Lead",
	[86].index = 87,
	[87].name = "Bass + Lead",
	[87].index = 88,
	[88].name = "New Age",
	[88].index = 89,
	[89].name = "Warm Pad",
	[89].index = 90,
	[90].name = "Polysynth",
	[90].index = 91,
	[91].name = "Choir",
	[91].index = 92,
	[92].name = "Bowed",
	[92].index = 93,
	[93].name = "Metallic",
	[93].index = 94,
	[94].name = "Halo",
	[94].index = 95,
	[95].name = "Sweep",
	[95].index = 96,
	[96].name = "Rain",
	[96].index = 97,
	[97].name = "Sound Track",
	[97].index = 98,
	[98].name = "Crystal",
	[98].index = 99,
	[99].name = "Atmosphere",
	[99].index = 100,
	[100].name = "Brightness",
	[100].index = 101,
	[101].name = "Goblins",
	[101].index = 102,
	[102].name = "Echoes",
	[102].index = 103,
	[103].name = "Sci-fi",
	[103].index = 104,
	[104].name = "Sitar",
	[104].index = 105,
	[105].name = "Banjo",
	[105].index = 106,
	[106].name = "Shamisen",
	[106].index = 107,
	[107].name = "Koto",
	[107].index = 108,
	[108].name = "Kalimba",
	[108].index = 109,
	[109].name = "Bag Pipe",
	[109].index = 110,
	[110].name = "Fiddle",
	[110].index = 111,
	[111].name = "Shanai",
	[111].index = 112,
	[112].name = "Tinkle Bell",
	[112].index = 113,
	[113].name = "Agogo",
	[113].index = 114,
	[114].name = "Pitched Percussion",
	[114].index = 115,
	[115].name = "Woodblock",
	[115].index = 116,
	[116].name = "Taiko Drum",
	[116].index = 117,
	[117].name = "Melodic Tom",
	[117].index = 118,
	[118].name = "Synth Drum",
	[118].index = 119,
	[119].name = "Reverse Cymbal",
	[119].index = 120,
	[120].name = "Guitar Fret Noise",
	[120].index = 121,
	[121].name = "Breath Noise",
	[121].index = 122,
	[122].name = "Seashore",
	[122].index = 123,
	[123].name = "Bird Tweet",
	[123].index = 124,
	[124].name = "Telephone Ring",
	[124].index = 125,
	[125].name = "Helicopter",
	[125].index = 126,
	[126].name = "Applause",
	[126].index = 127,
	[127].name = "Gunshot",
	[127].index = 128,
};

struct instrument drum_list[] = {
	[0].name = "High Q",
	[27].index = 0,
	[1].name = "Slap",
	[28].index = 1,
	[2].name = "Scratch Push",
	[29].index = 2,
	[3].name = "Scratch Pull",
	[30].index = 3,
	[4].name = "Sticks",
	[31].index = 4,
	[5].name = "Square Click",
	[32].index = 5,
	[6].name = "Metronome Click",
	[33].index = 6,
	[7].name = "Metronome Bell",
	[34].index = 7,
	[8].name = "Acoustic Bass Drum",
	[35].index = 8,
	[9].name = "Bass Drum",
	[36].index = 9,
	[10].name = "Side Stick",
	[37].index = 10,
	[11].name = "Acoustic Snare",
	[38].index = 11,
	[12].name = "Hand Clap",
	[39].index = 12,
	[13].name = "Electric Snare",
	[40].index = 13,
	[14].name = "Low Floor Tom",
	[41].index = 14,
	[15].name = "Closed Hi hat",
	[42].index = 15,
	[16].name = "High Floor Tom",
	[43].index = 16,
	[17].name = "Pedal Hi hat",
	[44].index = 17,
	[18].name = "Low Tom",
	[45].index = 18,
	[19].name = "Open Hi hat",
	[46].index = 19,
	[20].name = "Low Mid Tom",
	[47].index = 20,
	[21].name = "High Mid Tom",
	[48].index = 21,
	[22].name = "Crash Cymbal",
	[49].index = 22,
	[23].name = "High Tom",
	[50].index = 23,
	[24].name = "Ride Cymbal",
	[51].index = 24,
	[25].name = "Chinese Cymbal",
	[52].index = 25,
	[26].name = "Ride Bell",
	[53].index = 26,
	[27].name = "Tambourine",
	[54].index = 27,
	[28].name = "Splash Cymbal",
	[55].index = 28,
	[29].name = "Cowbell",
	[56].index = 29,
	[30].name = "Crash Cymbal",
	[57].index = 30,
	[31].name = "Vibra slap",
	[58].index = 31,
	[32].name = "Ride Cymbal",
	[59].index = 32,
	[33].name = "High Bongo",
	[60].index = 33,
	[34].name = "Low Bongo",
	[61].index = 34,
	[35].name = "Mute Hi Conga",
	[62].index = 35,
	[36].name = "Open Hi Conga",
	[63].index = 36,
	[37].name = "Low Conga",
	[64].index = 37,
	[38].name = "High Timbale",
	[65].index = 38,
	[39].name = "Low Timbale",
	[66].index = 39,
	[40].name = "High Agogo",
	[67].index = 40,
	[41].name = "Low Agogo",
	[68].index = 41,
	[42].name = "Cabasa",
	[69].index = 42,
	[43].name = "Maracas",
	[70].index = 43,
	[44].name = "Short Whistle",
	[71].index = 44,
	[45].name = "Long Whistle",
	[72].index = 45,
	[46].name = "Short Guiro",
	[73].index = 46,
	[47].name = "Long Guiro",
	[74].index = 47,
	[48].name = "Claves",
	[75].index = 48,
	[49].name = "Hi Wood Block",
	[76].index = 49,
	[50].name = "Low Wood Block",
	[77].index = 50,
	[51].name = "Mute Cuica",
	[78].index = 51,
	[52].name = "Open Cuica",
	[79].index = 52,
	[53].name = "Mute Triangle",
	[80].index = 53,
	[54].name = "Open Triangle",
	[81].index = 54,
	[55].name = "Shaker",
	[82].index = 55,
	[56].name = "Jingle bell",
	[83].index = 56,
	[57].name = "Bell tree",
	[84].index = 57,
	[58].name = "Castanets",
	[85].index = 58,
	[59].name = "Mute Surdo",
	[86].index = 59,
	[60].name = "Open Surdo",
	[87].index = 60,
};

int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2);
// static midi_set_bank
int8_t midi_init(void);
// midi_set_bank
// midi_set_volume
// midi_set_instrument
// midi_note_on
// midi_note_off

#endif /* MIDI_H_ */