#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node* next;
};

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

int main()
{
    struct Node* head = NULL;

    int input = -2;

    printf("Enter 0 to quit \n");
    printf("Enter 1 to add item \n");
    printf("Enter 2 to remove item \n");
    printf("Enter 3 to clear list \n");
    printf("Enter 4 to show list \n");
    printf("Enter -1 to back to menu \n");

    while (input != 0)
    {
        printf("input:");
        scanf("%d", &input);

        if (input == 1)
        {
            int value;
            printf("Enter data to add: ");
            scanf("%d", &value);
            add_item(&head, value);
        }
        else if (input == 2)
        {
            int value;
            printf("Enter data to remove: ");
            scanf("%d", &value);
            remove_item(&head, value);
        }
        else if (input == 3)
        {
            free_list(&head);
        }
        else if (input == 4)
        {
            struct Node* current = head;

            if (current == NULL)
            {
                printf("--- \n");
            }
            else
            {
                while (current != NULL)
                {
                    printf("%d\n", current->data);

                    current = current->next;
                }
            }
        }
        else if (input == 0)
        {
            break;
        }
        else if (input == -1)
        {
            printf("Enter 0 to quit \n");
            printf("Enter 1 to add item \n");
            printf("Enter 2 to remove item \n");
            printf("Enter 3 to clear list \n");
            printf("Enter 4 to show list \n");
        }
    }

    return 0;
}