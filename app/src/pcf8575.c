#include "pcf8575.h"

static const struct device *i2c1_dev = DEVICE_DT_GET(DT_NODELABEL(i2c1));

static int32_t i2c1_configure_dev(void) {

	uint32_t i2c1_cfg = I2C_SPEED_SET(I2C_SPEED_STANDARD) | I2C_MODE_CONTROLLER;

	if (i2c1_dev == NULL) {
		return -2;
	}

	if (!device_is_ready(i2c1_dev)) {
		return -3;
	}
	
	return i2c_configure(i2c1_dev, i2c1_cfg);

} 

int32_t i2c1_read(uint8_t *buf, uint32_t num_bytes, uint16_t addr) {
	return i2c_read(i2c1_dev, buf, num_bytes, addr);
}

int32_t pcf8575_init(void) {
	return i2c1_configure_dev();
}

int32_t pcf8575_read(uint8_t address, uint16_t *port_data) {
	
	/*error if address is out of PCF range*/
	if (PCF_ADDR_20 > address || address > PCF_ADDR_27) {
		return -127;
	}

	/*error if pointer is NULLed out*/
	if (port_data == NULL) {
		return -126;
	}

	uint8_t buffer[] = {0, 0};

	int32_t ret = i2c1_read(buffer, sizeof(uint16_t), PCF_R_ADDR(address));
	if (ret != 0) {
		return ret;
	}

	*port_data = (((uint16_t) buffer[1]) << 8) | ((uint16_t) buffer[0]);

	return 0;

}
