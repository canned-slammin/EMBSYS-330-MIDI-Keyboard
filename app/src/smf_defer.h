/*
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once
#include "smf_event.h"

struct smf_defer_queue {
        struct k_msgq queue;
};

int smf_defer_initialize(struct smf_defer_queue *defer_queue, size_t defer_queue_size);

int smf_defer(struct smf_defer_queue *defer_queue, struct smf_event *event);

void smf_recall_to_external(struct smf_defer_queue *defer_queue, struct smf_event_queue *event_queue);

void smf_recall_to_reminder(struct smf_defer_queue *defer_queue, struct smf_event_queue *queue);
