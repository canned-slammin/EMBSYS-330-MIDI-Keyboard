## Theory of Operation

### Initialization

Register callbacks  
Set up state machine  

### Menu

Entry: draw basic menu outline (background, arrow buttons) 

Run: MIDI_EVENT / Call midi_handler() on received event
 

#### Drumpad
Entry: Draw drum pads  
Exit: Erase drum pads

Run: Yield

#### Instrument Menu
Entry: Draw instrument menu bars with arrow buttons  
Exit: Erase bars and buttons  

Run: BUTTON_PRESSED / Call button_handler() on received event


### MIDI Handler

Event = obj->MIDI_Event  
Return error if NULL  

case Event->event_type == DRUMPAD:  
- get MIDI properties from Drumset structure with drumpad_index from event  
- send midi_note_on()  

case Event->event_type == KEY:  
- read current state of corresponding GPIO expander from Keyset structure  
- compare current state to previous stored state  
- send midi_note_on and midi_note_off with MIDI properties from Keyset and Keyboard structures  
- update note states in Keyset structure  

case Event->event_type == K_INSTRUMENT_CHANGE:  
- device = *UART4 device*  
- channel = Keyboard.keysets[Event->keyset_index].channel  
- instrument = Event->instrument  
- midi_set_instrument(device, channel, instrument)  
- update Keyboard structure accordingly

case Event->event_type == D_INSTRUMENT_CHANGE:
- device = *UART4 device*
- channel = Drumset.drumpads[Event->drumpad_index].channel  
- instrument = Event->instrument  
- midi_set_instrument(device, channel_instrument)  
- update Drumset structure accordingly


### Button Handler

Event = obj->Button_Event  
Return error if NULL  

case Event->direction == LEFT:  
- decrement index of instrument list for label (Event->button_type, Event->button_index)
- update label object

case Event->direction == RIGHT:  
- increment index of instrument list for label (Event->button_type, Event->button_index)
- update label object


## Interrupt Service Routines

### Keyset 0
- Port C
- Pin 0
- CN4.6
- ARD A5
- EXTI0

1. Triggered by interrupt pin on IO expander 0 
2. Create MIDI event  
3. Populate keyset_index with 0  
4. Populate `event_type` with `KEY`
4. Put MIDI event in event queue

### Keyset 1
- Port C
- Pin 1
- CN4.5
- ARD A4
- EXTI1

1. Triggered by interrupt pin on IO expander 1 
2. Create MIDI event  
3. Populate keyset_index with 1
4. Populate `event_type` with `KEY`
4. Put MIDI event in event queue

### Keyset 2
- Port C
- Pin 2
- CN4.4
- ARD A3
- EXTI2

1. Triggered by interrupt pin on IO expander 2
2. Create MIDI event  
3. Populate keyset_index with 2
4. Populate `event_type` with `KEY`
4. Put MIDI event in event queue

### Keyset 3
- Port C
- Pin 3
- CN4.3
- ARD A2
- EXTI3

1. Triggered by interrupt pin on IO expander 3
2. Create MIDI event  
3. Populate keyset_index with 3
4. Populate `event_type` with `KEY`
4. Put MIDI event in event queue

### Touchscreen
- Touch Controller Interrupt
- TP_IRQ on Cap Touch Shield
- D7
- Port A
- Pin 4
- EXTI4
- Event added to each corresponding button object
- Callback will create event to add to event queue


## Modules

### VS1053_MIDI

`int8_t midi_set_channel_bank(const struct device *uart_dev, uint8_t chan, uint8_t bank)`  
`int8_t midi_set_channel_volume(const struct device *uart_dev, uint8_t chan, uint8_t vol)`  
`int8_t midi_set_instrument(const struct device *uart_dev, uint8_t chan, uint8_t inst)`  
`int8_t midi_note_on(const struct device *uart_dev, uint8_t chan, uint8_t note, uint8_t velocity)`  
`int8_t midi_note_off(const struct device *uart_dev, uint8_t chan, uint8_t note, uint8_t velocity)`  

## LVGL Objects

### Drumpad Button 0
- Add MIDI_EVENT to Event Queue
- `uint8_t` `channel` `= NULL`  
- `uint8_t` `bank` `= NULL` 
- `uint8_t` `instrument` `= NULL` 
- `uint8_t` `keyset_index` `= NULL` 
- `uint8_t` `drumpad_index = 0`  
- `MIDI_Event_Type` `event = DRUM_PRESSED` 
### Drumpad Button 1
### Drumpad Button 2
### Drumpad Button 3
---
### Left Menu Button
- Add M_L_BUTTON to event queue
### Right Menu Button
- Add M_R_BUTTON to event queue
---
### Left Keyset0 Instrument Button
- Add BUTTON_PRESSED to Event Queue
- `Button_Type` `button = KEYSET_INSTRUMENT`  
- `uint8_t` `button_index = 0`  
- `Dir_Type` `direction = LEFT`  
### Right Keyset0 Instrument Button
### Left Keyset1 Instrument Button
### Right Keyset1 Instrument Button
### Left Keyset2 Instrument Button
### Right Keyset2 Instrument Button
### Left Keyset3 Instrument Button
### Right Keyset3 Instrument Button
---
### Left Drumpad 0 Instrument Button
- Add BUTTON_PRESSED to Event Queue
- `Button_Type` `button = DRUMPAD_INSTRUMENT`  
- `uint8_t` `button_index = 0`  
- `Dir_Type` `direction = LEFT`  
### Right Drumpad 0 Instrument Button
### Left Drumpad 1 Instrument Button
### Right Drumpad 1 Instrument Button
### Left Drumpad 2 Instrument Button
### Right Drumpad 2 Instrument Button
### Left Drumpad 3 Instrument Button
### Right Drumpad 3 Instrument Button

