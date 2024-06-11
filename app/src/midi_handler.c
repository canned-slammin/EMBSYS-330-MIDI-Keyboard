
#include "midi_handler.h"
#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <stdbool.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(midi_handler);

K_THREAD_STACK_DEFINE(midi_thread_stack, MIDI_THREAD_STACK_SIZE);
#define MIDI_THREAD_HEAP_SIZE 256

K_HEAP_DEFINE(midi_thread_heap, MIDI_THREAD_HEAP_SIZE);

static struct k_thread midi_thread_data;
static k_tid_t midi_thread_tid;

void midi_thread(void *arg1, void *arg2, void *arg3) {

	k_thread_heap_assign(&midi_thread_data, &midi_thread_heap);

	LOG_INF("MIDI thread started");

}

void midi_thread_run(void)
{
	midi_thread_tid = k_thread_create(&midi_thread_data, midi_thread_stack,
					  K_THREAD_STACK_SIZEOF(midi_thread_stack), midi_thread,
					  NULL, NULL, NULL, MIDI_THREAD_PRIORITY, 0, K_NO_WAIT);
    k_thread_name_set(midi_thread_tid, "midi_thread");
}