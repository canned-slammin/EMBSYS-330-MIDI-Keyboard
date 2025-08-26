#pragma once

#ifndef UART4_H_
#define UART4_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include <stdint.h>
#include <stdbool.h>

int8_t uart4_configure_dev(uint32_t baudrate);
int8_t uart4_recv_byte(uint8_t *byte);
int8_t uart4_send_byte(uint8_t byte);

#endif /* UART4_H_ */