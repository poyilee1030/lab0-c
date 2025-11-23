#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

/* Create an empty queue */
struct list_head *q_new()
{
    struct list_head *new_head = test_malloc(sizeof(struct list_head));
    if (!new_head)
        return NULL;
    new_head->next = new_head;
    new_head->prev = new_head;
    return new_head;
}

/* Free all storage used by queue */
void q_free(struct list_head *head)
{
    if (!head)
        return;

    element_t *entry, *safe;
    list_for_each_entry_safe(entry, safe, head, list) {
        list_del(&entry->list); /* Remove from list */
        q_release_element(entry);
    }
    free(head);
}

/* Insert an element at head of queue */
bool q_insert_head(struct list_head *head, char *s)
{
    if (!head || !s)
        return false;

    element_t *new_element = test_malloc(sizeof(element_t));
    if (!new_element)
        return false;

    new_element->value = test_strdup(s);
    if (!new_element->value) {
        test_free(new_element);
        return false;
    }

    list_add(&new_element->list, head);
    return true;
}

/* Insert an element at tail of queue */
bool q_insert_tail(struct list_head *head, char *s)
{
    if (!head || !s)
        return false;

    element_t *new_element = test_malloc(sizeof(element_t));
    if (!new_element)
        return false;

    new_element->value = test_strdup(s);
    if (!new_element->value) {
        test_free(new_element);
        return false;
    }

    list_add_tail(&new_element->list, head);
    return true;
}

/* Remove an element from head of queue */
element_t *q_remove_head(struct list_head *head, char *sp, size_t bufsize)
{
    if (!head || list_empty(head)) {
        return NULL;
    }

    element_t *element = list_first_entry(head, element_t, list);

    if (sp && bufsize > 0) {
        strncpy(sp, element->value, bufsize - 1);
        sp[bufsize - 1] = '\0';
    }

    list_del(&element->list);
    return element;
}

/* Remove an element from tail of queue */
element_t *q_remove_tail(struct list_head *head, char *sp, size_t bufsize)
{
    if (!head || list_empty(head)) {
        return NULL;
    }

    element_t *element = list_last_entry(head, element_t, list);

    if (sp && bufsize > 0) {
        strncpy(sp, element->value, bufsize - 1);
        sp[bufsize - 1] = '\0';
    }

    list_del(&element->list);
    return element;
}

/* Return number of elements in queue */
int q_size(struct list_head *head)
{
    if (!head || list_empty(head))
        return 0;

    int count = 0;
    struct list_head *node;
    list_for_each(node, head) {
        count++;
    }
    return count;
}

