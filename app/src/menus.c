
#include "menus.h"
#include "midi_handler.h"
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <zephyr/smf.h>
#include <lvgl.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <lvgl_input_device.h>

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

char *keyset_labels[NUM_OF_KEY_INSTRUMENTS] = {
	"Acoustic Grand Piano",
	"Bright Acoustic Piano",
	"Electric Grand Piano",
	"Honky-tonk Piano",
	"Electric Piano 1",
	"Electric Piano 2",
	"Harpsichord",
	"Clavi",
	"Celesta",
	"Glockenspiel",
	"Music Box",
	"Vibraphone",
	"Marimba",
	"Xylophone",
	"Tubular Bells",
	"Dulcimer",
	"Drawbar Organ",
	"Percussive Organ",
	"Rock Organ",
	"Church Organ",
	"Reed Organ",
	"Accordion",
	"Harmonica",
	"Tango Accordion",
	"Acoustic Guitar",
	"Acoustic Guitar",
	"Electric Guitar 1",
	"Electric Guitar 2",
	"Electric Guitar 3",
	"Overdriven Guitar",
	"Distortion Guitar",
	"Guitar Harmonics",
	"Acoustic Bass",
	"Electric Bass 1",
	"Electric Bass 2",
	"Fretless Bass",
	"Slap Bass 1",
	"Slap Bass 2",
	"Synth Bass 1",
	"Synth Bass 2",
	"Violin 1",
	"Viola",
	"Cello",
	"Contrabass",
	"Tremolo Strings",
	"Pizzicato Strings",
	"Orchestral Harp",
	"Timpani",
	"String Ensembles 1",
	"String Ensembles 2",
	"Synth Strings 1",
	"Synth Strings 2",
	"Choir Aahs",
	"Voice Oohs",
	"Synth Voice",
	"Orchestra Hit",
	"Trumpet",
	"Trombone",
	"Tuba",
	"Muted Trumpet",
	"French Horn",
	"Brass Section",
	"Synth Brass",
	"Synth Brass",
	"Soprano Sax",
	"Alto Sax",
	"Tenor Sax",
	"Baritone Sax",
	"Oboe",
	"English Horn",
	"Bassoon",
	"Clarinet",
	"Piccolo",
	"Flute",
	"Recorder",
	"Pan Flute",
	"Blown Bottle",
	"Shakuhachi",
	"Whistle",
	"Ocarina",
	"Square Lead",
	"Saw Lead",
	"Calliope Lead",
	"Chiff Lead",
	"Charang Lead",
	"Voice Lead",
	"Fifths Lead",
	"Bass + Lead",
	"New Age",
	"Warm Pad",
	"Polysynth",
	"Choir",
	"Bowed",
	"Metallic",
	"Halo",
	"Sweep",
	"Rain",
	"Sound Track",
	"Crystal",
	"Atmosphere",
	"Brightness",
	"Goblins",
	"Echoes",
	"Sci-fi",
	"Sitar",
	"Banjo",
	"Shamisen",
	"Koto",
	"Kalimba",
	"Bag Pipe",
	"Fiddle",
	"Shanai",
	"Tinkle Bell",
	"Agogo",
	"Pitched Percussion",
	"Woodblock",
	"Taiko Drum",
	"Melodic Tom",
	"Synth Drum",
	"Reverse Cymbal",
	"Guitar Fret Noise",
	"Breath Noise",
	"Seashore",
	"Bird Tweet",
	"Telephone Ring",
	"Helicopter",
	"Applause",
	"Gunshot",
};

lv_obj_t *instr_k_labels[NUM_OF_KEYSETS];
lv_obj_t *instr_k_next_btns[NUM_OF_KEYSETS];
lv_obj_t *instr_k_next_btn_labels[NUM_OF_KEYSETS];
lv_obj_t *instr_k_prev_btns[NUM_OF_KEYSETS];
lv_obj_t *instr_k_prev_btn_labels[NUM_OF_KEYSETS];

static const struct smf_state menus_states[];
struct smf_event_queue menus_thread_event_queue;
struct smf_timer menus_thread_timer;

