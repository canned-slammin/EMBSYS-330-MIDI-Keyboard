#include "uart4.h"

const struct device *uart4_init_dev(void) {
    return DEVICE_DT_GET(DT_NODELABEL(uart4));
}

int8_t uart4_configure_dev(const struct device *const uart, uint32_t baudrate) {
    
    if (uart == NULL)
	{
		return -1;
	}

	if (!device_is_ready(uart))
	{
		return -2;
	}

	struct uart_config uart4_cfg = {
		.baudrate = (int)baudrate,
		.parity = UART_CFG_PARITY_NONE,
		.stop_bits = UART_CFG_STOP_BITS_1,
		.flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
		.data_bits = UART_CFG_DATA_BITS_8,
	};

    return uart_configure(uart, &uart4_cfg);

}

int8_t uart4_recv_byte(const struct device *const uart, uint8_t *byte) {
    if (uart == NULL)
	{
		return -1;
	}

	return uart_poll_in(uart, byte);
	
}

int8_t uart4_recv_buf(const struct device *const uart, char *str) {
    return -1;
}

int8_t uart4_send_byte(const struct device *const uart, uint8_t byte) {
    if (uart == NULL)
	{
		return -1;
	}

	uart_poll_out(uart, byte);

	return 0;
}

int8_t uart4_send_buf(const struct device *const uart, char *str) {
    return -1;
}

