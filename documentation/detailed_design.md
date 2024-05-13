## Theory of Operation

### Initialization

Register callbacks  
Set up state machine  
Set up MIDI Handler thread

### Graphical User Interface

Entry: draw basic menu outline (background, arrow buttons) 
 
Go to Drumpad state

#### Drumpad
Entry: Draw drum pads  
Exit: Erase drum pads

Run:

#### Effects Menu
Entry: Draw effects menu bars with arrow buttons  
Exit: Erase bars and buttons  

Run:


### MIDI Handler

declare UART4 device structure by getting the device by its node label (uart4)  
declare a structure for naming pointers to MIDI functions  
declare a lookup table of all MIDI functions needed  
declare Keyboard structure  
declare Drumset structure  

initialize all keysets
initialize MIDI codec with global settings

wait forever for messages in queue

lookup function pointer by function name in message  
pass event struct to function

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

- Drumset object (channel, volume, velocity, bank)
- Note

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


## Interrupt Service Routines

### Keyset 0
- Port D
- Pin 15
- CN3.3
- ARD D2
- EXTI14

1. Create pointer to MIDI event
2. Populate keyset_index with corresponding keyset

### Keyset 1

### Keyset 2 

### Keyset 3

### Drumpad 0 

### Drumpad 1

### Drumpad 2

### Drumpad 3

### Right Menu Button

### Left Menu Button

### Left Drumpad 0 Effect Button

### Right Drumpad 0 Effect Button

### Left Drumpad 1 Effect Button

### Right Drumpad 1 Effect Button

### Left Drumpad 2 Effect Button

### Right Drumpad 2 Effect Button

### Left Drumpad 3 Effect Button

### Right Drumpad 3 Effect Button

## Modules

### VS1053_MIDI

*each function will need struct device arguments for UART4 device object*  

## LVGL Objects

- Drumpad Button 0
- Drumpad Button 1
- Drumpad Button 2
- Drumpad Button 3
- Left Menu Button
- Right Menu Button
- Left Keyboard Effect Button
- Right Keyboard Effect Button
- Left Drumpad 0 Effect Button
- Right Drumpad 0 Effect Button
- Left Drumpad 1 Effect Button
- Right Drumpad 1 Effect Button
- Left Drumpad 2 Effect Button
- Right Drumpad 2 Effect Button
- Left Drumpad 3 Effect Button
- Right Drumpad 3 Effect Button

## Data Structures

### Touch Events

### MIDI Events

`uint8_t` `channel`  
`uint8_t` `bank`  
`uint8_t` `effect`  
`uint8_t` `volume`  
`uint8_t` `velocity`  
`uint8_t` `note`
`uint8_t` `keyset_index`
`char*` `function` 

### Keysets

`Key` `keys[16]`   
`addr` *is this the right way to link to the corresponding expander object?*  
`uint8_t` `midi_channel`
`effect` *expandability - would be cool to assign effects to individual keysets*  

### Key
`uint8_t` `note`
`bool` `key_on`

### Keyboard
`Keyset` `keysets[4]`
`uint8_t` `volume`
`uint8_t` `velocity`

### Drumset


## Synchronization Objects

### MIDI Queue
*can this be handled by the workqueue?*

### I2C Mutex

### Touch Queue
*what is the interface to add touch events to the FSM event queue?*  

## Device Tree Objects

### UART4 / MIDI

### Touch Controller

### LCD Display

### GPIO

## Test Plans

### Unit Testing

### Integration Testing

### Performance Testing
