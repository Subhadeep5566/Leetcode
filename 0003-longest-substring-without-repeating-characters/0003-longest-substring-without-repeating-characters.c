int lengthOfLongestSubstring(char* s) {
    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    int last_seen[256];
    for (int i = 0; i < 256; i++) {
        last_seen[i] = -1;
    }

    int left = 0;
    int max_len = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        unsigned char ch = (unsigned char)s[right];

        if (last_seen[ch] >= left) {
            left = last_seen[ch] + 1;
        }

        last_seen[ch] = right;

        int current_len = right - left + 1;
        if (current_len > max_len) {
            max_len = current_len;
        }
    }

    return max_len;
}