#include <stdlib.h>
#include <string.h>

static void expand(const char *s, int n, int left, int right, int *best_start, int *best_len) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        left--;
        right++;
    }
    int len = right - left - 1;
    if (len > *best_len) {
        *best_len = len;
        *best_start = left + 1;
    }
}

char *longestPalindrome(char *s) {
    if (!s) {
        return NULL;
    }

    int n = (int)strlen(s);
    if (n == 0) {
        char *empty = malloc(1);
        if (empty) {
            empty[0] = '\0';
        }
        return empty;
    }

    int best_start = 0;
    int best_len = 1;

    for (int i = 0; i < n; i++) {
        expand(s, n, i, i, &best_start, &best_len);     /* odd-length */
        expand(s, n, i, i + 1, &best_start, &best_len); /* even-length */
    }

    char *ans = malloc((size_t)best_len + 1);
    if (!ans) {
        return NULL;
    }

    memcpy(ans, s + best_start, (size_t)best_len);
    ans[best_len] = '\0';
    return ans;
}