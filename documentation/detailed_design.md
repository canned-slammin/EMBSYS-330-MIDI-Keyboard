## Theory of Operation

### Initialization

Register callbacks  
Set up state machine  

### Menu

Entry: draw basic menu outline (background, arrow buttons) 

Run: Call MIDI_Handler() to handle received event
 

#### Drumpad
Entry: Draw drum pads  
Exit: Erase drum pads

Run: Yield

#### Effects Menu
Entry: Draw effects menu bars with arrow buttons  
Exit: Erase bars and buttons  

Run: Call Button_Handler() on received event


### MIDI Handler

**TODO: refactor this section

#### Key Handler
__Inputs__:

- Keyset (contained in MIDI event message)
- I2C access *how?*
- Keyset index

__Outputs__:

- uint32_t error message

__Function__  
*The below assumes that the IO expander cannot be read from inside the interrupt*
1. Read the state of the keys in the specified keyset
2. Compare the most recent state of the keys to the state of the keys in the keyset structure
3. Update keys accordingly with "Note On" and "Note Off" functions of the MIDI module  
4. Update key structure with key state
#### Drumpad Handler
__Inputs__: 

- Drumset object (note, channel, volume, velocity)
- Drumpad index

__Outputs__:

`uint32_t` error message

__Function__:
1. Use the "Note On" function with the corresponding note and drum effect
#### Effect Handler
__Inputs__:

- pointer to Keyboard (channel, instrument)
- instrument
- bank

__Outputs__:

__Function__: 
1. Use the "Set Instrument" function with the corresponding channel, bank, and effect (instrument)

### Button Handler

**TODO please elaborate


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
4. Populate function index with `"key_press"`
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
4. Populate function index with `"key_press"`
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
4. Populate function index with `"key_press"`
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
4. Populate function index with `"key_press"`
4. Put MIDI event in event queue

### Touchscreen
- Touch Controller Interrupt
- TP_IRQ on Cap Touch Shield
- D7
- Port A
- Pin 4
- EXTI4
- Event added to each corresponding button object
- Callback will create event to add to corresponding event queue


## Modules

### VS1053_MIDI

`int8_t midi_set_channel_bank(const struct device *uart_dev, uint8_t chan, uint8_t bank)`  
`int8_t midi_set_channel_volume(const struct device *uart_dev, uint8_t chan, uint8_t vol)`  
`int8_t midi_set_instrument(const struct device *uart_dev, uint8_t chan, uint8_t inst)`  
`int8_t midi_note_on(const struct device *uart_dev, uint8_t chan, uint8_t note, uint8_t velocity)`  
`int8_t midi_note_off(const struct device *uart_dev, uint8_t chan, uint8_t note, uint8_t velocity)`  

## LVGL Objects

### Drumpad Button 0
- Add MidiEvent to MidiQueue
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
- Add ButtonEvent to ButtonQueue
- `Button_Type` `button = MENU`  
- `uint8_t` `button_index = NULL`  
- `Dir_Type` `direction = LEFT`  
### Right Menu Button
---
### Left Keyset0 Effect Button
- Add ButtonEvent to ButtonQueue
- `Button_Type` `button = KEYSET_EFFECT`  
- `uint8_t` `button_index = 0`  
- `Dir_Type` `direction = LEFT`  
### Right Keyset0 Effect Button
### Left Keyset1 Effect Button
### Right Keyset1 Effect Button
### Left Keyset2 Effect Button
### Right Keyset2 Effect Button
### Left Keyset3 Effect Button
### Right Keyset3 Effect Button
---
### Left Drumpad 0 Effect Button
- Add ButtonEvent to ButtonQueue
- `Button_Type` `button = DRUMPAD_EFFECT`  
- `uint8_t` `button_index = 0`  
- `Dir_Type` `direction = LEFT`  
### Right Drumpad 0 Effect Button
### Left Drumpad 1 Effect Button
### Right Drumpad 1 Effect Button
### Left Drumpad 2 Effect Button
### Right Drumpad 2 Effect Button
### Left Drumpad 3 Effect Button
### Right Drumpad 3 Effect Button

## Data Structures

### MIDI_Event_Type
typedef enum 

`KEY_PRESSED`   
`DRUM_PRESSED`  
`INSTRUMENT_CHANGE`  

### Button_Type
typedef enum

`MENU`  
`KEYSET_EFFECT`  
`DRUMPAD_EFFECT`  

### Dir_Type
typedef enum

`LEFT`
`RIGHT`
`UP`
`DOWN`

### Button Events
struct ButtonEvent

`Button_Type` `button`  
`uint8_t` `button_index`  
`Dir_Type` `direction`  


### MIDI Events
struct MidiEvent  

`uint8_t` `channel`  
`uint8_t` `bank`  
`uint8_t` `instrument`  
`uint8_t` `keyset_index`  
`uint8_t` `drumpad_index`  
`MIDI_Event_Type` `event` 

### Keysets
`struct Keyset`  

`Key` `keys[16]`   
`uint8_t` `addr` *is this the right way to link to the corresponding expander object?*  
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

### MIDI Events Queue

### Button Events Queue

## Device Objects

## Test Plans

### Unit Testing

### Integration Testing

### Performance Testing
