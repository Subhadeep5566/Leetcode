#include <stddef.h>

static struct ListNode *merge_two(struct ListNode *l1, struct ListNode *l2) {
    if (l1 == NULL) {
        return l2;
    }
    if (l2 == NULL) {
        return l1;
    }

    struct ListNode dummy;
    dummy.val = 0;
    dummy.next = NULL;

    struct ListNode *tail = &dummy;

    while (l1 != NULL && l2 != NULL) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    tail->next = (l1 != NULL) ? l1 : l2;
    return dummy.next;
}

static struct ListNode *merge_range(struct ListNode **lists, int left, int right) {
    if (left > right) {
        return NULL;
    }
    if (left == right) {
        return lists[left];
    }

    int mid = left + (right - left) / 2;
    struct ListNode *l = merge_range(lists, left, mid);
    struct ListNode *r = merge_range(lists, mid + 1, right);
    return merge_two(l, r);
}

struct ListNode *mergeKLists(struct ListNode **lists, int listsSize) {
    if (lists == NULL || listsSize <= 0) {
        return NULL;
    }
    return merge_range(lists, 0, listsSize - 1);
}