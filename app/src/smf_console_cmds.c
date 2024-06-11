/*
 * Copyright (c) 2023 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#include "smf_event.h"
#include "traffic_thread.h"
#include "smf_timer.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

static int cmd_smf_event(const struct shell *sh, size_t argc, char **argv)
{
	struct smf_event event;

	for (int i = 0; argv[1][i]; i++) {
		argv[1][i] = tolower(argv[1][i]);
	}

	if (strcmp(argv[1], "start") == 0) {
		event.event_id = TRAFFIC_START_REQ;
	} else if (strcmp(argv[1], "stop") == 0) {
		event.event_id = TRAFFIC_STOP_REQ;
	} else if (strcmp(argv[1], "ns") == 0) {
		event.event_id = TRAFFIC_CAR_NS_REQ;
	} else if (strcmp(argv[1], "ew") == 0) {
		event.event_id = TRAFFIC_CAR_EW_REQ;
	} else {
		shell_error(sh, "Invalid argument %s", argv[1]);
		return -1;
	}

	int rc = smf_event_post_external_event(&traffic_thread_event_queue, &event);
	if (0 == rc) {
		shell_print(sh, "Event %s posted", argv[1]);
	} else {
		shell_error(sh, "error posting event: %d", rc);
	}
	return rc;
}

/* Creating subcommands (level 1 command) array for command "demo". */
SHELL_STATIC_SUBCMD_SET_CREATE(sub_smf,
			       SHELL_CMD_ARG(event, NULL, "Send event to State Machine",
					     cmd_smf_event, 2, 0),
			       SHELL_SUBCMD_SET_END);

/* Creating root (level 0) command "demo" */
SHELL_CMD_REGISTER(smf, &sub_smf, "State machine commands", NULL);