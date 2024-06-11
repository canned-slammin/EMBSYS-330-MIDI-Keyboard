
#include "midi_handler.h"
#include "menus.h"
#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <stdbool.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(midi_handler);

struct midi_s_object {
	struct smf_ctx ctx;
	struct smf_event event;
	uint8_t drumpad_index;
	uint8_t keyset_index;
	uint8_t bank;
	uint8_t instrument;
} midi_s_object;

enum midi_states {
	STATE_MIDI_HANDLER,
};

static const struct smf_state midi_states[];
struct smf_event_queue midi_thread_event_queue;

/********* 	STATE_MIDI_HANDLER*********/
static void midi_handler_entry(void *o)
{
	LOG_INF("midi_handler_entry");
}

static void midi_handler_run(void *o)
{
	LOG_INF("midi_handler_run");
	struct midi_s_object *obj = (struct midi_s_object *)o;
	switch (obj->event.event_id) {
	case KEYSET_UPDATE:
		LOG_INF("midi_handler received KEYSET_UPDATE");
		smf_set_handled(SMF_CTX(obj));
		break;
	case PLAY_DRUMPAD:
		LOG_INF("midi_handler received PLAY_DRUMPAD");
		smf_set_handled(SMF_CTX(obj));
		break;
	case NEXT_KEY_INSTR:
		LOG_INF("midi_handler received NEXT_KEY_INSTR");
		// TODO Send change request to Menus
		smf_set_handled(SMF_CTX(obj));
		break;
	case NEXT_DRUM_INSTR:
		LOG_INF("midi_handler received NEXT_DRUM_INSTR");
		// TODO Send change request to Menus
		smf_set_handled(SMF_CTX(obj));
		break;
	case PREV_KEY_INSTR:
		LOG_INF("midi_handler received PREV_KEY_INSTR");
		// TODO Send change request to Menus
		smf_set_handled(SMF_CTX(obj));
		break;
	case PREV_DRUM_INSTR:
		LOG_INF("midi_handler received PREV_DRUM_INSTR");
		// TODO Send change request to Menus
		smf_set_handled(SMF_CTX(obj));
		break;
	}
}

static void midi_handler_exit(void *o)
{
	LOG_INF("midi_handler_exit");
}

static const struct smf_state midi_states[] = {
	[STATE_MIDI_HANDLER] = SMF_CREATE_STATE(midi_handler_entry, midi_handler_run,
						midi_handler_exit, NULL, NULL),
};

K_THREAD_STACK_DEFINE(midi_thread_stack, MIDI_THREAD_STACK_SIZE);
#define MIDI_THREAD_HEAP_SIZE 256

K_HEAP_DEFINE(midi_thread_heap, MIDI_THREAD_HEAP_SIZE);

static struct k_thread midi_thread_data;
static k_tid_t midi_thread_tid;

void midi_thread(void *arg1, void *arg2, void *arg3)
{

	k_thread_heap_assign(&midi_thread_data, &midi_thread_heap);
	if (smf_event_initialize(&midi_thread_event_queue, MIDI_THREAD_EVENT_QUEUE_SIZE,
				 MIDI_THREAD_REMINDER_QUEUE_SIZE)) {
		LOG_ERR("Could not initialize event queue");
	}

	smf_set_initial(SMF_CTX(&midi_s_object), &midi_states[STATE_MIDI_HANDLER]);
	while (1) {
		int rc = smf_event_wait_for_event(&midi_thread_event_queue, &midi_s_object.event,
						  K_FOREVER);
		if (rc == 0) {
			int ret = smf_run_state(SMF_CTX(&midi_s_object));
			if (ret != 0) {
				LOG_ERR("Error while running midi_thread: %d", ret);
				break;
			}
		}
	}
}

void midi_thread_run(void)
{
	midi_thread_tid = k_thread_create(&midi_thread_data, midi_thread_stack,
					  K_THREAD_STACK_SIZEOF(midi_thread_stack), midi_thread,
					  NULL, NULL, NULL, MIDI_THREAD_PRIORITY, 0, K_NO_WAIT);
	k_thread_name_set(midi_thread_tid, "midi_thread");
}