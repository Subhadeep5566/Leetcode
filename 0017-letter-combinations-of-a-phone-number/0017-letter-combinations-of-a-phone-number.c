#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static const char *KEYPAD[10] = {
    "",      // 0
    "",      // 1
    "abc",   // 2
    "def",   // 3
    "ghi",   // 4
    "jkl",   // 5
    "mno",   // 6
    "pqrs",  // 7
    "tuv",   // 8
    "wxyz"   // 9
};

static void backtrack(const char *digits, size_t len, size_t idx,
                      char *current, char **result, size_t *count, int *failed) {
    if (*failed) {
        return;
    }

    if (idx == len) {
        char *entry = (char *)malloc(len + 1);
        if (entry == NULL) {
            *failed = 1;
            return;
        }
        memcpy(entry, current, len + 1);
        result[*count] = entry;
        (*count)++;
        return;
    }

    int d = digits[idx] - '0';
    const char *letters = KEYPAD[d];
    size_t letters_len = strlen(letters);

    for (size_t i = 0; i < letters_len; i++) {
        current[idx] = letters[i];
        backtrack(digits, len, idx + 1, current, result, count, failed);
        if (*failed) {
            return;
        }
    }
}

char **letterCombinations(char *digits, int *returnSize) {
    if (returnSize != NULL) {
        *returnSize = 0;
    }
    if (digits == NULL || digits[0] == '\0' || returnSize == NULL) {
        return NULL;
    }

    size_t len = strlen(digits);
    size_t total = 1;

    for (size_t i = 0; i < len; i++) {
        if (digits[i] < '2' || digits[i] > '9') {
            return NULL;
        }
        int d = digits[i] - '0';
        total *= strlen(KEYPAD[d]);
    }

    char **result = (char **)malloc(total * sizeof(char *));
    char *current = (char *)malloc(len + 1);
    if (result == NULL || current == NULL) {
        free(result);
        free(current);
        return NULL;
    }
    current[len] = '\0';

    size_t count = 0;
    int failed = 0;
    backtrack(digits, len, 0, current, result, &count, &failed);
    free(current);

    if (failed) {
        for (size_t i = 0; i < count; i++) {
            free(result[i]);
        }
        free(result);
        return NULL;
    }

    *returnSize = (int)count;
    return result;
}