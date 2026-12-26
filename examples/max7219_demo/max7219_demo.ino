// Shows a few readings on one 8-digit MAX7219 module, using seg7 for the digit patterns.
// Copy src/seg7.c and src/seg7.h into this folder before opening it in the Arduino IDE.
// NOT TESTED ON HARDWARE.
#include "seg7.h"

const uint8_t PIN_DIN = 12, PIN_CLK = 11, PIN_LOAD = 10;
const uint8_t WIDTH = 8;

void sendWord(uint16_t word) {
  digitalWrite(PIN_LOAD, LOW);
  shiftOut(PIN_DIN, PIN_CLK, MSBFIRST, word >> 8);
  shiftOut(PIN_DIN, PIN_CLK, MSBFIRST, word & 0xFF);
  digitalWrite(PIN_LOAD, HIGH);  // the MAX7219 takes over the word on this edge
}

void show(const char *text) {
  uint8_t digits[WIDTH];
  if (seg7_format(text, digits, WIDTH) != SEG7_OK) {
    Serial.println(F("reading rejected"));
    return;  // keep the last good value
  }
  for (uint8_t i = 0; i < WIDTH; i++) {
    sendWord(seg7_max7219_word(WIDTH - i, digits[i]));  // digit register 8 is the leftmost
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_DIN, OUTPUT);
  pinMode(PIN_CLK, OUTPUT);
  pinMode(PIN_LOAD, OUTPUT);
  digitalWrite(PIN_LOAD, HIGH);
  sendWord(seg7_max7219_word(0x0F, 0));  // display test off
  sendWord(seg7_max7219_word(0x09, 0));  // no decode: we send raw segments
  sendWord(seg7_max7219_word(0x0B, 7));  // scan all 8 digits
  sendWord(seg7_max7219_word(0x0A, 8));  // medium brightness
  show("0");
  sendWord(seg7_max7219_word(0x0C, 1));  // leave shutdown mode
}

void loop() {
  const char *readings[] = {"12.5", "-3.75", "1234.5678", "12x"};
  for (const char *reading : readings) {
    show(reading);
    delay(1500);
  }
}
