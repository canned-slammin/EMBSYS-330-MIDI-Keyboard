
#include "midi_handler.h"
#include "menus.h"
#include <zephyr/kernel.h>
#include <zephyr/smf.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/gpio.h>
#include <stdbool.h>
#include "midi.h"
#include "pcf8575.h"

LOG_MODULE_REGISTER(midi_handler);

struct midi_s_object {
	struct smf_ctx ctx;
	struct smf_event event;
} midi_s_object;

enum midi_states {
	STATE_MIDI_HANDLER,
};

/*TODO verify against actual keyboard*/
uint8_t keyset_notes[4][16] = {
	{20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35},
	{35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50},
	{51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66},
	{67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82},
};

/*keyset interrupt callback declarations*/
const struct device *const dev_gpioc = DEVICE_DT_GET(DT_NODELABEL(gpioc));
static struct gpio_callback keyset_0_interrupt; // TODO can these be in an array?
static struct gpio_callback keyset_1_interrupt;
static struct gpio_callback keyset_2_interrupt;
static struct gpio_callback keyset_3_interrupt;

/* forward declarations */
static const struct smf_state midi_states[];
Keyset keysets[NUM_OF_KEYSETS];
Drumpad drumpads[NUM_OF_DRUMPADS];

/* declare event queue */
struct smf_event_queue midi_thread_event_queue;

/*keyset interrupt callbacks*/
void keyset_0_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
	struct smf_event event = {.event_id = KEYSET_UPDATE, .instr_index = 0x00};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

void keyset_1_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
	struct smf_event event = {.event_id = KEYSET_UPDATE, .instr_index = 0x01};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

void keyset_2_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
	struct smf_event event = {.event_id = KEYSET_UPDATE, .instr_index = 0x02};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}

void keyset_3_callback(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
	struct smf_event event = {.event_id = KEYSET_UPDATE, .instr_index = 0x03};
	smf_event_post_reminder(&midi_thread_event_queue, &event);
}


/* helpful functions */
int gpio_init_interrupts(void)
{

	if (dev_gpioc == NULL) {
		LOG_ERR("GPIOC device is NULL");
		return -1;
	}
	if (!device_is_ready(dev_gpioc)) {
		LOG_ERR("GPIOC device not ready");
		return -2;
	}

	/* register keyset 0 callback*/
	int err = gpio_pin_configure(dev_gpioc, GPIO_EXTI5_PIN, GPIO_INPUT);
	if (err) {
		LOG_ERR("Failed to configure PC5 as an input: %d", err);
		return err;
	}
	err = gpio_pin_interrupt_configure(dev_gpioc, GPIO_EXTI5_PIN, GPIO_INT_EDGE_TO_INACTIVE);
	if (err) {
		LOG_ERR("Failed to configure interrupt on PC5: %d", err);
		return err;
	}
	gpio_init_callback(&keyset_0_interrupt, keyset_0_callback, BIT(GPIO_EXTI5_PIN));
	gpio_add_callback(dev_gpioc, &keyset_0_interrupt);

	/* register keyset 1 callback*/
	err = gpio_pin_configure(dev_gpioc, GPIO_EXTI4_PIN, GPIO_INPUT);
	if (err) {
		LOG_ERR("Failed to configure PC4 as an input: %d", err);
		return err;
	}
	err = gpio_pin_interrupt_configure(dev_gpioc, GPIO_EXTI4_PIN, GPIO_INT_EDGE_TO_INACTIVE);
	if (err) {
		LOG_ERR("Failed to configure interrupt on PC4: %d", err);
		return err;
	}
	gpio_init_callback(&keyset_1_interrupt, keyset_1_callback, BIT(GPIO_EXTI4_PIN));
	gpio_add_callback(dev_gpioc, &keyset_1_interrupt);

	/* register keyset 2 callback*/
	err = gpio_pin_configure(dev_gpioc, GPIO_EXTI3_PIN, GPIO_INPUT);
	if (err) {
		LOG_ERR("Failed to configure PC3 as an input: %d", err);
		return err;
	}
	err = gpio_pin_interrupt_configure(dev_gpioc, GPIO_EXTI3_PIN, GPIO_INT_EDGE_TO_INACTIVE);
	if (err) {
		LOG_ERR("Failed to configure interrupt on PC3: %d", err);
		return err;
	}
	gpio_init_callback(&keyset_2_interrupt, keyset_2_callback, BIT(GPIO_EXTI3_PIN));
	gpio_add_callback(dev_gpioc, &keyset_2_interrupt);

	/* register keyset 3 callback*/
	err = gpio_pin_configure(dev_gpioc, GPIO_EXTI2_PIN, GPIO_INPUT);
	if (err) {
		LOG_ERR("Failed to configure PC2 as an input: %d", err);
		return err;
	}
	err = gpio_pin_interrupt_configure(dev_gpioc, GPIO_EXTI2_PIN, GPIO_INT_EDGE_TO_INACTIVE);
	if (err) {
		LOG_ERR("Failed to configure interrupt on PC2: %d", err);
		return err;
	}
	gpio_init_callback(&keyset_3_interrupt, keyset_3_callback, BIT(GPIO_EXTI2_PIN));
	gpio_add_callback(dev_gpioc, &keyset_3_interrupt);

	return 0;
}

