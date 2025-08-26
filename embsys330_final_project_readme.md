# MIDI Controller Keyboard

- Keys are separated into 4 sets of 16 keys (except the last one - it's only 12 keys)
- The notes are identical in the 4 sets (C3 through A5 arranged in pentatonic-ish scales)
- Use the touch screen to control the instrument effects for each individual
- Events can be triggered with the `smf event` command in a terminal (115200 baud):

`keyset <index>` - update note on/off MIDI commands at keyset specified by index flag  
`drumpad <index>` - play drumpad specified by index flag  
`changekey <index> <bank> <instrument>` - change bank and instrument at keyset specified by index flag  
`changedrum <index> <bank> <instrument>` - change bank and instrument at drumpad specified by index flag   
`timer` - trigger a timer event  

there are other commands but they only lead to sadness and/or error messages.
