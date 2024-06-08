#include "midi.h"

/*wrapper for platform-specific initialization implementation*/
const struct device *const dev_gpioa = DEVICE_DT_GET(DT_NODELABEL(gpioa));
int8_t midi_init(void) {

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
