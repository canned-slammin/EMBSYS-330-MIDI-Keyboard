## Theory of Operation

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

declare a structure for naming pointers to MIDI functions  
declare a lookup table of all MIDI functions needed

wait forever for messages in queue

lookup function pointer by function name in message  
pass event struct to function

## Data Structures

### Touch Events

### MIDI Events

`channel`  
`bank`  
`effect`  
`volume`  
`velocity`  
`note`  
`note_on`  
`note_off`  
`function`  

## Test Plans

### Unit Testing

### Integration Testing

### Performance Testing
