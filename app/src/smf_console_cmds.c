/*
 * Copyright (c) 2023 Glenn Andrews
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#include "smf_event.h"
#include "midi_handler.h"
#include "menus.h"
#include "smf_timer.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

static int cmd_smf_event(const struct shell *sh, size_t argc, char **argv)
{
	struct smf_event event;
	bool menus_q = false;
	int rc = 0;

	for (int i = 0; argv[1][i]; i++) {
		argv[1][i] = tolower(argv[1][i]);
	}

	if (strcmp(argv[1], "keyset") == 0) {
		event.event_id = KEYSET_UPDATE;
		event.instr_index = (uint8_t) atoi(argv[2]);
	} else if (strcmp(argv[1], "drumpad") == 0) {
		event.event_id = PLAY_DRUMPAD;
		event.instr_index = (uint8_t) atoi(argv[2]);
	} else if (strcmp(argv[1], "nextkey") == 0) {
		event.event_id = NEXT_KEY_INSTR; // TODO update to Change Instr
		event.instr_index = (uint8_t) atoi(argv[2]);
		event.bank = (uint8_t) atoi(argv[3]);
		event.instrument = (uint8_t) atoi(argv[4]);
	} else if (strcmp(argv[1], "nextdrum") == 0) {
		event.event_id = NEXT_DRUM_INSTR; // TODO update to Change Instr
		event.bank = 0x7F;
		event.instr_index = 0x03;
		event.instrument = 0x04;
	} else if (strcmp(argv[1], "prevkey") == 0) {
		event.event_id = PREV_KEY_INSTR;
		event.bank = 0x79;
		event.instr_index = 0x04;
		event.instrument = 0x05;
	} else if (strcmp(argv[1], "prevdrum") == 0) {
		event.event_id = PREV_DRUM_INSTR;
		event.bank = 0x7F;
		event.instr_index = 0x05;
		event.instrument = 0x06;
	} else if (strcmp(argv[1], "timer") == 0) {
		event.event_id = SMF_EVENT_TIMER_EXPIRED;
		menus_q = true;
	} else if (strcmp(argv[1], "label_key") == 0) {
		event.event_id = CHANGE_K_INSTR_LABEL;
		menus_q = true;
	} else if (strcmp(argv[1], "label_drum") == 0) {
		event.event_id = CHANGE_D_INSTR_LABEL;
		menus_q = true;
	} else if (strcmp(argv[1], "nextmenu") == 0) {
		event.event_id = MENU_NEXT;
		menus_q = true;
	} else if (strcmp(argv[1], "prevmenu") == 0) {
		event.event_id = MENU_PREV;
		menus_q = true;
	} else {
		shell_error(sh, "Invalid argument %s", argv[1]);
		return -1;
	}

	if (menus_q) {
		rc = smf_event_post_external_event(&menus_thread_event_queue, &event);
		if (0 == rc) {
			shell_print(sh, "Event %s posted", argv[1]);
		} else {
			shell_error(sh, "error posting event: %d", rc);
		}
	} else {
		rc = smf_event_post_external_event(&midi_thread_event_queue, &event);
		if (0 == rc) {
			shell_print(sh, "Event %s posted", argv[1]);
		} else {
			shell_error(sh, "error posting event: %d", rc);
		}
	}

	return rc;
}

/* Creating subcommands (level 1 command) array for command "demo". */
SHELL_STATIC_SUBCMD_SET_CREATE(sub_smf,
			       SHELL_CMD_ARG(event, NULL, "Send event to State Machine",
					     cmd_smf_event, 2, 3),
			       SHELL_SUBCMD_SET_END);

/* Creating root (level 0) command "demo" */
SHELL_CMD_REGISTER(smf, &sub_smf, "State machine commands", NULL);