/* button callbacks */
static void instr_k_next_btn_0(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x00,
				  .instrument = ++keysets[0].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_next_btn_1(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x01,
				  .instrument = ++keysets[1].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_next_btn_2(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x02,
				  .instrument = ++keysets[2].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_next_btn_3(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x03,
				  .instrument = ++keysets[3].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_prev_btn_0(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x00,
				  .instrument = --keysets[0].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_prev_btn_1(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x01,
				  .instrument = --keysets[1].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_prev_btn_2(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x02,
				  .instrument = --keysets[2].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

static void instr_k_prev_btn_3(lv_event_t *e)
{
	ARG_UNUSED(e);

	struct smf_event event = {.event_id = CHANGE_KEY_INSTR,
				  .instr_index = 0x03,
				  .instrument = --keysets[3].instrument,
				  .bank = MIDI_MELODY_BANK};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

/* helpful functions */
const struct device *init_display(void)
{

	const struct device *display_dev;

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		LOG_ERR("Display not ready");
		return NULL;
	}

	return display_dev;
}

/********* 	STATE_MENUS *********/
static void menus_entry(void *o)
{
	LOG_INF("menus_entry");
	smf_timer_start(&menus_thread_timer, SMF_EVENT_TIMER_EXPIRED, GRAPHICS_PERIOD_MS);
}

static void menus_run(void *o)
{
	struct menus_s_object *obj = (struct menus_s_object *)o;
	switch (obj->event.event_id) {
	case SMF_EVENT_TIMER_EXPIRED:
		smf_timer_stop(&menus_thread_timer);
		lv_task_handler();
		smf_timer_start(&menus_thread_timer, SMF_EVENT_TIMER_EXPIRED, GRAPHICS_PERIOD_MS);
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
		LOG_INF("Index: %#04x Instrument: %s", obj->event.instr_index,
			keyset_labels[keysets[obj->event.instr_index].instrument]);
		lv_label_set_text(instr_k_labels[obj->event.instr_index],
				  keyset_labels[keysets[obj->event.instr_index].instrument]);
		smf_set_handled(SMF_CTX(obj));
		break;
	case CHANGE_D_INSTR_LABEL:
		LOG_INF("instrument_menu_run received CHANGE_D_INSTR_LABEL");
		LOG_INF("Instrument: %#04x bank: %#04x, keyset index: %#04x", obj->event.instrument,
			obj->event.bank, obj->event.instr_index);
		// TODO change drumpad label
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
					 &menus_states[STATE_INSTRUMENT_MENU]),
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

	smf_timer_init(&menus_thread_timer, &menus_thread_event_queue, false);
	const struct device *display_dev = init_display();
	if (display_dev == NULL) {
		LOG_ERR("Failed to initialize display device");
	}

	/* initialize keyset display labels */
	for (uint8_t index = 0; index < NUM_OF_KEYSETS; index++) {
		instr_k_labels[index] = lv_label_create(lv_scr_act());
		lv_label_set_text(instr_k_labels[index], keyset_labels[keysets[index].instrument]);
		lv_obj_align(instr_k_labels[index], LV_ALIGN_TOP_MID, 0,
			     (INSTR_LABEL_Y_OFS + (index * INSTR_LABEL_Y_OFS)));
	}

	/* initialize next instrument buttons */

	for (uint8_t index = 0; index < NUM_OF_KEYSETS; index++) {
		instr_k_next_btns[index] = lv_btn_create(lv_scr_act());
		lv_obj_set_size(instr_k_next_btns[index], INSTR_K_BTN_WIDTH,
				INSTR_K_BTN_HEIGHT);
		lv_obj_align(instr_k_next_btns[index], LV_ALIGN_TOP_RIGHT, (0 - INSTR_K_BTN_X_OFS),
			     ((INSTR_LABEL_Y_OFS / 2) + (INSTR_LABEL_Y_OFS * index) +
			      INSTR_K_BTN_SPACING));

		instr_k_next_btn_labels[index] = lv_label_create(instr_k_next_btns[index]);
		lv_label_set_text(instr_k_next_btn_labels[index], "+");
		lv_obj_align(instr_k_next_btn_labels[index], LV_ALIGN_TOP_RIGHT, 0, 0);
	}

	lv_obj_add_event_cb(instr_k_next_btns[0], instr_k_next_btn_0, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_next_btns[1], instr_k_next_btn_1, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_next_btns[2], instr_k_next_btn_2, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_next_btns[3], instr_k_next_btn_3, LV_EVENT_CLICKED, NULL);

	/* initialize previous instrument buttons */

	for (uint8_t index = 0; index < NUM_OF_KEYSETS; index++) {
		instr_k_prev_btns[index] = lv_btn_create(lv_scr_act());
		lv_obj_set_size(instr_k_prev_btns[index], INSTR_K_BTN_WIDTH,
				INSTR_K_BTN_HEIGHT);
		lv_obj_align(instr_k_prev_btns[index], LV_ALIGN_TOP_LEFT, INSTR_K_BTN_X_OFS,
			     ((INSTR_LABEL_Y_OFS / 2) + (INSTR_LABEL_Y_OFS * index) +
			      INSTR_K_BTN_SPACING));

		instr_k_prev_btn_labels[index] = lv_label_create(instr_k_prev_btns[index]);
		lv_label_set_text(instr_k_prev_btn_labels[index], "-");
		lv_obj_align(instr_k_prev_btn_labels[index], LV_ALIGN_TOP_LEFT, 0, 0);
	}

	lv_obj_add_event_cb(instr_k_prev_btns[0], instr_k_prev_btn_0, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_prev_btns[1], instr_k_prev_btn_1, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_prev_btns[2], instr_k_prev_btn_2, LV_EVENT_CLICKED, NULL);
	lv_obj_add_event_cb(instr_k_prev_btns[3], instr_k_prev_btn_3, LV_EVENT_CLICKED, NULL);

	lv_task_handler();
	display_blanking_off(display_dev);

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
