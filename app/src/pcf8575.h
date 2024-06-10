#pragma once

#ifndef PCF8575_H_
#define PCF8575_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/i2c.h>
#include <stdint.h>
#include <stdbool.h>

/*valid addresses*/
#define PCF_ADDR_20 (0x20)
#define PCF_ADDR_21 (0x21)
#define PCF_ADDR_22 (0x22)
#define PCF_ADDR_23 (0x23)
#define PCF_ADDR_24 (0x24)
#define PCF_ADDR_25 (0x25)
#define PCF_ADDR_26 (0x26)
#define PCF_ADDR_27 (0x27)

#define PCF_R_ADDR(addr) (((addr) << (1u)) | (0x01))
#define PCF_W_ADDR(addr) ((addr) << (1u))

int32_t i2c1_read(uint8_t *buf, uint32_t num_bytes, uint16_t addr);
int32_t pcf8575_init(void);
int32_t pcf8575_read(uint8_t address, uint16_t *port_data);

#endif /* PCF8575_H_ */