# SPDX-License-Identifier: Apache-2.0

set(SHIELD adafruit_2_8_tft_touch_v2)

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(embsys330_final_project_tests)

target_include_directories(app PRIVATE ../../app/src)
target_sources(app PRIVATE src/main.c)
target_sources(app PRIVATE ../../app/src/counter.c)
target_sources(app PRIVATE ../../app/src/uart4.c)
target_sources(app PRIVATE ../../app/src/midi.c)
target_sources(app PRIVATE ../../app/src/pcf8575.c)

zephyr_linker_sources_ifdef(CONFIG_LV_Z_VBD_CUSTOM_SECTION SECTIONS dc_ram.ld)
