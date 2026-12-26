#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    if (returnSize != NULL) {
        *returnSize = 0;
    }

    if (nums == NULL || numsSize < 2 || returnSize == NULL) {
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        for (int j = i + 1; j < numsSize; j++) {
            if ((long long)nums[i] + (long long)nums[j] == (long long)target) {
                int* result = malloc(2 * sizeof(*result));
                if (result == NULL) {
                    return NULL;
                }
                result[0] = i;
                result[1] = j;
                *returnSize = 2;
                return result;
            }
        }
    }

    return NULL;
}