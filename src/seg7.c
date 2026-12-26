#include "seg7.h"

static const uint8_t DIGITS[10] = {
    0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70, 0x7F, 0x7B
};

seg7_status seg7_format(const char *text, uint8_t *out, size_t width)
{
    size_t cells = 0;   /* display positions needed; a '.' shares its digit's position */
    size_t length = 0;
    size_t i;
    int dots = 0;

    if (text == NULL || out == NULL || width == 0) {
        return SEG7_ERR_ARG;
    }

    /* Pass 1: check everything before touching the output. */
    for (; text[length] != '\0'; length++) {
        char c = text[length];
        if (c >= '0' && c <= '9') {
            cells++;
        } else if (c == '-' && length == 0) {
            cells++;
        } else if (c == '.' && dots == 0 && length > 0 && text[length - 1] != '-') {
            dots++;
        } else {
            return SEG7_ERR_FORMAT;
        }
    }
    if (length == 0 || (length == 1 && text[0] == '-')) {
        return SEG7_ERR_FORMAT;
    }
    if (cells > width) {
        return SEG7_ERR_WIDTH;
    }

    /* Pass 2: blank the left side, then write the number. */
    for (i = 0; i < width - cells; i++) {
        out[i] = SEG7_BLANK;
    }
    for (length = 0; text[length] != '\0'; length++) {
        char c = text[length];
        if (c == '.') {
            out[i - 1] = (uint8_t)(out[i - 1] | SEG7_DP);
        } else {
            out[i++] = (c == '-') ? (uint8_t)SEG7_MINUS : DIGITS[c - '0'];
        }
    }
    return SEG7_OK;
}

uint16_t seg7_max7219_word(uint8_t reg, uint8_t data)
{
    return (uint16_t)(((unsigned)(reg & 0x0Fu) << 8) | data);
}
