# MIDI Keyboard Architecture

## High Level Description

The system will consist of two tasks: a Graphical User Interface (GUI) and a MIDI Handler (MidiHandler).

The GUI task will be a state machine having a substate for each separate menu. The user can select different menus by using the left and right menu buttons (MENU_L_BTN and MENU_L_BTN).

The baseline requirement is to have a Drumpad menu and an Effects menu. Because there are only two menus, the MENU_L_BTN and MENU_L_BTN will have the same effect (switch to other menu) in the DrumpadMenu and EffectsMenu substates.

The Drumpad menu will provide the user with a set of touch buttons that create MIDI percussion effects.
  
The Effects menu will allow the user to select which MIDI effect to apply to the keyboard and the drumpad.

The user touching the screen will trigger the TouchInterrupt ISR. Because the effect of the touch event is state-dependent (as each menu state will have a different set of buttons), the touch event will be posted to the event queue of the GUI state machine and processed by the current state.

The MidiHandler task will begin by polling its message queue (MidiEvents). If the queue is empty, it will yield. Otherwise, it will process each message in MidiEvents as an event and send the corresponding message to the MIDI codec.

If a drum pad is pressed in DrumpadMenu, a MIDI effect is changed in EffectsMenu, or a key is pressed, then a message will be added to MidiEvents.

The effect of pressing a key is state-independent and therefore the KeyInterrupt ISR will post a message directly to MidiEvents.

## Risks
- Latency - if processing of touch events or keyboard presses introduces latency that does not meet project requirements, architecture may have to be re-assessed
- Touch Screen Interrupts - At the time of writing, the Zephyr architecture for handling touch screen input has not been assessed and may be incompatible with currently specified project architecture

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

