#include "uart4.h"

/*static construction of uart port to allow for easier wrapping in higher level drivers*/
static const struct device *uart4_dev = DEVICE_DT_GET(DT_NODELABEL(uart4));

/*
set up port with specified baudrate
no support for parity, flow control, stop bits other than 1 and data bits other than 8
inputs: baudrate (unsigned 32 bit integer)
outputs: 
0 for no errors
-1 for NULL UART device object
-2 for UART port not ready
*/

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

/*
receive a single byte
input: byte (pointer to unsigned 8 bit integer)
outputs:
0 for no errors
-1 for NULL UART device object
all other errors follow uart_poll_in zephyr specification
*/
int8_t uart4_recv_byte(uint8_t *byte) {
    if (uart4_dev == NULL)
	{
		return -69;
	}

	return uart_poll_in(uart4_dev, byte);
	
}

/*
send a single byte
input: byte (unsigned 8 bit integer)
outputs:
0 for no errors
-1 for NULL UART device object
*/
int8_t uart4_send_byte(uint8_t byte) {
    if (uart4_dev == NULL)
	{
		return -69;
	}

	uart_poll_out(uart4_dev, byte);

	return 0;
}
