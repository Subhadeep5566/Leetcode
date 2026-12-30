#include <stddef.h>

static int roman_value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default:  return 0;
    }
}

int romanToInt(const char *s) {
    if (s == NULL) {
        return 0;
    }

    int total = 0;
    for (size_t i = 0; s[i] != '\0'; i++) {
        int curr = roman_value(s[i]);
        int next = (s[i + 1] != '\0') ? roman_value(s[i + 1]) : 0;

        if (curr < next) {
            total -= curr;
        } else {
            total += curr;
        }
    }

    return total;
}