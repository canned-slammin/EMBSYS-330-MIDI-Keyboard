/*
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "smf_event.h"
#include <zephyr/sys/util.h>

int smf_event_initialize(struct smf_event_queue *queue, size_t event_queue_size,
			 size_t reminder_queue_size)
{
	int rc;

	rc = k_msgq_alloc_init(&queue->event_queue, sizeof(struct smf_event), event_queue_size);
	rc = rc ? rc
		: k_msgq_alloc_init(&queue->reminder_queue, sizeof(struct smf_event),
				    reminder_queue_size);

	k_poll_event_init(&queue->queue_events[0], K_POLL_TYPE_MSGQ_DATA_AVAILABLE,
			  K_POLL_MODE_NOTIFY_ONLY, &queue->reminder_queue);
	k_poll_event_init(&queue->queue_events[1], K_POLL_TYPE_MSGQ_DATA_AVAILABLE,
			  K_POLL_MODE_NOTIFY_ONLY, &queue->event_queue);

	return rc;
}

int smf_event_post_external_event(struct smf_event_queue *queue, struct smf_event *event)
{
	return k_msgq_put(&queue->event_queue, event, K_NO_WAIT);
}

int smf_event_post_reminder(struct smf_event_queue *queue, struct smf_event *reminder)
{
	return k_msgq_put(&queue->reminder_queue, reminder, K_NO_WAIT);
}

int smf_event_wait_for_event(struct smf_event_queue *queue, struct smf_event *event,
			     k_timeout_t timeout)
{
	int rc = k_poll(queue->queue_events, ARRAY_SIZE(queue->queue_events), timeout);

	if (0 == rc) {
		for (int i = 0; i < ARRAY_SIZE(queue->queue_events); i++) {
			if (queue->queue_events[i].state == K_POLL_STATE_MSGQ_DATA_AVAILABLE) {
				k_msgq_get(queue->queue_events[i].msgq, event, K_FOREVER);
				break;
			}
		}
		for (int i = 0; i < ARRAY_SIZE(queue->queue_events); i++) {
			queue->queue_events[i].state = K_POLL_STATE_NOT_READY;
		}
	}
	return rc;
}
