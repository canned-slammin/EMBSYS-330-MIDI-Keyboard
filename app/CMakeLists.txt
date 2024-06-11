# SPDX-License-Identifier: Apache-2.0

set(SHIELD adafruit_2_8_tft_touch_v2)

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(embsys330_final_project_app)

target_sources(app PRIVATE src/counter.c)
target_sources(app PRIVATE src/uart4.c)
target_sources(app PRIVATE src/midi.c)
target_sources(app PRIVATE src/pcf8575.c)
target_sources(app PRIVATE src/midi_handler.c)
target_sources(app PRIVATE src/menus.c)
target_sources(app PRIVATE src/smf_console_cmds.c)
target_sources(app PRIVATE src/smf_defer.c)
target_sources(app PRIVATE src/smf_event.c)
target_sources(app PRIVATE src/smf_timer.c)
target_sources(app PRIVATE src/main.c)


# Add custom linker section to relocate framebuffers to SRAM2
zephyr_linker_sources_ifdef(CONFIG_LV_Z_VBD_CUSTOM_SECTION
  SECTIONS dc_ram.ld)
