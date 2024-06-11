/*
 * Re-used code that is originally:
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "smf_event.h"

#define MIDI_THREAD_STACK_SIZE          1024
#define MIDI_THREAD_PRIORITY            7
#define MIDI_THREAD_EVENT_QUEUE_SIZE    10
#define MIDI_THREAD_REMINDER_QUEUE_SIZE 10
#define MIDI_THREAD_DEFER_QUEUE_SIZE    5

enum midi_events {
	KEYSET_UPDATE,
	PLAY_DRUMPAD,
	NEXT_KEY_INSTR,
	NEXT_DRUM_INSTR,
	PREV_KEY_INSTR,
    PREV_DRUM_INSTR,
};

/* event queue to post messages to */
extern struct smf_event_queue midi_thread_event_queue;
/* timer for this thread */
extern struct smf_timer midi_thread_reminder_timer;

void traffic_thread_run(void);