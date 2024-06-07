/*
  Shamelessly ripped off of code
  by Tom Igoe & Jed Roach
  and
  modified 27 Nov 2015
  by Arturo Guadalupi

  The example code I stole from is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/MultiSerialMega
*/

#define TEST_CHAR ('S')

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

  // read from port 1, send to port 0:
  // if it's the test byte, send it on back
  if (Serial1.available()) {
    in_byte = Serial1.read();
    Serial.write(in_byte);
    if (in_byte == TEST_CHAR) {
      Serial1.write(in_byte);
    }
  }

}
