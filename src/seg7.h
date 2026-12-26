/* seg7: turn a text reading such as "-12.5" into seven-segment digit patterns.
 * C99, no dynamic memory, no hardware access: the same file runs on a PC and on an AVR. */
#ifndef SEG7_H
#define SEG7_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Bit order of the MAX7219 in no-decode mode: DP A B C D E F G (bit 7 to bit 0). */
#define SEG7_DP    0x80u
#define SEG7_MINUS 0x01u
#define SEG7_BLANK 0x00u

typedef enum {
    SEG7_OK = 0,
    SEG7_ERR_ARG,     /* NULL pointer or zero width */
    SEG7_ERR_FORMAT,  /* not a plain decimal number */
    SEG7_ERR_WIDTH    /* valid number, but it needs more digits */
} seg7_status;

/* Write `text` right-aligned into out[0..width-1]; out[0] is the leftmost digit.
 * Accepts: optional '-', at least one digit, at most one '.' placed after a digit.
 * On any error `out` is left unchanged, so the display keeps its last good value. */
seg7_status seg7_format(const char *text, uint8_t *out, size_t width);

/* Build the 16-bit word a MAX7219 expects: register address, then data. */
uint16_t seg7_max7219_word(uint8_t reg, uint8_t data);

#ifdef __cplusplus
}
#endif
#endif
