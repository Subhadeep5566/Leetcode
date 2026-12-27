#include <stdlib.h>
#include <string.h>

char *convert(char *s, int numRows) {
    if (!s) {
        return NULL;
    }

    int n = (int)strlen(s);
    if (numRows <= 1 || numRows >= n) {
        char *copy = malloc((size_t)n + 1);
        if (!copy) {
            return NULL;
        }
        memcpy(copy, s, (size_t)n + 1);
        return copy;
    }

    char *result = malloc((size_t)n + 1);
    if (!result) {
        return NULL;
    }

    int cycle = 2 * numRows - 2;
    int pos = 0;

    for (int row = 0; row < numRows; row++) {
        for (int i = row; i < n; i += cycle) {
            result[pos++] = s[i];

            int diag = i + cycle - 2 * row;
            if (row > 0 && row < numRows - 1 && diag < n) {
                result[pos++] = s[diag];
            }
        }
    }

    result[pos] = '\0';
    return result;
}