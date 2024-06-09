#pragma once

#ifndef PCF8575_H_
#define PCF8575_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/i2c.h>
#include <stdint.h>
#include <stdbool.h>

int32_t i2c_configure_dev(const struct device *i2c1_dev); // TODO this should be static
int32_t i2c_recv_byte(uint8_t *byte); // TODO this should be static
int32_t i2c_send_byte(uint8_t byte); // TODO this should be static
int32_t pcf8575_init(void);
int32_t pcf8575_read(uint8_t address, uint16_t *port_data);

#endif /* PCF8575_H_ */