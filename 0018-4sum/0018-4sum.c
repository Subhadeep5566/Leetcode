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

int **fourSum(int *nums, int numsSize, int target, int *returnSize, int **returnColumnSizes) {
    if (returnSize != NULL) {
        *returnSize = 0;
    }
    if (returnColumnSizes != NULL) {
        *returnColumnSizes = NULL;
    }
    if (nums == NULL || numsSize < 4 || returnSize == NULL || returnColumnSizes == NULL) {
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

    long long target_ll = (long long)target;

    for (int i = 0; i < numsSize - 3; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        long long min_i = (long long)nums[i] + nums[i + 1] + nums[i + 2] + nums[i + 3];
        if (min_i > target_ll) {
            break;
        }
        long long max_i = (long long)nums[i] + nums[numsSize - 1] + nums[numsSize - 2] + nums[numsSize - 3];
        if (max_i < target_ll) {
            continue;
        }

        for (int j = i + 1; j < numsSize - 2; j++) {
            if (j > i + 1 && nums[j] == nums[j - 1]) {
                continue;
            }

            long long min_j = (long long)nums[i] + nums[j] + nums[j + 1] + nums[j + 2];
            if (min_j > target_ll) {
                break;
            }
            long long max_j = (long long)nums[i] + nums[j] + nums[numsSize - 1] + nums[numsSize - 2];
            if (max_j < target_ll) {
                continue;
            }

            int left = j + 1;
            int right = numsSize - 1;

            while (left < right) {
                long long sum = (long long)nums[i] + nums[j] + nums[left] + nums[right];

                if (sum == target_ll) {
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

                    int *quad = (int *)malloc(4 * sizeof(int));
                    if (quad == NULL) {
                        free_partial(result, col_sizes, count);
                        return NULL;
                    }
                    quad[0] = nums[i];
                    quad[1] = nums[j];
                    quad[2] = nums[left];
                    quad[3] = nums[right];

                    result[count] = quad;
                    col_sizes[count] = 4;
                    count++;

                    int left_val = nums[left];
                    int right_val = nums[right];
                    while (left < right && nums[left] == left_val) {
                        left++;
                    }
                    while (left < right && nums[right] == right_val) {
                        right--;
                    }
                } else if (sum < target_ll) {
                    left++;
                } else {
                    right--;
                }
            }
        }
    }

    *returnSize = (int)count;
    *returnColumnSizes = col_sizes;
    return result;
}