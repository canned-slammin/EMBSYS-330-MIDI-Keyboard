/*
  Shamelessly ripped off of code
  by Tom Igoe & Jed Roach
  and
  modified 27 Nov 2015
  by Arturo Guadalupi

  The example code I stole from is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/MultiSerialMega
*/

#define UART4_TEST_CHAR ('S')

#define ALL_IO_ON       ('T')
#define ALL_IO_OFF      ('U')
#define IO_BEEF         ('V')



void setup() {
  // initialize both serial ports:
  Serial.begin(115200);
  Serial1.begin(31250);
}

void loop() {

  Serial.flush();
  Serial1.flush();

  char in_byte = 0;
  char out_byte = 0;
  
  if (Serial1.available()) {

    // read from port 1, send to port 0:
    in_byte = Serial1.read();
    Serial.write(in_byte);

    // if it's the uart4 test character, send it on back
    if (in_byte == UART4_TEST_CHAR) {
      Serial1.write(in_byte);
    }

    // if it's a MIDI test character, guess what? send it back

    // if it's a request to turn off all the IO, turn off all the IO

    // if it's a request to turn on all the IO, turn on all the IO

    // if it's a request to write 0xBEEF with the IO, write 0xBEEF with the IO


  }

}
