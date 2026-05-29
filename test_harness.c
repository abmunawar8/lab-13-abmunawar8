/*
 * test_harness.c
 *
 *
 * Compilation command:
 * gcc -Wall -Wextra lab9.c test_harness.c -o lab_test
 */

#include <stdio.h>
#include <stdlib.h>

/* --- Struct Definition (Must match lab9.c) --- */
typedef struct node {
    int val;
    struct node *next;
} node;

/* --- Function Prototypes (Implemented by student in lab9.c) --- */
node *merge_sorted_lists(node *list1, node *list2);
void insertion_sort_descending(node **head);
int search_rotated(int arr[], int n, int target);

/* --- Helper Functions for Testing --- */

/* Creates a linked list from an array */
node* create_list(int arr[], int n) {
    if (n == 0)
        return nullptr;
    node *head = malloc(sizeof(node));
    head->val = arr[0];
    node *curr = head;
    for (int i = 1; i < n; i++) {
        curr->next = malloc(sizeof(node));
        curr = curr->next;
        curr->val = arr[i];
    }
    curr->next = nullptr;
    return head;
}

/* Checks if a linked list matches an array values */
int verify_list(node *head, int expected[], int n) {
    for (int i = 0; i < n; i++) {
        if (head == nullptr)
            return 0; // List too short
        if (head->val != expected[i]) return 0; // Value mismatch
        head = head->next;
    }
    if (head != nullptr)
        return 0; // List too long
    return 1;
}

/* Frees memory of a list */
void free_list(node *head) {
    while (head) {
        node *tmp = head;
        head = head->next;
        free(tmp);
    }
}

/* --- Test Cases --- */

void test_merge() {
    printf("--- Challenge 1: Merge Sorted Lists ---\n");

    // Test 1: Basic Merge
    int a1[] = {1, 3, 5};
    int a2[] = {2, 4, 6};
    int exp1[] = {1, 2, 3, 4, 5, 6};
    node *l1 = create_list(a1, 3);
    node *l2 = create_list(a2, 3);
    node *res = merge_sorted_lists(l1, l2);
    if (verify_list(res, exp1, 6))
        printf("Test 1 (Basic): PASS\n");
    else
        printf("Test 1 (Basic): FAIL\n");
    free_list(res); // Note: merge uses existing nodes, so one free clears both.
}

void test_sort() {
    printf("--- Challenge 2: Descending Insertion Sort ---\n");

    // Test 1: Random Order
    int arr1[] = {3, 1, 4, 2};
    int exp1[] = {4, 3, 2, 1};
    node *head1 = create_list(arr1, 4);
    insertion_sort_descending(&head1);
    if (verify_list(head1, exp1, 4))
        printf("Test 1 (Random): PASS\n");
    else
        printf("Test 1 (Random): FAIL\n");
    free_list(head1);
}

void test_search() {
    printf("--- Challenge 3: Search Rotated Array ---\n");

    int arr1[] = {4, 5, 6, 7, 0, 1, 2};
    if (search_rotated(arr1, 7, 0) == 4)
        printf("Test 1 (Pivot): PASS\n");
    else
        printf("Test 1 (Pivot): FAIL\n");
}

int main() {
    test_merge();
    test_sort();
    test_search();
    return 0;
}