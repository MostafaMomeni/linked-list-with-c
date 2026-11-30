#ifndef LINKED_LIST_H
#define LINKED_LIST_H

struct Node
{
    int data;
    struct Node* next;
};

void add_item(struct Node** head, int value);

void remove_item(struct Node** head, int value);

void free_list(struct Node** head);

#endif