#include <limits.h>
#include <stddef.h>

int myAtoi(const char *s) {
    if (s == NULL) {
        return 0;
    }

    size_t i = 0;

    // 1. Skip leading spaces
    while (s[i] == ' ') {
        i++;
    }

    // 2. Determine sign
    int sign = 1;
    if (s[i] == '-' || s[i] == '+') {
        if (s[i] == '-') {
            sign = -1;
        }
        i++;
    }

    // 3. Convert digits with 32-bit overflow clamping
    int result = 0;
    int limit_digit = INT_MAX % 10; // 7 for 32-bit int

    while (s[i] >= '0' && s[i] <= '9') {
        int digit = s[i] - '0';

        if (result > INT_MAX / 10 ||
            (result == INT_MAX / 10 && digit > limit_digit)) {
            return (sign == 1) ? INT_MAX : INT_MIN;
        }

        // -2147483648 has 8 in the ones place, one above INT_MAX % 10
        if (sign == -1 && result == INT_MAX / 10 && digit == limit_digit + 1) {
            return INT_MIN;
        }

        result = result * 10 + digit;
        i++;
    }

    return (sign == 1) ? result : -result;
}