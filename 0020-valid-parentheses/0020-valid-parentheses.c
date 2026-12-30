#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

bool isValid(const char *s) {
    if (s == NULL) {
        return false;
    }

    size_t len = strlen(s);
    if (len == 0) {
        return true;
    }
    if (len % 2 != 0) {
        return false;
    }

    char *stack = (char *)malloc(len + 1);
    if (stack == NULL) {
        return false;
    }

    size_t top = 0;
    bool valid = true;

    for (size_t i = 0; i < len; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[top++] = c;
        } else {
            if (top == 0) {
                valid = false;
                break;
            }
            char open = stack[--top];
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{')) {
                valid = false;
                break;
            }
        }
    }

    if (valid && top != 0) {
        valid = false;
    }

    free(stack);
    return valid;
}