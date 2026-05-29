typedef struct node {
    int val;
    struct node *next;
} node;

node *merge_sorted_lists(node *list1, node *list2)
{
    node dummy;
    node *tail = &dummy;
    dummy.next = nullptr;

    while (list1 && list2) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }

    tail->next = list1 ? list1 : list2;

    return dummy.next;
}

void insertion_sort_descending(node **head)
{
    if (!*head || !(*head)->next) return;

    node *sorted = nullptr;
    node *curr   = *head;

    while (curr) {
        node *next = curr->next;

        if (!sorted || curr->val >= sorted->val) {
            curr->next = sorted;
            sorted = curr;
        } else {
            node *temp = sorted;
            while (temp->next && temp->next->val > curr->val) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    *head = sorted;
}

int search_rotated(int arr[], int n, int target)
{
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
            return mid;

        if (arr[low] <= arr[mid]) {
            if (target >= arr[low] && target < arr[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            if (target > arr[mid] && target <= arr[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}