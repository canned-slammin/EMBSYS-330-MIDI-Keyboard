#include "midi.h"

/*wrapper for platform-specific initialization implementation*/
const struct device *const dev_gpioa = DEVICE_DT_GET(DT_NODELABEL(gpioa));
int8_t midi_init(void)
{

	/*Initialize UART port*/
	uart4_configure_dev(MIDI_BAUDRATE);

	/*set up XRESET pin*/
	if (dev_gpioa == NULL) {
		return -1;
	}
	if (!device_is_ready(dev_gpioa)) {
		return -2;
	}
	if (gpio_pin_configure(dev_gpioa, VS1053_RST_PIN, GPIO_OUTPUT) != 0) {
		return -3;
	}

	/*clear XRESET pin*/
	if (gpio_pin_set(dev_gpioa, VS1053_RST_PIN, 0) != 0) {
		return -4;
	}

	/*hold for 10 ms*/
	k_sleep(K_MSEC(10));

	/*set XRESET pin*/
	if (gpio_pin_set(dev_gpioa, VS1053_RST_PIN, 1) != 0) {
		return -5;
	}

	/*hold for 10 ms*/
	k_sleep(K_MSEC(10));

	return 0;
}

/*Wrapper for platform-specific UART implementation*/
static int8_t midi_send_byte(uint8_t byte)
{

	return uart4_send_byte(byte);
}

/*
send the command byte followed by 1 or 2 data bytes
patch-change and channel-pressure (C0 - DF) only use one data byte
inputs:
command byte (unsigned byte)
data byte 1 (unsigned byte)
data byte 2 (unsigned byte) - set to 0x00 if not used, will be ignored for C/D instructions

outputs:
0 if command is sent
error returned is derived from midi_send_byte
*/
int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2)
{

	int8_t ret = 0;

	/* error if command byte is data format */
	if (cmd_byte < MIDI_NOTEOFF) {
		return -127;
	}

	/* error if either data byte is command format */
	if ((data_byte1 >= MIDI_NOTEOFF) || (data_byte2 >= MIDI_NOTEOFF)) {
		return -126;
	}

	ret = midi_send_byte(cmd_byte);
	if (ret != 0) {
		return ret;
	}

	ret = midi_send_byte(data_byte1);
	if (ret != 0) {
		return ret;
	}

	/* only send second data value if command is in valid 2-data-byte range */
	if ((MIDI_SYSMSG > cmd_byte) && (cmd_byte >= MIDI_PATCHCHANGE)) {
		return 0;
	} else {
		return midi_send_byte(data_byte2);
	}
}

/*
set instrument bank for given channel

inputs:
channel: 0 - 15
bank: 0x00, 0x78, or 0x79 (see midi.h for constants)

outputs:
0 if OK
*/
int8_t midi_set_bank(uint8_t channel, uint8_t bank)
{

	/* error if outside channel range*/
	if ((0 > channel) || (channel > 15)) {
		return -63;
	}

	/* error if bank invalid*/
	if (!((bank == MIDI_DEFAULT_BANK) || (bank == MIDI_DRUMS_BANK) ||
	      (bank == MIDI_MELODY_BANK))) {
		return -62;
	}

	return midi_send_command((MIDI_CTRLCHANGE | channel), MIDI_BANK_SELECT, bank);
}

/*
set instrument for given channel, selected out of given bank

inputs:
channel: 0-15
bank: 0x00, 0x78, or 0x79 (see midi.h for constants)
instrument: 1-127 for 0x00 or 0x79, 27-87 for 0x78

outputs:
0 if OK
*/
int8_t midi_set_instrument(uint8_t channel, uint8_t instrument)
{

	/* error if outside channel range*/
	if ((0 > channel) || (channel > 15)) {
		return -63;
	}

	/*error if instrument out of range*/
	if ((1 > instrument) || (instrument > 127)) {
		return -62;
	}

	return midi_send_command((MIDI_PATCHCHANGE | channel), instrument, 0x00);
}

/*
set note on or off

inputs:
channel: 0-15
note: 0-127 (see midi.h for constants)
on: 0x00 (off) or 0x01 (on)

outputs:
0 if OK
*/
int8_t midi_set_note(uint8_t channel, uint8_t note, uint8_t velocity, uint8_t on)
{

	/* error if outside channel range*/
	if ((0 > channel) || (channel > 15)) {
		return -63;
	}

	/*error if note out of range*/
	if ((0 > note) || (note > 127)) {
		return -61;
	}

    /*error if on command not 0x00 or 0x01*/
    if (!((on == 0x00) || (on == 0x01))) {
        return -60;
    }

    uint8_t command = (MIDI_NOTEOFF | (on << 4u));

    return midi_send_command((command | channel), note, velocity);
}

/*
set volume of given channel

inputs:
channel: 0-15
volume: 0-127

outputs:
0 if OK
*/
int8_t midi_set_volume(uint8_t channel, uint8_t volume)
{

	/* error if outside channel range*/
	if ((0 > channel) || (channel > 15)) {
		return -63;
	}

    return midi_send_command ((MIDI_CTRLCHANGE | channel), MIDI_CHAN_VOLUME, volume);
}
