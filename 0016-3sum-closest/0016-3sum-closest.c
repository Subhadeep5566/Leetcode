#include <stddef.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int threeSumClosest(int *nums, int numsSize, int target) {
    if (nums == NULL || numsSize < 3) {
        return 0;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), cmp_int);

    long long closest = (long long)nums[0] + (long long)nums[1] + (long long)nums[2];
    long long target_ll = (long long)target;

    for (int i = 0; i < numsSize - 2; i++) {
        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + (long long)nums[left] + (long long)nums[right];

            if (sum == target_ll) {
                return (int)sum;
            }

            long long diff_sum = sum - target_ll;
            long long diff_closest = closest - target_ll;
            if (diff_sum < 0) {
                diff_sum = -diff_sum;
            }
            if (diff_closest < 0) {
                diff_closest = -diff_closest;
            }

            if (diff_sum < diff_closest) {
                closest = sum;
            }

            if (sum < target_ll) {
                left++;
            } else {
                right--;
            }
        }
    }

    return (int)closest;
}