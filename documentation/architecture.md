# MIDI Keyboard Architecture

## High Level Description

The system will be a hierarchical state machine having a substate for each separate menu. The superstate will handle MIDI events so that music is always generated regardless of what menu is displayed on the touchscreen. The user can select different menus by using the left and right menu buttons (MENU_L_BTN and MENU_L_BTN).

The baseline requirement is to have a Drumpad menu and an Effects menu. Because there are only two menus, the MENU_L_BTN and MENU_L_BTN will have the same effect (switch to other menu) in the DrumpadMenu and EffectsMenu substates.

The Drumpad menu will provide the user with a set of touch buttons that create MIDI percussion effects.
  
The Effects menu will allow the user to select which MIDI effect to apply to the keyboard and the drumpad.

Each button will have a callback registered that generates an event upon triggering.

If a drum pad is pressed in DrumpadMenu, a MIDI effect is changed in EffectsMenu, or a key is pressed, then a MIDI event will be generated.

## Risks
- Latency - if processing of touch events or keyboard presses introduces latency that does not meet project requirements, architecture may have to be re-assessed
- Shared I2C bus - to avoid corrupted I2C commands, the system will need to independently access the IO expanders and the touch screen by design or with synchronization objects. If the latter is used, the design will need to avoid deadlock in all cases.  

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

