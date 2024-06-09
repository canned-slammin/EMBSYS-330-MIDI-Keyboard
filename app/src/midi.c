#include "midi.h"

/*wrapper for platform-specific initialization implementation*/
const struct device *const dev_gpioa = DEVICE_DT_GET(DT_NODELABEL(gpioa));
int8_t midi_init(void) {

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
static int8_t midi_send_byte(uint8_t byte) {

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
int8_t midi_send_command(uint8_t cmd_byte, uint8_t data_byte1, uint8_t data_byte2) {
    
    int8_t ret = 0;

    /* error if command byte is data format */
    if (cmd_byte < MIDI_MIN_CMD_VAL) {
        return -127;
    }

    /* error if either data byte is command format */
    if ((data_byte1 >= MIDI_MIN_CMD_VAL) || (data_byte2 >= MIDI_MIN_CMD_VAL)) {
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
    if ((MIDI_SYSMSG_CMD > cmd_byte) && (cmd_byte >= MIDI_PATCHCHANGE_CMD)) {
        return 0;
    }
    else {
        return midi_send_byte(data_byte2);
    }
}
