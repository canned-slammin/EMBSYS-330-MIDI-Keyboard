# MIDI Keyboard Architecture

## High Level Description

The system will consist of a Menu state that responds to user input and a MidiHandler state that processes MIDI events.

The system will default to the Menu state, which contains a substate for each separate interface. The user can select different menus by using the left and right menu arrows (M_L_ARROW and M_R_ARROW).

The baseline requirement is to have a Drumpad interface and an Effects interface. Because there are only two interfaces, the M_L_ARROW and M_R_ARROW will have the same effect (switch to other interface) in the Drumpad and Effects substates.

Whenever the Menu state is exited, the open interface will be saved as the most recent state. This way, the interface will be immediately accessible after events are handled by other states.

If a drum pad is pressed (PAD_PRESSED), the percussion or keyboard MIDI effect is changed (EFFECT_CHANGE), or a key is pressed (KEY_PRESS) then a message will be queued for the MidiHandler.

Interface button presses will be triggered by the LCD touchscreen interrupts. Keyboard presses will be triggered by the IO expander interrupts.

The MidiHandler state will begin by polling its message queue. If the queue is empty, it will return to the last active substate of the Menu state. Otherwise, it will send a MIDI message to the codec based on the contents of the message in the queue.

## Hardware Modules

- PCF8575 IO Expander
- LCD Touchscreen
- VS1053 Shield
- Discovery Board (STM32L4)

## Software Modules
- MIDI
- PCF8575 input with interrupts
- Touchscreen input with interrupts
- Graphical user interface
- Logging

## Communication 
- UART (MIDI)
- UART (Logging)
- I2C (Touchscreen, IO Expanders)
- GPIO (Interrupts)
- SPI (LCD Display)

