/* Host tests: no framework, exit code 1 on any failure. */
#include <stdio.h>
#include <string.h>
#include "../src/seg7.h"

static int checks, failures;

#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

static int shows(const char *text, size_t width, const uint8_t *expected)
{
    uint8_t out[10];
    memset(out, 0xAA, sizeof out);
    return seg7_format(text, out, width) == SEG7_OK
        && memcmp(out, expected, width) == 0
        && out[width] == 0xAA;               /* nothing written past the end */
}

static int rejects(const char *text, size_t width, seg7_status expected)
{
    uint8_t out[8], before[8];
    memset(out, 0xAA, sizeof out);
    memcpy(before, out, sizeof out);
    return seg7_format(text, out, width) == expected
        && memcmp(out, before, sizeof out) == 0;  /* output untouched on error */
}

int main(void)
{
    uint8_t out[4];
    const uint8_t all[10] = {0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70, 0x7F, 0x7B};
    const uint8_t aligned[4] = {0x00, 0x00, 0x33, 0x6D};
    const uint8_t decimal[4] = {0x00, 0x30, 0x6D | 0x80, 0x5B};
    const uint8_t negative[4] = {0x01, 0x30, 0x6D | 0x80, 0x5B};
    const uint8_t trailing[1] = {0x5B | 0x80};

    CHECK(shows("0123456", 7, all));
    CHECK(shows("789", 3, all + 7));
    CHECK(shows("42", 4, aligned));
    CHECK(shows("12.5", 4, decimal));      /* the dot needs no digit of its own */
    CHECK(shows("-12.5", 4, negative));    /* exact fit */
    CHECK(shows("5.", 1, trailing));

    CHECK(rejects("12345", 4, SEG7_ERR_WIDTH));
    CHECK(rejects("-1234", 4, SEG7_ERR_WIDTH));
    CHECK(rejects("", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("-", 4, SEG7_ERR_FORMAT));
    CHECK(rejects(".", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("-.5", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("1.2.3", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("1-2", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("12a", 4, SEG7_ERR_FORMAT));
    CHECK(rejects(" 12", 4, SEG7_ERR_FORMAT));
    CHECK(rejects("12", 0, SEG7_ERR_ARG));
    CHECK(seg7_format(NULL, out, 4) == SEG7_ERR_ARG);
    CHECK(seg7_format("1", NULL, 4) == SEG7_ERR_ARG);

    CHECK(seg7_max7219_word(0x01, 0x7E) == 0x017E);
    CHECK(seg7_max7219_word(0xFC, 0x01) == 0x0C01);  /* upper address bits are "don't care" */

    printf("%d checks, %d failed\n", checks, failures);
    return failures != 0;
}
