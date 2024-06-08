/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/ztest.h>
#include <counter.h>
#include <uart4.h>
#include <midi.h>

#define CONFIG_UART4_ARD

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

#ifdef CONFIG_RXTX
ZTEST(embsys330_fp_tests, test_uart4_txrx)
{
	/*NOTE: These tests require UART4 RX/TX to be wired together*/

	uint32_t baud = 31250;
	uint8_t send_byte = 0xDB;
	uint8_t recv_byte = 0x00;
	
	/*Test creation of uart 4 device object*/
	const struct device *const dev_uart4 = uart4_init_dev();
	zassert_not_null(dev_uart4);

	/*test positive and negative cases of configure*/
	zassert_equal(-1, uart4_configure_dev(NULL, baud), "Configure function failed to detect NULL device"); 
	zassert_equal(0,  uart4_configure_dev(dev_uart4, baud), "Failed to configure UART4");

	/*test positive and negative cases of send byte*/
	zassert_equal(-1, uart4_send_byte(NULL, send_byte), "Send Byte function failed to detect NULL device"); 
	zassert_equal(0,  uart4_send_byte(dev_uart4, send_byte), "Failed to send byte");

	k_sleep(K_MSEC(100)); /*pause for message to transmit*/

	/*Test positive and negative cases of receive byte*/
	zassert_equal(-1, uart4_recv_byte(NULL, &recv_byte), "Receive Byte function failed to detect NULL device");
	zassert_equal(0, uart4_recv_byte(dev_uart4, &recv_byte), "Failed to receive byte");

	/*Check that sent byte was received*/
	zassert_equal(send_byte, recv_byte, "Sent byte not equal to received byte");

}
#else
ZTEST(embsys330_fp_tests, test_uart4_txrx)
{
	ztest_test_skip();
}
#endif

#ifdef CONFIG_ARD
ZTEST(embsys330_fp_tests, test_uart4)
{
	/*NOTE: These tests require arduino with unit test firmware*/

	uint32_t baud = 31250;
	uint8_t send_byte = 0x53;
	uint8_t recv_byte = 0x00;
	
	/*Test creation of uart 4 device object*/
	const struct device *const dev_uart4 = uart4_init_dev();
	zassert_not_null(dev_uart4);

	/*test positive and negative cases of configure*/
	zassert_equal(-1, uart4_configure_dev(NULL, baud), "Configure function failed to detect NULL device"); 
	zassert_equal(0,  uart4_configure_dev(dev_uart4, baud), "Failed to configure UART4");

	/*test positive and negative cases of send byte*/
	zassert_equal(-1, uart4_send_byte(NULL, send_byte), "Send Byte function failed to detect NULL device"); 
	zassert_equal(0,  uart4_send_byte(dev_uart4, send_byte), "Failed to send byte");

	k_sleep(K_MSEC(100)); /*pause for message to transmit*/

	/*Test positive and negative cases of receive byte*/
	zassert_equal(-1, uart4_recv_byte(NULL, &recv_byte), "Receive Byte function failed to detect NULL device");
	zassert_equal(0, uart4_recv_byte(dev_uart4, &recv_byte), "Failed to receive byte");

	/*Check that sent byte was received*/
	zassert_equal(send_byte, recv_byte, "Sent byte not equal to received byte");

}
#else
ZTEST(embsys330_fp_tests, test_uart4)
{
	uint32_t baud = 31250;

	uint8_t send_byte = 0x53;
	uint8_t recv_byte = 0x00;

	/*Test creation of uart 4 device object*/
	const struct device *const dev_uart4 = uart4_init_dev();
	zassert_not_null(dev_uart4);

	/*test positive and negative cases of configure*/
	zassert_equal(-1, uart4_configure_dev(NULL, baud), "Configure function failed to detect NULL device"); 
	zassert_equal(0,  uart4_configure_dev(dev_uart4, baud), "Failed to configure UART4");

	/*test positive and negative cases of send byte*/
	zassert_equal(-1, uart4_send_byte(NULL, send_byte), "Send Byte function failed to detect NULL device"); 
	zassert_equal(0,  uart4_send_byte(dev_uart4, send_byte), "Failed to send byte");

	k_sleep(K_MSEC(100));

	/*Test negative cases of receive byte*/
	zassert_equal(-1, uart4_recv_byte(NULL, &recv_byte), "Receive Byte function failed to detect NULL device");

}
#endif

#ifdef CONFIG_ARD
ZTEST(embsys330_fp_tests, test_midi)
{

}
#else
ZTEST(embsys330_fp_tests, test_midi)
{
	ztest_test_skip();
}
#endif
