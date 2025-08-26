/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/ztest.h>
#include <zephyr/kernel.h>
#include <counter.h>
#include <uart4.h>
#include <midi.h>
#include <pcf8575.h>

#define CONFIG_ARD

ZTEST_SUITE(embsys330_fp_tests, NULL, NULL, NULL, NULL, NULL);

/**
 * @brief Test Asserts
 *
 * This test verifies various assert macros provided by ztest.
 *
 */
ZTEST(embsys330_fp_tests, test_assert)
{
	zassert_true(1, "1 was false");
	zassert_false(0, "0 was true");
	zassert_is_null(NULL, "NULL was not NULL");
	zassert_not_null("foo", "\"foo\" was NULL");
	zassert_equal(1, 1, "1 was not equal to 1");
	zassert_equal_ptr(NULL, NULL, "NULL was not equal to NULL");
}

ZTEST(embsys330_fp_tests, test_counter)
{
	counter_reset();
	zassert_equal(0, counter_value());

	counter_increment();
	zassert_equal(1, counter_value());

	counter_increment();
	zassert_equal(2, counter_value());

	counter_reset();
	zassert_equal(0, counter_value());
	/* test */
}

#ifdef CONFIG_ARD
ZTEST(embsys330_fp_tests, test_uart4)
{
	/*NOTE: These tests require arduino with unit test firmware*/

	uint32_t baud = 31250;
	uint32_t timeout_ms = 10000;
	uint8_t send_byte = 0xEF;
	uint8_t recv_byte = 0x00;
	int8_t ret = 0;

	/*test positive case of configure*/
	zassert_equal(0, uart4_configure_dev(baud), "Failed to configure UART4");

	/*test positive case of send byte*/
	zassert_equal(0, uart4_send_byte(send_byte), "Failed to send byte");

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*Test positive case of receive byte*/
	zassert_equal(0, ret, "Failed to receive byte: %d", ret);

	/*Check that sent byte was received*/
	zassert_equal(send_byte, recv_byte, "Sent byte not equal to received byte");
}
#else
ZTEST(embsys330_fp_tests, test_uart4)
{
	uint32_t baud = 31250;

	uint8_t send_byte = 0xFF;

	/*test positive case of configure*/
	zassert_equal(0, uart4_configure_dev(baud), "Failed to configure UART4");

	/*test positive case of send byte*/
	zassert_equal(0, uart4_send_byte(send_byte), "Failed to send byte");
}
#endif

