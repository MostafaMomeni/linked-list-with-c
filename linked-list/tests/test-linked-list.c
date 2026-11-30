#include <stdio.h>
#include <assert.h>
#include "../src/linked_list.h"

// Test 1: Add item to empty list
void test_add_to_empty_list()
{
    struct Node* head = NULL;

    add_item(&head, 100);

    assert(head != NULL);
    assert(head->data == 100);
    assert(head->next == NULL);

    free_list(&head);

    printf("test_add_to_empty_list: PASSED\n");
}

// Test 2: Add multiple items
void test_add_multiple_items()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);
    add_item(&head, 30);

    assert(head->data == 10);
    assert(head->next->data == 20);
    assert(head->next->next->data == 30);
    assert(head->next->next->next == NULL);

    free_list(&head);

    printf("test_add_multiple_items: PASSED\n");
}

// Test 3: Remove first item
void test_remove_first_item()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);
    add_item(&head, 30);

    remove_item(&head, 10);

    assert(head != NULL);
    assert(head->data == 20);
    assert(head->next->data == 30);

    free_list(&head);

    printf("test_remove_first_item: PASSED\n");
}

// Test 4: Remove middle item
void test_remove_middle_item()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);
    add_item(&head, 30);

    remove_item(&head, 20);

    assert(head->data == 10);
    assert(head->next->data == 30);
    assert(head->next->next == NULL);

    free_list(&head);

    printf("test_remove_middle_item: PASSED\n");
}

// Test 5: Remove last item
void test_remove_last_item()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);

    remove_item(&head, 20);

    assert(head->data == 10);
    assert(head->next == NULL);

    free_list(&head);

    printf("test_remove_last_item: PASSED\n");
}

// Test 6: Remove item that does not exist
void test_remove_nonexistent_item()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);

    remove_item(&head, 50);

    assert(head->data == 10);
    assert(head->next->data == 20);
    assert(head->next->next == NULL);

    free_list(&head);

    printf("test_remove_nonexistent_item: PASSED\n");
}

// Test 7: Remove from empty list
void test_remove_from_empty_list()
{
    struct Node* head = NULL;

    remove_item(&head, 10);

    assert(head == NULL);

    printf("test_remove_from_empty_list: PASSED\n");
}

// Test 8: Free entire list
void test_free_list()
{
    struct Node* head = NULL;

    add_item(&head, 10);
    add_item(&head, 20);
    add_item(&head, 30);

    free_list(&head);

    assert(head == NULL);

    printf("test_free_list: PASSED\n");
}

// Test 9: Free empty list
void test_free_empty_list()
{
    struct Node* head = NULL;

    free_list(&head);

    assert(head == NULL);

    printf("test_free_empty_list: PASSED\n");
}

int main()
{
    printf("\nRunning Unit Tests...\n\n");

    test_add_to_empty_list();
    test_add_multiple_items();

    test_remove_first_item();
    test_remove_middle_item();
    test_remove_last_item();
    test_remove_nonexistent_item();
    test_remove_from_empty_list();

    test_free_list();
    test_free_empty_list();

    printf("\nAll tests completed successfully!\n");

    return 0;
}