# seven-segment-display

[![tests](https://github.com/ShreyasGaiki2409/seven-segment-display/actions/workflows/tests.yml/badge.svg)](https://github.com/ShreyasGaiki2409/seven-segment-display/actions/workflows/tests.yml)

A small C module that turns a text reading such as `"-12.5"` into seven-segment patterns for a MAX7219 display.

The conversion never touches hardware, so it can be tested on a PC without a board.

```c
uint8_t digits[4];
if (seg7_format("-12.5", digits, 4) == SEG7_OK) {
    /* digits = { 0x01, 0x30, 0xED, 0x5B }   shows "-12.5" */
}
```

## Behaviour

- The number is right-aligned, and unused digits on the left stay blank.
- The decimal point shares a position with its digit, so `-12.5` fits on four digits.
- Bad input (`"12a"`, `"1.2.3"`, `""`) and numbers that are too long return an error.
- On an error the output isn't changed, so the display keeps its last good value.
- C99, no dynamic memory, no floating point.

## Test

```
make test
```

21 checks cover the digits, alignment, exact fit, rejected input and writes past the end of the buffer. On every push they run a second time with address and undefined-behaviour checks.

## Arduino example

[`examples/max7219_demo`](examples/max7219_demo/max7219_demo.ino) drives one 8-digit module without a display library.

**It has not been tested on hardware yet.** Only the C module is tested.

## Background

I first drove MAX7219 displays from an Arduino in 2020, as a bachelor student. Those sketches mixed text handling with pin control, so a mistake only showed up on the board. This is a new version made in 2026, with AI coding assistants, that separates the two.

MIT licence.
