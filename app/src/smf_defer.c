/*
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "smf_defer.h"

int smf_defer_initialize(struct smf_defer_queue *defer_queue, size_t defer_queue_size)
{
	return k_msgq_alloc_init(&defer_queue->queue, sizeof(struct smf_event), defer_queue_size);
}

int smf_defer(struct smf_defer_queue *defer_queue, struct smf_event *event)
{
	return k_msgq_put(&defer_queue->queue, event, K_NO_WAIT);
}

void smf_recall_to_external(struct smf_defer_queue *defer_queue,
			    struct smf_event_queue *queue)
{
	struct smf_event event;
	while (k_msgq_get(&defer_queue->queue, &event, K_NO_WAIT) == 0)
	{
		smf_event_post_external_event(queue, &event);
	}
}

void smf_recall_to_reminder(struct smf_defer_queue *defer_queue, struct smf_event_queue *queue)
{
	struct smf_event event;
        while (k_msgq_get(&defer_queue->queue, &event, K_NO_WAIT) == 0)
	{
		smf_event_post_reminder(queue, &event);
	}
}
