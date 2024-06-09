/*
  Shamelessly ripped off of code
  by Tom Igoe & Jed Roach
  and
  modified 27 Nov 2015
  by Arturo Guadalupi

  The example code I stole from is in the public domain.

  Glenn I'm so sorry if you're reading this, there's a LOT of spaghetti below

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/MultiSerialMega
*/
#include <stdint.h>

#define CMD1_LEN        ((int) 3u)
#define CMD2_LEN        ((int) 2u)
#define DATA1_PASS      ((uint8_t) 0x03)
#define DATA2_PASS      ((uint8_t) 0x07)
#define UART4_TEST_BYTE ((uint8_t) 0xEF)
#define BUF_SIZE        ((size_t) 10)

const uint8_t test_cmd1[]   = {0x80, 0x01, 0x02};
const uint8_t test_cmd2[]   = {0xC0, 0x30};
const uint8_t set_bank[]    = {0xB1, 0x00, 0x79};
const uint8_t instr_cmd[]   = {0xC2, 0x45};
const uint8_t noteon_cmd[]  = {0x93, 0x18, 0x0A};
const uint8_t noteoff_cmd[] = {0x84, 0x19, 0x0B};
const uint8_t volume_cmd[]  = {0xB5, 0x07, 0x0C};

void setup() {
  // initialize both serial ports:
  Serial.begin(115200);
  Serial1.begin(31250);
}

void loop() {

  bool debug_flag = false;
  bool uart4_pass = false;
  uint8_t test_cmd1_result = 0;
  uint8_t test_cmd2_result = 0;
  uint8_t set_bank_result = 0;
  uint8_t set_instr_result = 0;
  uint8_t noteon_result = 0;
  uint8_t noteoff_result = 0;
  uint8_t volume_result = 0;

  // handle serial input
  if (Serial1.available()) {
    
    uint8_t in_buf[BUF_SIZE]  = {0};
    int bytes_read = 0;

    // read chunk of bytes and print out how many
    bytes_read = Serial1.readBytes(in_buf, BUF_SIZE);
    Serial.print("Number of bytes read: ");
    Serial.println(bytes_read);
    
    // Show me the bytes you read
    // if you found a special byte, flag it
    for (int index = 0; index < bytes_read; index++) {

      uint8_t byte = (uint8_t) in_buf[index];
      Serial.println(byte, HEX);

      if (byte == UART4_TEST_BYTE) {
        uart4_pass = true;
      }

      if (byte == test_cmd1[index]) {
        test_cmd1_result |= bit(index);
      }

      if (byte == test_cmd2[index]) {
        test_cmd2_result |= bit(index);
      }

      if (byte == set_bank[index]) {
        set_bank_result |= bit(index);
      }

      if (byte == instr_cmd[index]) {
        set_instr_result |= bit(index);
      }

      if (byte == noteon_cmd[index]) {
        noteon_result |= bit(index);
      }

      if (byte == noteoff_cmd[index]) {
        noteoff_result |= bit(index);
      }

      if (byte == volume_cmd[index]) {
        volume_result |= bit(index);
      }

    }

  }

  // handle returning bytes

  // if the UART4 character was found, send the same character back to confirm test passed
  if (uart4_pass) {
    Serial.println("UART4 byte received");
    Serial.println("Sending UART4 byte back");
    int bytes_written = Serial1.write(UART4_TEST_BYTE);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (test_cmd1_result == DATA2_PASS) {
    Serial.println("Two data MIDI command received");
    Serial.println("Sending DATA2_PASS byte back");
    int bytes_written = Serial1.write(DATA2_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (test_cmd2_result == DATA1_PASS) {
    Serial.println("One data MIDI command received");
    Serial.println("Sending DATA1_PASS byte back");
    int bytes_written = Serial1.write(DATA1_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (set_bank_result == DATA2_PASS) {
    Serial.println("Set bank command received!");
    Serial.println("Sending DATA2_PASS byte back");
    int bytes_written = Serial1.write(DATA2_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (set_instr_result == DATA1_PASS) {
    Serial.println("Set instrument command received");
    Serial.println("Sending DATA1_PASS byte back");
    int bytes_written = Serial1.write(DATA1_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (noteon_result == DATA2_PASS) {
    Serial.println("Note on command received");
    Serial.println("Sending DATA2_PASS byte back");
    int bytes_written = Serial1.write(DATA2_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (noteoff_result == DATA2_PASS) {
    Serial.println("Note off command received");
    Serial.println("Sending DATA2_PASS byte back");
    int bytes_written = Serial1.write(DATA2_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  if (volume_result == DATA2_PASS) {
    Serial.println("Set volume command received");
    Serial.println("Sending DATA2_PASS byte back");
    int bytes_written = Serial1.write(DATA2_PASS);
    Serial.print("Number of bytes written: ");
    Serial.println(bytes_written);
  }

  delay(10);

}