#ifdef CONFIG_ARD
#ifndef SKIP_MIDI
ZTEST(embsys330_fp_tests, test_midi)
{
	const uint32_t timeout_ms = 10000;
	uint8_t recv_byte = 0x00;
	int8_t ret = 0;

	const uint8_t test_cmd1[] = {0x80, 0x01, 0x02};
	const uint8_t data2_pass = 0x07;
	const uint8_t test_cmd2[] = {0xC0, 0x30};
	const uint8_t data1_pass = 0x03;

	const uint8_t bank = 0x79;
	const uint8_t channel = 0x01;

	const uint8_t instr_args[] = {0x02, 0x45};

	const uint8_t noteon_args[] = {3, 0x18, 0x0A, 1};
	const uint8_t noteoff_args[] = {4, 0x19, 0x0B, 0};

	const uint8_t set_volume_args[] = {0x05, 0x0C};

	/*test initialization process*/
	zassert_equal(0, midi_init(), "Failed to initialize MIDI system");

	/*try to send command with invalid data*/
	zassert_not_ok(midi_send_command(0x7F, 0x7F, 0x7F), "invalid byte: command");
	zassert_not_ok(midi_send_command(0x80, 0x80, 0x01), "invalid byte: data1");
	zassert_not_ok(midi_send_command(0x80, 0x01, 0x80), "invalid byte: data2");

	/*send command with three data bytes*/
	ret = midi_send_command(test_cmd1[0], test_cmd1[1], test_cmd1[2]);
	zassert_equal(0, ret, "Failed to send command: %#04X %#04X %#04X error: %d", test_cmd1[0],
		      test_cmd1[1], test_cmd1[2], ret);

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data2_pass byte: %d", ret);
	zassert_equal(data2_pass, recv_byte, "Two data MIDI command failed");

	/*send command with two data bytes*/
	ret = midi_send_command(test_cmd2[0], test_cmd2[1], 0x00);
	zassert_equal(0, ret, "Failed to send command: %#04X %#04X error: %d", test_cmd2[0],
		      test_cmd2[1], ret);

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data1_pass byte: %d", ret);
	zassert_equal(data1_pass, recv_byte, "One data MIDI command failed");

	/*test invalid data guards on set bank*/
	zassert_not_ok(midi_set_bank(16, 0x00), "Invalid bank parameter: channel");
	zassert_not_ok(midi_set_bank(0, 0x01), "Invalid bank parameter: bank");

	/*test positive case of set_bank*/
	ret = midi_set_bank(channel, bank);
	zassert_ok(ret, "Failed to set channel %d bank to %#04x error: %d", channel, bank, ret);

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data2_pass byte for set_bank: %d", ret);
	zassert_equal(data2_pass, recv_byte, "Set Bank MIDI command failed");

	/*test invalid data guards on set instrument*/
	zassert_not_ok(midi_set_instrument(16, 1), "Invalid instrument parameter: channel");
	zassert_not_ok(midi_set_instrument(0, 128), "Invalid instrument parameter: instrument");

	/*test positive case of set_instrument*/
	ret = midi_set_instrument(instr_args[0], instr_args[1]);
	zassert_ok(ret, "Failed to send set channel %d bank %#04x instrument %#04x error: %d",
		   instr_args[0], instr_args[1], ret);

	/*wait for set_instrument response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if set_bank command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data1_pass byte for set_instrument: %d", ret);
	zassert_equal(data1_pass, recv_byte, "Set Instrument MIDI command failed");

	/*test invalid data guards on set note*/
	zassert_not_ok(midi_set_note(16, 1, 1, 1), "Invalid set instrument parameter: channel");
	zassert_not_ok(midi_set_note(15, 240, 1, 1), "Invalid set instrument parameter: note");
	zassert_not_ok(midi_set_note(15, 1, 1, 2), "Invalid set instrument parameter: on");

	/* test positive case of note on */
	ret = midi_set_note(noteon_args[0], noteon_args[1], noteon_args[2], noteon_args[3]);

	zassert_ok(ret,
		   "Failed to send note on command - chan: %d note: %d velocity: %d on: %d "
		   "err: %d",
		   noteon_args[0], noteon_args[1], noteon_args[2], noteon_args[3], ret);

	/*wait for note_on response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if note_on command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data2_pass byte for note_on: %d", ret);
	zassert_equal(data2_pass, recv_byte, "Note On command failed: %#04x", recv_byte);

	/* test positive case of note off */
	ret = midi_set_note(noteoff_args[0], noteoff_args[1], noteoff_args[2], noteoff_args[3]);

	zassert_ok(ret,
		   "Failed to send note off command - chan: %d note: %d velocity: %d on: %d "
		   "err: %d",
		   noteoff_args[0], noteoff_args[1], noteoff_args[2], noteoff_args[3], ret);

	/*wait for note_off response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if note_off command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data2_pass byte for note_off: %d", ret);
	zassert_equal(data2_pass, recv_byte, "Note Off command failed: %#04x", recv_byte);

	/* test input validation on set_volume*/
	zassert_not_ok(midi_set_volume(16, 55), "Invalid set_volume parameter: channel");

	/*test positive case of set_volume*/
	ret = midi_set_volume(set_volume_args[0], set_volume_args[1]);
	zassert_ok(ret, "Failed to send set volume to %d on channel %d error: %d",
		   set_volume_args[0], set_volume_args[1], ret);

	/*wait for set_volume response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if set_bank command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive data2_pass byte for set_volume: %d", ret);
	zassert_equal(data2_pass, recv_byte, "Set Volume MIDI command failed");
}
#else
ZTEST(embsys330_fp_tests, test_midi)
{
	ztest_test_skip();
}
#endif
#endif

ZTEST(embsys330_fp_tests, test_iox)
{
	const uint32_t timeout_ms = 5000;
	const uint8_t num_iox = 4;
	const uint16_t low_val = 0x0000;
	const uint16_t high_val = 0xFFFF;
	const uint16_t beef = 0xBEEF;

	const uint8_t low_cmd = 0x7A;
	const uint8_t high_cmd = 0x61;
	const uint8_t beef_cmd = 0x62;

	uint32_t baud = 31250;

	uint16_t data = 0;
	uint8_t recv_byte = 0x00;

	zassert_equal(0, uart4_configure_dev(baud), "Failed to configure UART4");

	/* test IO expander initialization */
	int32_t ret = pcf8575_init();
	zassert_ok(ret, "Failed to init I2C1 bus: %d", ret);

	/* test input validation on read function*/
	zassert_not_ok(pcf8575_read(0x28, &data), "Invalid read parameter: address");
	zassert_not_ok(pcf8575_read(PCF_ADDR_20, NULL), "Invalid read parameter: NULL pointer");

	/*send command to turn all inputs off*/
	zassert_equal(0, uart4_send_byte(low_cmd), "Failed to send byte");

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if low command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive low_cmd byte for low_cmd: %d", ret);
	zassert_equal(low_cmd, recv_byte, "Low command failed: %#04x", recv_byte);

	/* read all inputs low */
	for (uint8_t index = 0; index < num_iox; index++) {
		/*clear data for each run*/
		data = 0;
		uint8_t addr = index + 0x20;
		ret = pcf8575_read(addr, &data);
		zassert_ok(ret, "Error during iox read low at addr %#04x: %d", addr, ret);
		zassert_equal(low_val, data,
			      "Incorrect value read at addr %#04x: %#06x Should be: %#06x", addr,
			      data, low_val);
	}

	/*send command to turn all inputs on*/
	zassert_equal(0, uart4_send_byte(high_cmd), "Failed to send high cmd byte");

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if high command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive high_cmd byte for high_cmd: %d", ret);
	zassert_equal(high_cmd, recv_byte, "High command failed: %#04x", recv_byte);

	/* read all inputs high */
	for (uint8_t index = 0; index < num_iox; index++) {
		/*clear data for each run*/
		data = 0;
		uint8_t addr = index + 0x20;
		ret = pcf8575_read(addr, &data);
		zassert_ok(ret, "Error during iox read high at addr %#04x: %d", addr, ret);
		zassert_equal(high_val, data,
			      "Incorrect value read at addr %#04x: %#06x Should be: %#06x", data,
			      high_val);
	}

	/*send command to beef*/
	zassert_equal(0, uart4_send_byte(beef_cmd), "Failed to send beef cmd byte");

	/*wait for response*/
	for (int delay = 0; delay < timeout_ms; delay++) {
		ret = uart4_recv_byte(&recv_byte);
		if (ret != 0) {
			k_sleep(K_MSEC(1));
		} else {
			break;
		}
	}

	/*check if beef command was received successfully by test arduino*/
	zassert_equal(0, ret, "Failed to receive beef_cmd byte for beef_cmd: %d", ret);
	zassert_equal(beef_cmd, recv_byte, "didn't beef: %#04x", recv_byte);

	/* read 'em and beef */
	for (uint8_t index = 0; index < num_iox; index++) {
		/*clear data for each run*/
		data = 0;
		uint8_t addr = index + 0x20;
		ret = pcf8575_read(addr, &data);
		zassert_ok(ret, "Error during iox read beef at addr %#04x: %d", addr, ret);
		zassert_equal(beef, data,
			      "Incorrect value read at addr %#04x: %#06x Should be: %#06x", addr,
			      data, beef);
	}
}