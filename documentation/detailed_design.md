## Theory of Operation

### Initialization

Register callbacks

### Graphical User Interface

Entry: draw basic menu outline (background, arrow buttons)  
Go to Drumpad state

#### Drumpad
Entry: Draw drum pads  
Exit: Erase drum pads

Wait forever for touch event  
event = process_touch_event(state=Drumpad)  
send event to event queue  

#### Effects Menu
Entry: Draw effects menu bars with arrow buttons  
Exit: Erase bars and buttons  

Wait forever for touch event  
event = process_touch_event(state=Effects)  
send event to event queue  

### process_touch_event()

*what information can be returned from a touch interrupt?*

### MIDI Handler

*how to facilitate UART4 communication in this thread?*  

declare a structure for naming pointers to MIDI functions  
declare a lookup table of all MIDI functions needed

initialize all keysets

wait forever for messages in queue

lookup function pointer by function name in message  
pass event struct to function

## Interrupt Service Routines

### Keyset 0 (*pin?*)

### Keyset 1 (*pin?*)

### Keyset 2 (*pin?*)

### Keyset 3 (*pin?*)

### Touch Input

## Modules

### VS1053_MIDI

### Graphics
*how the heck am I going to make graphics in zephyr?*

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
`bool` `note_on`  
`bool` `note_off`
`char*` `function` 

### Keysets

`Key` `keys[16]`   
`addr` *is this the right way to link to the corresponding epander object?*  
`effect` *expandability - would be cool to assign effects to individual keysets*  

### Key
`uint8_t` `note`
`bool` `note_on`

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