## Data Structures

### States

`GUI`  
`INSTRUMENTS`  
`DRUMPADS`  

### Events

`BUTTON_PRESSED`  
`MIDI_EVENT`  
`M_L_BUTTON`  
`M_R_BUTTON`  

### Dir_Type
typedef enum

`LEFT`  
`RIGHT`  
`UP`  
`DOWN`  

### Button Type

`KEYSET_INSTRUMENT`  
`DRUMPAD_INSTRUMENT`  

### MIDI Event Type

`DRUMPAD`  
`KEY`  
`D_INSTRUMENT_CHANGE`
`K_INSTRUMENT_CHANGE`

### Events

`struct smf_ctx ctx`  
`struct Button_Event`  
`struct MIDI_Event`

### Button Events

`Button_Type` `button_type`  
`uint8_t` `button_index`  
`Dir_Type` `direction`  


### MIDI Events

`uint8_t` `channel`  
`uint8_t` `bank`  
`uint8_t` `instrument`  
`uint8_t` `keyset_index`  
`uint8_t` `drumpad_index`  
`MIDI_Event_Type` `event_type` 

### Keysets
`struct Keyset`  

`Key` `keys[16]`   
`struct device gpio_expander`   
`uint8_t` `channel`  
`uint8_t` `instrument`  
`uint8_t` `bank` 

### Key
`struct Key`  

`uint8_t` `note`  
`bool` `key_on`  

### Keyboard
`struct Keyboard`  

`Keyset` `keysets[4]`  
`uint8_t` `volume`  
`uint8_t` `velocity`  

### Drumpad
`struct Drumpad`  

`uint8_t` `note`  
`uint8_t` `instrument`  
`uint8_t` `bank`  

### Drumset
`struct Drumset`  

`Drumpad` `drumpads[4]`  
`uint8_t` `channel`  
`uint8_t` `volume`  
`uint8_t` `velocity`  

### Instrument List
`struct InstrumentBank`  

`char* name`  
`uint8_t index`  

## Synchronization Objects

### I2C1 Mutex

*how to mutually exclude touchscreen button presses from IO expander query?*  
*short of tapping into I2C2 on U9.5 / U9.7*  ¯\\\_(ツ)_/¯

### Event Queue

## Device Objects

### UART4
- `const struct device dev_uart4`
- soc uart4 serial@40004c00
- compatible = "st,stm32-uart"
- polling or interrupt driven
- *if using polling, MIDI handler should be moved to orthogonal region*

### GPIO Expander
- /dts/bindings/gpio/nxp,pcf857x.yaml
- drivers/gpio/Kconfig.pcf857x
- drivers/gpio/gpio_pcf857x.c
- Addresses (7-bit): 20 - 27


## Test Plans

### Unit Testing

#### UART4 Communication

- Device instance is not NULL
- Device instance is ready
- Device instance can send commands (logic analyzer)

#### MIDI Functions

- `set_channel_bank` sends valid command with valid input (logic analyzer)
- `set_channel_bank` returns error with invalid input
- `midi_set_channel_volume` sends valid command with valid input (logic analyzer)
- `midi_set_channel_volume` returns error with invalid input
- `midi_set_instrument` sends valid command with valid input (logic analyzer)
- `midi_set_instrument` returns error with invalid input
- `midi_note_on` sends valid command with valid input (logic analyzer)
- `midi_note_on` returns error with invalid input
- `midi_note_off`sends valid command with valid input (logic analyzer)
- `midi_note_off`returns error with invalid input

#### GPIO Functions

- Device instance is not NULL
- Device instance is ready
- Device can read low on all 16 pins 
- Device can read high on all 16 pins (DIO)
- Device can read 0xBEEF (DIO)

#### HSM Sequence

- HSM starts on Menu
- HSM transitions to Drumpad after Menu
- M_L_BUTTON in Drumpad transitions to Instruments
- M_R_BUTTON in Drumpad transitions to Instruments
- M_L_BUTTON in Instruments transitions to Drumpad
- M_R_BUTTON in Instruments transitions to Drumpad
- MIDI_EVENT triggers Menu run function in Drumpad
- MIDI_EVENT triggers Menu run function in Instruments
- BUTTON_PRESSED does nothing in Drumpad
- BUTTON_PRESSED triggers Instruments run function in Instruments

#### MIDI Handler

- Returns error code for NULL MIDI event
- sends midi_note_on for DRUMPAD event (logic analyzer)
- reads gpio, sends correct note_on/note_off events, updates structure for KEY event (DIO, logic analyzer)
- sends midi_set_instrument and updates structure for K_INSTRUMENT_CHANGE (logic analyzer)
- sends midi_set_instrument and updates structure for D_INSTRUMENT_CHANGE (logic analyzer)

#### Button Handler

- Returns error code for NULL button event
- Each Keyset Instrument button decrements/increments its corresponding label
- Each Drumpad Instrument button decrements/increments its corresponding label

### Integration Testing

#### HSM Sequence

#### Button Response

#### Key Response

#### Drumpad Response

### Performance Testing

#### Key latency

#### Drumpad latency
