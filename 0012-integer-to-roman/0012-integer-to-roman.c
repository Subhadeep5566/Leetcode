#include <stdlib.h>
#include <string.h>

char *intToRoman(int num) {
    static const int values[] = {
        1000, 900, 500, 400,
        100,  90,  50,  40,
        10,   9,   5,   4,
        1
    };
    static const char *symbols[] = {
        "M",  "CM", "D",  "CD",
        "C",  "XC", "L",  "XL",
        "X",  "IX", "V",  "IV",
        "I"
    };

    // Max length for 1 <= num <= 3999 is 15 ("MMMDCCCLXXXVIII" = 3888) + '\0'
    char *result = (char *)malloc(16);
    if (result == NULL) {
        return NULL;
    }

    size_t pos = 0;
    size_t count = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < count && num > 0; i++) {
        while (num >= values[i]) {
            const char *sym = symbols[i];
            size_t len = strlen(sym);
            memcpy(result + pos, sym, len);
            pos += len;
            num -= values[i];
        }
    }

    result[pos] = '\0';
    return result;
}