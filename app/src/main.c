/*
 * Copyright (c) 2018 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <lvgl.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <lvgl_input_device.h>

#include "counter.h"
#include "uart4.h"
#include "pcf8575.h"

#define LOG_LEVEL CONFIG_LOG_MAX_LEVEL
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(app);

#ifdef CONFIG_GPIO
static struct gpio_dt_spec button_gpio = GPIO_DT_SPEC_GET_OR(
	DT_ALIAS(sw0), gpios, {0});
static struct gpio_callback button_callback;

/*I2C1 START*/

static const struct device *i2c1_test_dev = DEVICE_DT_GET(DT_NODELABEL(i2c1));
uint32_t i2c1_test_cfg = I2C_SPEED_SET(I2C_SPEED_FAST) | I2C_MODE_CONTROLLER;

/*I2C1 END*/

/* UART4 START */
/* UART4 functions */

void send_str(const struct device *uart, char *str)
{
	int msg_len = strlen(str);

	for (int i = 0; i < msg_len; i++) {
		uart_poll_out(uart, str[i]);
	}

	LOG_DBG("Device %s sent: \"%s\"\n", uart->name, str);
}

/* UART4 END*/

static void button_isr_callback(const struct device *port,
								struct gpio_callback *cb,
								uint32_t pins)
{
	ARG_UNUSED(port);
	ARG_UNUSED(cb);
	ARG_UNUSED(pins);

	counter_reset();
}
#endif /* CONFIG_GPIO */

static void lv_btn_click_callback(lv_event_t *e)
{
	ARG_UNUSED(e);

	counter_reset();
}

int main(void)
{
	char count_str[11] = {0};
	const struct device *display_dev;
	lv_obj_t *hello_world_label;
	lv_obj_t *count_label;

	/*I2C1 START*/

	if (i2c1_test_dev == NULL) {
		LOG_ERR("I2C1 device is NULL");
	}

	if (!device_is_ready(i2c1_test_dev)) {
		LOG_ERR("I2C1 device not ready");
	}

	/*I2C1 END*/

	/* UART4 START */
	/* get UART4 object for MIDI control */
	int ret = 0;
	char send_buf[64];
	const struct device *const dev_uart4 = DEVICE_DT_GET(DT_NODELABEL(uart4));
	struct uart_config uart4_cfg = {
		.baudrate = 31250,
		.parity = UART_CFG_PARITY_NONE,
		.stop_bits = UART_CFG_STOP_BITS_1,
		.flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
		.data_bits = UART_CFG_DATA_BITS_8,
	};

	if (dev_uart4 == NULL)
	{
		LOG_ERR("UART4 device is NULL");
	}

	if (!device_is_ready(dev_uart4))
	{
		LOG_ERR("UART4 device not ready");
	}
	else
	{
		LOG_DBG("Device ready: %s", dev_uart4->name);
	}

	/* Configure UART4 */
	ret = uart_configure(dev_uart4, &uart4_cfg);
	if (ret) {
		LOG_ERR("Could not configure device %s: %d", dev_uart4->name, ret);
	}
	else {
		LOG_DBG("Configured device: %s", dev_uart4->name);
		LOG_DBG("Baudrate: %d", uart4_cfg.baudrate);
		LOG_DBG("Parity: %d", uart4_cfg.parity);
		LOG_DBG("Stop Bits: %d", uart4_cfg.stop_bits);
		LOG_DBG("Flow Control: %d", uart4_cfg.flow_ctrl);
		LOG_DBG("Data Bits: %d", uart4_cfg.data_bits);
	}

	/* Send message over UART4 */

	LOG_DBG("Sending message from UART4 (dev: %s)", dev_uart4->name);
	snprintf(send_buf, 64, "Hello from UART4 (dev: %s)", dev_uart4->name);
	send_str(dev_uart4, send_buf);
	k_sleep(K_MSEC(100));
	LOG_DBG("Sent message from UART4 (dev: %s)", dev_uart4->name);

	/*UART4 END*/

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev))
	{
		LOG_ERR("Device not ready, aborting test");
		return 0;
	}

#ifdef CONFIG_GPIO
	if (gpio_is_ready_dt(&button_gpio))
	{
		int err;

		err = gpio_pin_configure_dt(&button_gpio, GPIO_INPUT);
		if (err)
		{
			LOG_ERR("failed to configure button gpio: %d", err);
			return 0;
		}

		gpio_init_callback(&button_callback, button_isr_callback,
						   BIT(button_gpio.pin));

		err = gpio_add_callback(button_gpio.port, &button_callback);
		if (err)
		{
			LOG_ERR("failed to add button callback: %d", err);
			return 0;
		}

		err = gpio_pin_interrupt_configure_dt(&button_gpio,
											  GPIO_INT_EDGE_TO_ACTIVE);
		if (err)
		{
			LOG_ERR("failed to enable button callback: %d", err);
			return 0;
		}
	}
#endif /* CONFIG_GPIO */

	if (IS_ENABLED(CONFIG_LV_Z_POINTER_KSCAN) || IS_ENABLED(CONFIG_LV_Z_POINTER_INPUT))
	{
		lv_obj_t *hello_world_button;

		hello_world_button = lv_btn_create(lv_scr_act());
		lv_obj_align(hello_world_button, LV_ALIGN_CENTER, 0, -15);
		lv_obj_add_event_cb(hello_world_button, lv_btn_click_callback, LV_EVENT_CLICKED,
							NULL);
		hello_world_label = lv_label_create(hello_world_button);
	}
	else
	{
		hello_world_label = lv_label_create(lv_scr_act());
	}

	lv_label_set_text(hello_world_label, "Hello world!");
	lv_obj_align(hello_world_label, LV_ALIGN_CENTER, 0, 0);

	count_label = lv_label_create(lv_scr_act());
	lv_obj_align(count_label, LV_ALIGN_BOTTOM_MID, 0, 0);

	lv_task_handler();
	display_blanking_off(display_dev);

	while (1)
	{
		if ((counter_value() % 100) == 0U)
		{
			sprintf(count_str, "%d", counter_value() / 100U);
			lv_label_set_text(count_label, count_str);
		}
		counter_increment();
		lv_task_handler();
		k_sleep(K_MSEC(10));
	}
}
