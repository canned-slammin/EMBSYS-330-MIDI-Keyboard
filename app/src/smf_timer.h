/*
 * Copyright (c) 2024 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "smf_event.h"

struct smf_timer {
	struct k_timer timer_instance;
	struct smf_event_queue *queue;
	bool external_queue;
	uint32_t event_id;
};

/**
 * @brief Initializes an SMF timer
 * @param timer SMF timer to initialize
 * @param queue Event queue to send to when timer elapses
 * @param external_queue True to send to external queue, false for reminder
 */
void smf_timer_init(struct smf_timer *timer, struct smf_event_queue *queue, bool external_queue);

/**
 * @brief Starts the SMF timer to post the event when elapsed
 * @param timer SMF timer to start
 * @param event_id Event ID to send to queue when elapsed
 * @param timeout time to wait before sending the event
 */
void smf_timer_start(struct smf_timer *timer, uint32_t event_id, k_timeout_t timeout);

/**
 * @brief Stops the SMF timer if it is running
 * @param timer SMF timer to stop
 */
void smf_timer_stop(struct smf_timer *timer);
