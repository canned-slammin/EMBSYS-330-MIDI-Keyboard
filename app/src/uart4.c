#include "uart4.h"

static const struct device *uart4_dev = DEVICE_DT_GET(DT_NODELABEL(uart4));

int8_t uart4_configure_dev(uint32_t baudrate) {
    
    if (uart4_dev == NULL)
	{
		return -1;
	}

	if (!device_is_ready(uart4_dev))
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

    return uart_configure(uart4_dev, &uart4_cfg);

}

int8_t uart4_recv_byte(uint8_t *byte) {
    if (uart4_dev == NULL)
	{
		return -1;
	}

	return uart_poll_in(uart4_dev, byte);
	
}

int8_t uart4_send_byte(uint8_t byte) {
    if (uart4_dev == NULL)
	{
		return -1;
	}

	uart_poll_out(uart4_dev, byte);

	return 0;
}
