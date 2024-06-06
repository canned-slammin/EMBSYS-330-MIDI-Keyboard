#pragma once

#ifndef UART4_H_
#define UART4_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include <stdint.h>
#include <stdbool.h>

const struct device* uart4_init_dev(void);
int8_t uart4_configure_dev(const struct device *const uart, uint32_t baudrate);
int8_t uart4_recv_byte(const struct device *const uart, uint8_t *byte);
int8_t uart4_recv_str(const struct device *const uart, char *str);
int8_t uart4_send_byte(const struct device *const uart, uint8_t byte);
int8_t uart4_send_str(const struct device *const uart, char *str);

#endif /* UART4_H_ */