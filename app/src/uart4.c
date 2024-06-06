#include "uart4.h"

const struct device* uart4_init_dev(void) {
    return DEVICE_DT_GET(DT_NODELABEL(uart4));
}

int8_t uart4_configure_dev(const struct device *uart, uint32_t baudrate) {
    return -1;
}

int8_t uart4_recv_str(const struct device *uart, char *str) {
    return -1;
}

int8_t uart4_send_str(const struct device *uart, char *str) {
    return -1;
}

