/*
 * Re-used code that is originally:
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "smf_event.h"
#include "smf_timer.h"

#define MENUS_THREAD_STACK_SIZE          (8192)
#define MENUS_THREAD_PRIORITY            (7)
#define MENUS_THREAD_EVENT_QUEUE_SIZE    (10)
#define MENUS_THREAD_REMINDER_QUEUE_SIZE (10)
#define MENUS_THREAD_DEFER_QUEUE_SIZE    (5)

#define INSTR_LABEL_Y_OFS               (30u)
#define GRAPHICS_PERIOD_MS              (K_MSEC(2000u)) // TODO 2000 is a test value

enum menus_events {
	CHANGE_K_INSTR_LABEL = SMF_EVENTS_USER_EVENTS,
	CHANGE_D_INSTR_LABEL,
	MENU_NEXT,
	MENU_PREV,
};

/* event structures */
extern struct smf_event_queue menus_thread_event_queue;
extern struct smf_timer traffic_thread_reminder_timer;

void menus_thread_run(void);