int8_t keyset_init_to_default(struct Keyset *keyset, uint8_t iox_addr, uint8_t channel,
			      uint8_t notes[])
{

	int8_t ret = 0;

	keyset->bank = MIDI_MELODY_BANK;
	keyset->channel = channel;
	keyset->instrument = DEFAULT_MIDI_INSTRUMENT;
	keyset->iox_addr = iox_addr;
	keyset->key_states = 0x0000;
	keyset->velocity = DEFAULT_MIDI_VELOCITY;
	keyset->volume = DEFAULT_MIDI_VOLUME;

	for (uint8_t index = 0; index < NUM_OF_KEYSET_NOTES; index++) {
		keyset->notes[index] = notes[index];
	}

	ret = midi_set_bank(keyset->channel, keyset->bank);
	if (ret) {
		return ret;
	}

	ret = midi_set_instrument(keyset->channel, keyset->instrument);
	if (ret) {
		return ret;
	}

	ret = midi_set_volume(keyset->channel, keyset->volume);
	if (ret) {
		return ret;
	}

	return 0;
}

int8_t send_instr_change(struct midi_s_object *obj, enum menus_events event_id,
			 struct smf_event_queue *event_queue)
{
	LOG_INF("Instrument: %#04x bank: %#04x, keyset index: %#04x", obj->event.bank,
		obj->event.instr_index, obj->event.instrument);
	struct smf_event event = {.event_id = event_id,
				  .bank = obj->event.bank,
				  .instr_index = obj->event.instr_index,
				  .instrument = obj->event.instrument};
	return smf_event_post_external_event(event_queue, &event);
}

int8_t update_keyset(struct Keyset *keyset)
{

	/*get current key status bitfield*/
	uint16_t key_data = 0;
	int32_t err = pcf8575_read(keyset->iox_addr, &key_data);
	if (err) {
		return err;
	}

	/*create bitfield comparison of new states and previous states*/
	uint16_t update = key_data ^ keyset->key_states;

	LOG_INF("Read key states: %#06x", key_data);
	LOG_INF("Prev key states: %#06x", keyset->key_states);
	LOG_INF("Bits to update:  %#06x", update);

	/*if there was a change in state, send MIDI command to turn on/off corresponding note*/
	for (int index = 0; index < NUM_OF_KEYSET_NOTES; index++) {
		uint16_t update_bit = update & BIT(index);
		uint16_t on_bit = (key_data & BIT(index)) >> index;
		if (update_bit) {
			midi_set_note(keyset->channel, keyset->notes[index], keyset->velocity,
				      on_bit);
		}
	}

	/*update states*/
	keyset->key_states = key_data;

	return 0;
}

/********* 	STATE_MIDI_HANDLER*********/
static void midi_handler_entry(void *o)
{
	LOG_INF("midi_handler_entry");
}

