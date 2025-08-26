#include "smf_timer.h"

static void smf_timer_handler(struct k_timer *timer)
{
	struct smf_timer *timer_obj = CONTAINER_OF(timer, struct smf_timer, timer_instance);

	struct smf_event event = {
		.event_id = timer_obj->event_id,
	};
	if (timer_obj->external_queue) {
		smf_event_post_external_event(timer_obj->queue, &event);
	} else {
		smf_event_post_reminder(timer_obj->queue, &event);
	}
}

void smf_timer_init(struct smf_timer *timer, struct smf_event_queue *queue, bool external_queue)
{
	k_timer_init(&timer->timer_instance, smf_timer_handler, NULL);
	timer->queue = queue;
	timer->external_queue = external_queue;
}

void smf_timer_start(struct smf_timer *timer, uint32_t event_id, k_timeout_t timeout)
{
	timer->event_id = event_id;
	k_timer_start(&timer->timer_instance, timeout, K_NO_WAIT);
}

void smf_timer_stop(struct smf_timer *timer)
{
	k_timer_stop(&timer->timer_instance);
}
