#include "pcf8575.h"

int32_t i2c_configure_dev(const struct device *i2c1_dev) {

	uint32_t i2c1_cfg = I2C_SPEED_SET(I2C_SPEED_FAST) | I2C_MODE_CONTROLLER;

	if (i2c1_dev == NULL) {
		return -2;
	}

	if (!device_is_ready(i2c1_dev)) {
		return -3;
	}
	
	return i2c_configure(i2c1_dev, i2c1_cfg);

} 

int32_t i2c_recv_byte(uint8_t *byte) {
	return -1;
}

int32_t i2c_send_byte(uint8_t byte) {
	return -1;
}

int32_t pcf8575_init(void) {
	return -1;
	//return i2c_configure_dev();
}

int32_t pcf8575_read(uint8_t address, uint16_t *port_data) {
	return -1;
}
