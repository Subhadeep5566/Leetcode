#include <stdbool.h>
#include <stddef.h>
#include <string.h>

bool isMatch(const char *s, const char *p) {
    if (s == NULL || p == NULL) {
        return false;
    }

    size_t m = strlen(s);
    size_t n = strlen(p);

    // dp[i][j] = true if s[0..i-1] matches p[0..j-1]
    bool dp[m + 1][n + 1];
    memset(dp, 0, sizeof(dp));

    dp[0][0] = true;

    // Handle patterns like a*, a*b*, .* matching an empty prefix of s
    for (size_t j = 2; j <= n; j++) {
        if (p[j - 1] == '*') {
            dp[0][j] = dp[0][j - 2];
        }
    }

    for (size_t i = 1; i <= m; i++) {
        for (size_t j = 1; j <= n; j++) {
            if (p[j - 1] == '*') {
                // 0 occurrences of p[j-2]
                bool zero_match = (j >= 2) ? dp[i][j - 2] : false;

                // 1 or more occurrences of p[j-2]
                bool multi_match = false;
                if (j >= 2 && (p[j - 2] == '.' || p[j - 2] == s[i - 1])) {
                    multi_match = dp[i - 1][j];
                }

                dp[i][j] = zero_match || multi_match;
            } else if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            }
        }
    }

    return dp[m][n];
}