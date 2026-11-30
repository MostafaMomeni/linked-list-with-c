#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"


void add_item(struct Node** head, int value)
{
    struct Node* new_node = malloc(sizeof(struct Node));

    if (new_node == NULL)
        return;

    new_node->data = value;
    new_node->next = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        printf("add successfully \n");

        return;
    }

    struct Node* current = *head;

    while (current->next != NULL)
    {
        current = current->next;
    }

    printf("add successfully \n");
    current->next = new_node;
}

void remove_item(struct Node** head, int value)
{
    struct Node* current = *head;
    struct Node* previous = NULL;

    while (current != NULL && current->data != value)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return;

    if (previous == NULL)
    {
        *head = current->next;
    }
    else
    {
        previous->next = current->next;
    }

    free(current);
    printf("remove successfully \n");
}

void free_list(struct Node** head)
{
    struct Node* current = *head;

    while (current != NULL)
    {
        struct Node* temp = current;

        current = current->next;

        free(temp);
    }

    *head = NULL;
    printf("clear successfully \n");
}

