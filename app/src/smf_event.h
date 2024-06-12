/*
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <stdint.h>
#include <zephyr/kernel.h>

#define SMF_EVENT_NO_OF_QUEUES 2

struct smf_event_queue {
	struct k_msgq event_queue;
	struct k_msgq reminder_queue;
	struct k_poll_event queue_events[SMF_EVENT_NO_OF_QUEUES];
} __attribute__((aligned(4)));

struct smf_event {
	uint32_t event_id;
	uint8_t instr_index;
	uint8_t instrument;
	uint8_t bank;
} __attribute__((aligned(4)));

enum smf_event_default_events {
	SMF_EVENT_TIMER_EXPIRED = 0,
	SMF_EVENTS_USER_EVENTS,
};

/**
 * @brief Initializes Event Queue system
 * @param queue queue object to initialize
 * @param event_queue_size number of items in external event queue
 * @param reminder_queue_size number of items in reminder event queue
 * @return 0 on success, Zephyr error code on failure
 * @note Uses k_msgq_alloc_init() which requires the thread to have
 *       heap storage allocated using k_thread_heap_assign()
 */
int smf_event_initialize(struct smf_event_queue *queue, size_t event_queue_size,
			 size_t reminder_queue_size);

/**
 * @brief Posts an event to the external event queue with no timeout
 * @param queue queue to post to
 * @param event event to post to the queue
 * @return 0 on success, Zephyr error code on failure
 */
int smf_event_post_external_event(struct smf_event_queue *queue, struct smf_event *event);

/**
 * @brief Posts an event to the reminder event queue with no timeout
 * @param queue queue to post to
 * @param event event to post to the queue
 * @return 0 on success, Zephyr error code on failure
 */
int smf_event_post_reminder(struct smf_event_queue *queue, struct smf_event *reminder);

/**
 * @brief Wait for events on the message queues and return the first one received
 * @param queue queue to wait for events on
 * @param event event received from queue
 * @param timeout timeout waiting for event
 * @return return code from k_poll()
 */
int smf_event_wait_for_event(struct smf_event_queue *queue, struct smf_event *event,
			     k_timeout_t timeout);
