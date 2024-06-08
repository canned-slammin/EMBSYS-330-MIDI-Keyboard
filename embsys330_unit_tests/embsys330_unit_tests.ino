/*
  Shamelessly ripped off of code
  by Tom Igoe & Jed Roach
  and
  modified 27 Nov 2015
  by Arturo Guadalupi

  The example code I stole from is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/MultiSerialMega
*/
#include <stdint.h>

#define BUF_SIZE        ((size_t) 10)

#define UART4_TEST_BYTE ((uint8_t)  0xEF)
#define GPIO_TX_FLAG    (15)
#define GPIO_RX_FLAG    (14)

void setup() {
  // initialize both serial ports:
  Serial.begin(115200);
  Serial1.begin(31250);
}

void loop() {

  bool uart4_pass = false;
  uint8_t out_byte = 0;

  // handle serial input
  if (Serial1.available()) {
    
    uint8_t in_buf[BUF_SIZE]  = {0};
    int bytes_read = 0;

    // read chunk of bytes and print out how many
    bytes_read = Serial1.readBytes(in_buf, BUF_SIZE);
    Serial.print("Number of bytes read:");
    Serial.println(bytes_read);
    
    // Show me the bytes you read
    // if you found a special byte, flag it
    for (int index = 0; index < bytes_read; index++) {

      uint8_t byte = (uint8_t) in_buf[index];

      if (byte == UART4_TEST_BYTE) {
        out_byte = byte;
        uart4_pass = true;
        // turn on GPIO
      }

      Serial.println(byte, HEX);
    }

  }

  // handle returning bytes

  // if the UART4 character was found, send the same character back to confirm test passed
  if (uart4_pass) {
    Serial.println("Sending UART4 byte back");
    int bytes_written = Serial1.write(out_byte);
    Serial.print("Bytes written:");
    Serial.println(bytes_written);
  }

  delay(10);

}
