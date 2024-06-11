
#include "midi_handler.h"
#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <stdbool.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(midi_handler);

void midi_thread_run(void)
{
	midi_thread_tid = k_thread_create(&midi_thread_data, midi_thread_stack,
					  K_THREAD_STACK_SIZEOF(traffic_thread_stack), midi_thread,
					  NULL, NULL, NULL, MIDI_THREAD_PRIORITY, 0, K_NO_WAIT);
    k_thread_name_set(midi_thread_tid, "midi_thread");
}