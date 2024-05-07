# MIDI Keyboard Architecture

## High Level Description

The system will consist of three tasks: 
1. A GraphicalUserInterface (GUI) task that responds to user input
2. A MidiHandler task that processes MIDI events
3. A TouchHandler task that processes interaction with the touchscreen

The GUI task will be a state machine having a substate for each separate menu. The user can select different menus by using the left and right menu arrows (M_L_ARROW and M_R_ARROW).

The baseline requirement is to have a Drumpad menu and an Effects menu. Because there are only two menus, the M_L_ARROW and M_R_ARROW will have the same effect (switch to other menu) in the DrumpadMenu and EffectsMenu substates.

The Drumpad menu will provide the user with a set of touch buttons that create MIDI percussion effects.
  
The Effects menu will allow the user to select which MIDI effect to apply to the keyboard and the drumpad.

The user touching the screen will trigger the TouchInterrupt ISR. This adds a message to the TouchQueue that will be processed by the TouchHandler. The TouchHandler will process the touch event. Based on the touch event's content, the result will be sent to either the EventQueue of the GUI State Machine (to trigger actions/transitions) or to the MidiQueue (to be processed by the MidiHandler).

The MidiHandler task will begin by polling its message queue. If the queue is empty, it will yield. Otherwise, it will process each message in the MidiEvents queue as an event and send the corresponding message to the MIDI codec.

If a drum pad is pressed in DrumpadMenu, a MIDI effect is changed in EffectsMenu, or a key is pressed (triggering the KeyInterrupt ISR) then a message will be added to a MidiEvents queue.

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

