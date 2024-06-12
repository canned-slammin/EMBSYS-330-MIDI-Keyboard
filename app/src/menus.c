
#include "menus.h"
#include "midi_handler.h"
#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <stdbool.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(menus);

struct menus_s_object {
	struct smf_ctx ctx;
	struct smf_event event;
} menus_s_object;

enum menus_states {
	STATE_MENUS,
	STATE_DRUMPAD_MENU,
	STATE_INSTRUMENT_MENU,
};

static const struct smf_state menus_states[];
struct smf_event_queue menus_thread_event_queue;

/********* 	STATE_MENUS *********/
static void menus_entry(void *o)
{
	LOG_INF("menus_entry");
}

static void menus_run(void *o)
{
	LOG_INF("menus_run");
	struct menus_s_object *obj = (struct menus_s_object *)o;
	switch (obj->event.event_id) {
    case SMF_EVENT_TIMER_EXPIRED:
        LOG_INF("menus_run received SMF_EVENT_TIMER_EXPIRED");
        smf_set_handled(SMF_CTX(obj));
    }
}

static void menus_exit(void *o)
{
	LOG_INF("menus_exit");
}

/********* 	STATE_DRUMPAD_MENU *********/
static void drumpad_menu_entry(void *o)
{
	LOG_INF("drumpad_menu_entry");
}

static void drumpad_menu_run(void *o)
{
	LOG_INF("drumpad_menu_run");
	struct menus_s_object *obj = (struct menus_s_object *)o;
	switch (obj->event.event_id) {
    case MENU_NEXT:
        LOG_INF("drumpad_menu_run received MENU_NEXT");
        smf_set_state(SMF_CTX(obj), &menus_states[STATE_INSTRUMENT_MENU]);
        break;
    case MENU_PREV:
        LOG_INF("drumpad_menu_run received MENU_PREV");
        smf_set_state(SMF_CTX(obj), &menus_states[STATE_INSTRUMENT_MENU]);
        break;
    }
}

static void drumpad_menu_exit(void *o)
{
	LOG_INF("drumpad_menu_exit");
}

/********* 	STATE_INSTRUMENT_MENU *********/
static void instrument_menu_entry(void *o)
{
	LOG_INF("instrument_menu_entry");
}

static void instrument_menu_run(void *o)
{
	LOG_INF("instrument_menu_run");
	struct menus_s_object *obj = (struct menus_s_object *)o;
	switch (obj->event.event_id) {
    case MENU_NEXT:
        LOG_INF("instrument_menu_run received MENU_NEXT");
        smf_set_state(SMF_CTX(obj), &menus_states[STATE_DRUMPAD_MENU]);
        break;
    case MENU_PREV:
        LOG_INF("instrument_menu_run received MENU_PREV");
        smf_set_state(SMF_CTX(obj), &menus_states[STATE_DRUMPAD_MENU]);
        break;
    case CHANGE_K_INSTR_LABEL:
        LOG_INF("instrument_menu_run received CHANGE_K_INSTR_LABEL");
		LOG_INF("Instrument: %#04x bank: %#04x, keyset index: %#04x", obj->event.bank,
			obj->event.instr_index, obj->event.instrument);
        smf_set_handled(SMF_CTX(obj));
        break;
    case CHANGE_D_INSTR_LABEL:
        LOG_INF("instrument_menu_run received CHANGE_D_INSTR_LABEL");
		LOG_INF("Instrument: %#04x bank: %#04x, drumpad index: %#04x", obj->event.bank,
			obj->event.instr_index, obj->event.instrument);
        smf_set_handled(SMF_CTX(obj));
        break;
    }
}

static void instrument_menu_exit(void *o)
{
	LOG_INF("instrument_menu_exit");
}

static const struct smf_state menus_states[] = {
	[STATE_MENUS] = SMF_CREATE_STATE(menus_entry, menus_run, menus_exit, NULL,
					 &menus_states[STATE_DRUMPAD_MENU]),
	[STATE_DRUMPAD_MENU] =
		SMF_CREATE_STATE(drumpad_menu_entry, drumpad_menu_run, drumpad_menu_exit,
				 &menus_states[STATE_MENUS], NULL),
	[STATE_INSTRUMENT_MENU] =
		SMF_CREATE_STATE(instrument_menu_entry, instrument_menu_run, instrument_menu_exit,
				 &menus_states[STATE_MENUS], NULL),
};

K_THREAD_STACK_DEFINE(menus_thread_stack, MENUS_THREAD_STACK_SIZE);
#define MENUS_THREAD_HEAP_SIZE 256

K_HEAP_DEFINE(menus_thread_heap, MENUS_THREAD_HEAP_SIZE);

static struct k_thread menus_thread_data;
static k_tid_t menus_thread_tid;

void menus_thread(void *arg1, void *arg2, void *arg3)
{

	k_thread_heap_assign(&menus_thread_data, &menus_thread_heap);
	if (smf_event_initialize(&menus_thread_event_queue, MENUS_THREAD_EVENT_QUEUE_SIZE,
				 MENUS_THREAD_REMINDER_QUEUE_SIZE)) {
		LOG_ERR("Could not initialize event queue");
	}

	smf_set_initial(SMF_CTX(&menus_s_object), &menus_states[STATE_MENUS]);
	while (1) {
		int rc = smf_event_wait_for_event(&menus_thread_event_queue, &menus_s_object.event,
						  K_FOREVER);
		if (rc == 0) {
			int ret = smf_run_state(SMF_CTX(&menus_s_object));
			if (ret != 0) {
				LOG_ERR("Error while running menus_thread: %d", ret);
				break;
			}
		}
	}
}

void menus_thread_run(void)
{
	menus_thread_tid = k_thread_create(&menus_thread_data, menus_thread_stack,
					  K_THREAD_STACK_SIZEOF(menus_thread_stack), menus_thread,
					  NULL, NULL, NULL, MIDI_THREAD_PRIORITY, 0, K_NO_WAIT);
	k_thread_name_set(menus_thread_tid, "menus_thread");
}