static void midi_handler_run(void *o)
{
	LOG_INF("midi_handler_run");
	struct midi_s_object *obj = (struct midi_s_object *)o;
	int ret = 0;
	switch (obj->event.event_id) {
	case KEYSET_UPDATE:
		LOG_INF("midi_handler received KEYSET_UPDATE addr: %#04x",
			keysets[obj->event.instr_index].iox_addr);
		ret = update_keyset(&keysets[obj->event.instr_index]);
		if (ret) {
			LOG_ERR("Error updating keyset index: %d addr: %#04x err: %d",
				obj->event.instr_index, keysets[obj->event.instr_index].iox_addr,
				ret);
		}
		smf_set_handled(SMF_CTX(obj));
		break;
	case PLAY_DRUMPAD:
		LOG_INF("midi_handler received PLAY_DRUMPAD");
		/*TODO send play note command to correspondng drumpad*/
		smf_set_handled(SMF_CTX(obj));
		break;
	case NEXT_KEY_INSTR: // TODO update to Change Instr
		LOG_INF("midi_handler received NEXT_KEY_INSTR");
		ret = send_instr_change(obj, CHANGE_K_INSTR_LABEL, &menus_thread_event_queue);
		if (ret) {
			LOG_ERR("NEXT_KEY_INSTR failed to send CHANGE_K_INSTR_LABEL: %d", ret);
		}
		smf_set_handled(SMF_CTX(obj));
		break;
	case NEXT_DRUM_INSTR: // TODO update to Change Instr
		LOG_INF("midi_handler received NEXT_DRUM_INSTR");
		ret = send_instr_change(obj, CHANGE_D_INSTR_LABEL, &menus_thread_event_queue);
		if (ret) {
			LOG_ERR("NEXT_DRUM_INSTR failed to send CHANGE_D_INSTR_LABEL: %d", ret);
		}
		smf_set_handled(SMF_CTX(obj));
		break;
	case PREV_KEY_INSTR: // TODO update to Change Instr
		LOG_INF("midi_handler received PREV_KEY_INSTR");
		ret = send_instr_change(obj, CHANGE_K_INSTR_LABEL, &menus_thread_event_queue);
		if (ret) {
			LOG_ERR("PREV_KEY_INSTR failed to send CHANGE_K_INSTR_LABEL: %d", ret);
		}
		smf_set_handled(SMF_CTX(obj));
		break;
	case PREV_DRUM_INSTR: // TODO update to Change Instr
		LOG_INF("midi_handler received PREV_DRUM_INSTR");
		ret = send_instr_change(obj, CHANGE_D_INSTR_LABEL, &menus_thread_event_queue);
		if (ret) {
			LOG_ERR("PREV_DRUM_INSTR failed to send CHANGE_D_INSTR_LABEL: %d", ret);
		}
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

	int err = pcf8575_init();
	if (err) {
		LOG_ERR("Failed to initialize IO Expanders: %d", err);
	}
	err = uart4_configure_dev(MIDI_BAUDRATE);
	if (err) {
		LOG_ERR("Failed to configure UART4 port: %d", err);
	}

	/* initialize GPIO interrupts */
	if (gpio_init_interrupts()) {
		LOG_ERR("Failed to initialize GPIO interrupts");
	} else {
		LOG_INF("GPIO interrupts initialized");
	}

	/* initialize keyset structures */
	for (uint8_t index = 0; index < NUM_OF_KEYSETS; index++) {
		err = keyset_init_to_default(&keysets[index], (PCF_ADDR_20 + index), index,
					     keyset_notes[index]);
		if (err) {
			LOG_ERR("Error while initializing keyset index %d: %d", index, err);
		} else {
			LOG_INF("Configured keyset %d to iox %#04x", index,
				keysets[index].iox_addr);
		}
	}

	/*TODO this is a bodge*/
	for (uint8_t index = 0; index < NUM_OF_KEYSETS; index++) {
		int8_t ret = update_keyset(&keysets[index]);
		if (ret) {
			LOG_ERR("Error while updating keyset %d: %d", index, ret);
		}
	}

	/* TODO initialize drumpad structures */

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