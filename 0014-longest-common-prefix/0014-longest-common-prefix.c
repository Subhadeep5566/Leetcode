#include <stddef.h>
#include <stdlib.h>
#include <string.h>

char *longestCommonPrefix(char **strs, int strsSize) {
    if (strs == NULL || strsSize <= 0 || strs[0] == NULL) {
        char *empty = (char *)malloc(1);
        if (empty != NULL) {
            empty[0] = '\0';
        }
        return empty;
    }

    size_t prefix_len = 0;

    while (strs[0][prefix_len] != '\0') {
        char c = strs[0][prefix_len];

        for (int j = 1; j < strsSize; j++) {
            if (strs[j] == NULL || strs[j][prefix_len] != c) {
                goto done;
            }
        }
        prefix_len++;
    }

done: {
        char *result = (char *)malloc(prefix_len + 1);
        if (result == NULL) {
            return NULL;
        }
        if (prefix_len > 0) {
            memcpy(result, strs[0], prefix_len);
        }
        result[prefix_len] = '\0';
        return result;
    }
}