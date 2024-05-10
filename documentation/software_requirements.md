# MIDI Keyboard Requirements

| Requirement | MoSCoW | Notes | Fulfilled By |
| :---------- | :----- |:----- | :----------- |
| 61 separate MIDI notes must be handled by keys | MUST | Driven by number of keys in keyboard chassis. Upgrade on EMBSYS320 project |
| Touchscreen must handle 4 different drum pads | MUST | Carried over from EMBSYS320
| User must be able to select different MIDI effects | MUST | Upgrade on EMBSYS320
| Each external sensor must use interrupts | MUST | Base project requirement
| System modules must implement unit testing | MUST | Base project requirement
| System must implement hardware integration tests | MUST | Base project requirement
| Keys must have low enough latency to that a beginner would not notice significant delay in feedback | MUST | Carried over from EMBSYS320. Subjective, but establishes a rough benchmark for regression testing against basic functionality of previous version as features are added.
| GUI module architecture should allow for expansion | SHOULD | For easier iteration on the project, the process of adding a menu in the GUI should be straightforward and not involve large scale refactoring of the code.
| System should integrate a hierarchical state machine model | SHOULD | Most desirable option for learning, but leaving as a 'should' in case the design process reveals that this is not the ideal architecture
| System could integrate pitch adjustment via a GUI menu | COULD | This is an option available on the VS1053, but it's not certain that time will allow for implementation
| System could integrate different keymapping via a GUI menu | COULD | This would be a fun and relatively unique feature, but it's not certain that time will allow for implementation
| System will not offer playback or looping | WON'T | This would be a really cool feature, and it's possible, but out of scope of this project. Writing it down so I don't burn out trying to get it implemented