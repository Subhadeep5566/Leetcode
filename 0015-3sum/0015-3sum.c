#include <stddef.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static void free_partial(int **result, int *col_sizes, size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(result[i]);
    }
    free(result);
    free(col_sizes);
}

int **threeSum(int *nums, int numsSize, int *returnSize, int **returnColumnSizes) {
    if (returnSize != NULL) {
        *returnSize = 0;
    }
    if (returnColumnSizes != NULL) {
        *returnColumnSizes = NULL;
    }
    if (nums == NULL || numsSize < 3 || returnSize == NULL || returnColumnSizes == NULL) {
        return NULL;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), cmp_int);

    size_t capacity = 16;
    size_t count = 0;

    int **result = (int **)malloc(capacity * sizeof(int *));
    int *col_sizes = (int *)malloc(capacity * sizeof(int));
    if (result == NULL || col_sizes == NULL) {
        free(result);
        free(col_sizes);
        return NULL;
    }

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) {
            break;
        }
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + (long long)nums[left] + (long long)nums[right];

            if (sum == 0) {
                if (count == capacity) {
                    size_t new_cap = capacity * 2;
                    int **new_res = (int **)realloc(result, new_cap * sizeof(int *));
                    if (new_res == NULL) {
                        free_partial(result, col_sizes, count);
                        return NULL;
                    }
                    result = new_res;

                    int *new_cols = (int *)realloc(col_sizes, new_cap * sizeof(int));
                    if (new_cols == NULL) {
                        free_partial(result, col_sizes, count);
                        return NULL;
                    }
                    col_sizes = new_cols;
                    capacity = new_cap;
                }

                int *triplet = (int *)malloc(3 * sizeof(int));
                if (triplet == NULL) {
                    free_partial(result, col_sizes, count);
                    return NULL;
                }
                triplet[0] = nums[i];
                triplet[1] = nums[left];
                triplet[2] = nums[right];

                result[count] = triplet;
                col_sizes[count] = 3;
                count++;

                int left_val = nums[left];
                int right_val = nums[right];
                while (left < right && nums[left] == left_val) {
                    left++;
                }
                while (left < right && nums[right] == right_val) {
                    right--;
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnSize = (int)count;
    *returnColumnSizes = col_sizes;
    return result;
}