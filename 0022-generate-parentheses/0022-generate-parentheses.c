#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static size_t catalan_count(int n) {
    unsigned long long num = 1;
    unsigned long long den = 1;

    for (int i = 1; i <= n; i++) {
        num *= (unsigned long long)(n + i);
        den *= (unsigned long long)i;
    }

    return (size_t)(num / (den * (unsigned long long)(n + 1)));
}

static void backtrack(int n, int open, int close, size_t pos,
                      char *current, char **result, size_t *count, int *failed) {
    if (*failed) {
        return;
    }

    if (pos == (size_t)(2 * n)) {
        char *entry = (char *)malloc((size_t)(2 * n) + 1);
        if (entry == NULL) {
            *failed = 1;
            return;
        }
        memcpy(entry, current, (size_t)(2 * n) + 1);
        result[*count] = entry;
        (*count)++;
        return;
    }

    if (open < n) {
        current[pos] = '(';
        backtrack(n, open + 1, close, pos + 1, current, result, count, failed);
        if (*failed) {
            return;
        }
    }

    if (close < open) {
        current[pos] = ')';
        backtrack(n, open, close + 1, pos + 1, current, result, count, failed);
    }
}

char **generateParenthesis(int n, int *returnSize) {
    if (returnSize != NULL) {
        *returnSize = 0;
    }
    if (n <= 0 || returnSize == NULL) {
        return NULL;
    }

    size_t total = catalan_count(n);
    size_t str_len = (size_t)(2 * n);

    char **result = (char **)malloc(total * sizeof(char *));
    char *current = (char *)malloc(str_len + 1);
    if (result == NULL || current == NULL) {
        free(result);
        free(current);
        return NULL;
    }
    current[str_len] = '\0';

    size_t count = 0;
    int failed = 0;
    backtrack(n, 0, 0, 0, current, result, &count, &failed);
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