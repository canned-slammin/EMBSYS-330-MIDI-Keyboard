/*
 * Copyright (c) 2018 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 *
 * SPDX-License-Identifier: Apache-2.0
 */


#include <zephyr/kernel.h>
#include "midi_handler.h"
#include "menus.h"

int main(void)
{
	printk("EMBSYS 330 Final Project: MIDI Keyboard\r\n");
	printk("Sam Burner - June 2024\r\n");
	midi_thread_run();
	menus_thread_run();
	return 0;
}