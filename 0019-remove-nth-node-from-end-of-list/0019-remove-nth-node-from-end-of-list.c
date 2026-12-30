#include <stddef.h>
#include <stdlib.h>

struct ListNode *removeNthFromEnd(struct ListNode *head, int n) {
    if (head == NULL || n <= 0) {
        return head;
    }

    struct ListNode dummy;
    dummy.val = 0;
    dummy.next = head;

    struct ListNode *fast = &dummy;
    struct ListNode *slow = &dummy;

    for (int i = 0; i <= n; i++) {
        if (fast == NULL) {
            return head;
        }
        fast = fast->next;
    }

    while (fast != NULL) {
        fast = fast->next;
        slow = slow->next;
    }

    struct ListNode *target = slow->next;
    if (target != NULL) {
        slow->next = target->next;
        free(target);
    }

    return dummy.next;
}