/* Delete the middle node in queue */
bool q_delete_mid(struct list_head *head)
{
    // https://leetcode.com/problems/delete-the-middle-node-of-a-linked-list/
    if (!head || list_empty(head)) {
        return false;
    }

    struct list_head *slow = head->next, *fast = head->next;

    // Move fast pointer two steps and slow pointer one step
    while (fast != head && fast->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // slow is now at the middle node
    list_del(slow);
    q_release_element(list_entry(slow, element_t, list));

    return true;
}

/* Delete all nodes that have duplicate string */
bool q_delete_dup(struct list_head *head)
{
    // https://leetcode.com/problems/remove-duplicates-from-sorted-list-ii/
    if (!head) {
        return false;
    }
    if (list_empty(head)) {
        return true;
    }

    struct list_head *node, *safe;
    bool is_dup = false;
    list_for_each_safe(node, safe, head) {
        element_t *current_entry = list_entry(node, element_t, list);
        // Check if the next node is a duplicate
        if (node->next != head) {
            const element_t *next_entry =
                list_entry(node->next, element_t, list);
            if (strcmp(current_entry->value, next_entry->value) == 0) {
                is_dup = true;
                list_del(node);
                q_release_element(current_entry);
            } else {
                if (is_dup) {
                    is_dup = false;
                    list_del(node);
                    q_release_element(current_entry);
                }
            }
        } else {
            // Last element
            if (is_dup) {
                is_dup = false;
                list_del(node);
                q_release_element(current_entry);
            }
        }
    }
    return true;
}

/* Swap every two adjacent nodes */
void q_swap(struct list_head *head)
{
    // https://leetcode.com/problems/swap-nodes-in-pairs/
    if (!head || list_empty(head) || list_is_singular(head)) {
        return;
    }

    struct list_head *node;
    for (node = head->next; node != head && node->next != head;
         node = node->next) {
        struct list_head *next_node = node->next;
        list_del(node);
        list_add(node, next_node);
    }
}

/* Reverse elements in queue */
void q_reverse(struct list_head *head)
{
    if (!head || list_empty(head)) {
        return;
    }

    struct list_head *node, *safe;
    list_for_each_safe(node, safe, head) {
        struct list_head *tmp = node->next;
        node->next = node->prev;
        node->prev = tmp;
    }

    // Swap head pointers
    struct list_head *tmp = head->next;
    head->next = head->prev;
    head->prev = tmp;
}

/* Reverse the nodes of the list k at a time */
void q_reverseK(struct list_head *head, int k)
{
    // https://leetcode.com/problems/reverse-nodes-in-k-group/
    if (!head || list_empty(head) || k <= 1) {
        return;
    }

    LIST_HEAD(reversed_groups);  // Temporary head to store reversed k-groups
    struct list_head *curr_segment_head =
        head->next;  // Start of current k-segment

    while (true) {
        struct list_head *k_end = curr_segment_head;
        int i;
        bool has_k_elements = true;
        // Find the k-th node in the current segment
        for (i = 0; i < k - 1; i++) {
            if (k_end == head ||
                k_end->next ==
                    head) {  // Not enough elements for a full k-group
                has_k_elements = false;
                break;
            }
            k_end = k_end->next;
        }

        if (!has_k_elements ||
            k_end == head) {  // Handle remaining elements (less than k)
            list_splice_tail_init(
                head, &reversed_groups);  // Append remaining elements to
                                          // reversed_groups
            break;
        }

        // Cut k elements from 'head' into a temporary sublist
        LIST_HEAD(sublist_head);
        list_cut_position(&sublist_head, head, k_end);

        // Reverse the sublist
        q_reverse(&sublist_head);

        // Splice the reversed sublist to the tail of 'reversed_groups'
        list_splice_tail_init(&sublist_head, &reversed_groups);

        curr_segment_head =
            head->next;  // Next segment starts from the new head->next
    }

    // Move all elements from 'reversed_groups' back to 'head'
    list_splice_init(&reversed_groups, head);
}

/* Sort elements of queue in ascending/descending order */
void q_sort(struct list_head *head, bool descend)
{
    if (!head || list_empty(head) || list_is_singular(head)) {
        return;
    }

    // Split the list into two halves
    struct list_head *slow = head, *fast = head->next;
    while (fast != head && fast->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }

    struct list_head right_half;
    INIT_LIST_HEAD(&right_half);

    // sever the list
    right_half.prev = head->prev;
    right_half.next = slow->next;
    head->prev->next = &right_half;
    slow->next->prev = &right_half;
    head->prev = slow;
    slow->next = head;

    // Recursively sort the two halves
    q_sort(head, descend);
    q_sort(&right_half, descend);

    // Merge the sorted halves
    struct list_head temp_head;
    INIT_LIST_HEAD(&temp_head);
    while (!list_empty(head) && !list_empty(&right_half)) {
        const element_t *left_entry = list_first_entry(head, element_t, list);
        const element_t *right_entry =
            list_first_entry(&right_half, element_t, list);

        bool comparison = strcmp(left_entry->value, right_entry->value) <= 0;
        if (descend ? !comparison : comparison) {
            list_move_tail(head->next, &temp_head);
        } else {
            list_move_tail(right_half.next, &temp_head);
        }
    }

    // Splice the remaining elements
    list_splice_tail_init(head, &temp_head);
    list_splice_tail_init(&right_half, &temp_head);

    // Move the sorted list back to the original head
    list_splice(&temp_head, head);
}

/* Remove every node which has a node with a strictly less value anywhere to
 * the right side of it */
int q_ascend(struct list_head *head)
{
    // https://leetcode.com/problems/remove-nodes-from-linked-list/
    if (!head || list_empty(head)) {
        return 0;
    }
    if (list_is_singular(head)) {
        return 1;
    }

    int count = 0;
    struct list_head *curr_node =
        head->prev;  // Start from the last actual element
    const char *min_val_on_right =
        NULL;  // Tracks the minimum value encountered from the right

    // Iterate from right to left until we reach the head sentinel
    while (curr_node != head) {
        element_t *curr_entry = list_entry(curr_node, element_t, list);
        struct list_head *prev_node =
            curr_node->prev;  // Store prev node before potential deletion

        // If min_val_on_right is not NULL (meaning we've processed at least one
        // element) AND the current element's value is strictly greater than the
        // minimum to its right
        if (min_val_on_right != NULL &&
            strcmp(curr_entry->value, min_val_on_right) > 0) {
            // Current element has a strictly less value to its right. Delete
            // it.
            list_del(curr_node);
            q_release_element(curr_entry);
        } else {
            // This element should be kept. Update min_val_on_right.
            min_val_on_right = curr_entry->value;
            count++;  // Increment count only for kept elements
        }
        curr_node =
            prev_node;  // Move to the previous element in the original order
    }
    return count;
}

/* Remove every node which has a node with a strictly greater value anywhere to
 * the right side of it */
int q_descend(struct list_head *head)
{
    // https://leetcode.com/problems/remove-nodes-from-linked-list/
    if (!head || list_empty(head)) {
        return 0;
    }
    if (list_is_singular(head)) {
        return 1;
    }

    int count = 0;
    struct list_head *curr_node =
        head->prev;  // Start from the last actual element
    const char *max_val_on_right =
        NULL;  // Tracks the maximum value encountered from the right

    // Iterate from right to left until we reach the head sentinel
    while (curr_node != head) {
        element_t *curr_entry = list_entry(curr_node, element_t, list);
        struct list_head *prev_node =
            curr_node->prev;  // Store prev node before potential deletion

        // If max_val_on_right is not NULL (meaning we've processed at least one
        // element) AND the current element's value is strictly less than the
        // maximum to its right
        if (max_val_on_right != NULL &&
            strcmp(curr_entry->value, max_val_on_right) < 0) {
            // Current element has a strictly greater value to its right. Delete
            // it.
            list_del(curr_node);
            q_release_element(curr_entry);
        } else {
            // This element should be kept. Update max_val_on_right.
            max_val_on_right = curr_entry->value;
            count++;  // Increment count only for kept elements
        }
        curr_node =
            prev_node;  // Move to the previous element in the original order
    }
    return count;
}

/* Merge all the queues into one sorted queue, which is in ascending/descending
 * order */
int q_merge(struct list_head *head, bool descend)
{
    // https://leetcode.com/problems/merge-k-sorted-lists/
    if (!head || list_empty(head) || list_is_singular(head)) {
        return 0;  // No merging needed if 0 or 1 queue in the chain
    }

    queue_contex_t *first_ctx = list_first_entry(head, queue_contex_t, chain);
    struct list_head *q1 = first_ctx->q;  // The target queue to merge into

    queue_contex_t *current_ctx, *safe_ctx;
    list_for_each_entry_safe(current_ctx, safe_ctx, head, chain) {
        if (current_ctx == first_ctx) {
            continue;  // Skip the first queue
        }

        struct list_head *q2 = current_ctx->q;
        if (!q2 || list_empty(q2)) {  // Skip empty queues
            continue;
        }

        LIST_HEAD(temp_merged_list);  // Temporary list to hold merged elements

        while (!list_empty(q1) && !list_empty(q2)) {
            const element_t *e1 = list_first_entry(q1, element_t, list);
            const element_t *e2 = list_first_entry(q2, element_t, list);

            bool comparison_result = strcmp(e1->value, e2->value) <
                                     0;  // True if e1 < e2 (ascending order)

            if (descend ? !comparison_result
                        : comparison_result) {  // If descend, take larger; else
                                                // take smaller
                list_move_tail(q1->next, &temp_merged_list);
            } else {
                list_move_tail(q2->next, &temp_merged_list);
            }
        }

        // Splice any remaining elements from q1 and q2 to temp_merged_list
        list_splice_tail_init(
            q1, &temp_merged_list);  // q1 becomes empty after this
        list_splice_tail_init(
            q2, &temp_merged_list);  // q2 becomes empty after this

        // Move all merged elements from temp_merged_list back to q1 (the target
        // queue)
        list_splice_init(&temp_merged_list, q1);

        // Make the merged-from queue (q2) a NULL-queue (as per problem
        // description) No, the instruction explicitly says "q_merge() is
        // responsible for making the queues to be NULL-queue, except the first
        // one." And "There is no need to free the 'queue_contex_t' and its
        // member 'q' since they will be released externally." So, we just need
        // to ensure current_ctx->q points to an empty list or NULL.
        // list_splice_tail_init already makes q1 and q2 empty lists, which is
        // what's expected. We ensure q2 is empty by list_splice_tail_init, and
        // the external will free current_ctx->q.
    }

    return q_size(q1);  // Return the size of the final merged queue
}
