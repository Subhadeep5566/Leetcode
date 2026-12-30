#include <stddef.h>

struct ListNode *swapPairs(struct ListNode *head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    struct ListNode dummy;
    dummy.val = 0;
    dummy.next = head;

    struct ListNode *prev = &dummy;

    while (prev->next != NULL && prev->next->next != NULL) {
        struct ListNode *first = prev->next;
        struct ListNode *second = first->next;

        // Swap first and second by rewiring pointers
        first->next = second->next;
        second->next = first;
        prev->next = second;

        // Advance prev to the tail of the swapped pair
        prev = first;
    }

    return dummy.next;
}