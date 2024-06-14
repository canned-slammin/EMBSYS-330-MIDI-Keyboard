/*
 * Re-used code that is originally:
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "smf_event.h"

#define MIDI_THREAD_STACK_SIZE          (1024)
#define MIDI_THREAD_PRIORITY            (7)
#define MIDI_THREAD_EVENT_QUEUE_SIZE    (10)
#define MIDI_THREAD_REMINDER_QUEUE_SIZE (10)
#define MIDI_THREAD_DEFER_QUEUE_SIZE    (5)

#define NUM_OF_KEYSETS          (4u)
#define NUM_OF_DRUMPADS         (4u)
#define NUM_OF_KEYSET_NOTES     (16u)
#define DEFAULT_MIDI_INSTRUMENT (1u)
#define DEFAULT_MIDI_VELOCITY   (120u)
#define DEFAULT_MIDI_VOLUME     (120u)

// TODO hmmm this looks suspiciously like an enum
#define GPIO_EXTI2_PIN        ((gpio_pin_t) 2u)
#define GPIO_EXTI3_PIN        ((gpio_pin_t) 3u)
#define GPIO_EXTI4_PIN        ((gpio_pin_t) 4u)
#define GPIO_EXTI5_PIN        ((gpio_pin_t) 5u)

enum midi_events {
	KEYSET_UPDATE = SMF_EVENTS_USER_EVENTS,
	PLAY_DRUMPAD,
	NEXT_KEY_INSTR,
	NEXT_DRUM_INSTR,
	PREV_KEY_INSTR,
	PREV_DRUM_INSTR,
};

typedef struct Keyset {
	uint16_t key_states;
	uint8_t notes[NUM_OF_KEYSET_NOTES];
	uint8_t iox_addr;
	uint8_t channel;
	uint8_t bank;
	uint8_t instrument;
	uint8_t volume;
	uint8_t velocity;
} Keyset;

typedef struct Drumpad {
	uint8_t note;
	uint8_t channel;
	uint8_t bank;
	uint8_t instrument;
	uint8_t volume;
	uint8_t velocity;
} Drumpad;

/* event queue to post messages to */
extern struct smf_event_queue midi_thread_event_queue;

void midi_thread_run(void);