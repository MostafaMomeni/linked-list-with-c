#include <stdio.h>
#include "linked_list.h"

void show_menu()
{
    printf("\n");
    printf("Enter 0 to quit\n");
    printf("Enter 1 to add item\n");
    printf("Enter 2 to remove item\n");
    printf("Enter 3 to clear list\n");
    printf("Enter 4 to show list\n");
    printf("Enter -1 to show menu\n");
}

void show_list(struct Node* head)
{
    struct Node* current = head;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    while (current != NULL)
    {
        printf("%d \n", current->data);
        current = current->next;
    }

}

int main()
{
    struct Node* head = NULL;

    int input;
    int value;

    show_menu();

    while (1)
    {
        printf("\nInput: ");

        if (scanf("%d", &input) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        if (input == 0)
        {
            break;
        }
        else if (input == 1)
        {
            printf("Enter data to add: ");

            if (scanf("%d", &value) != 1)
            {
                printf("Invalid input!\n");
                break;
            }

            add_item(&head, value);
        }
        else if (input == 2)
        {
            printf("Enter data to remove: ");

            if (scanf("%d", &value) != 1)
            {
                printf("Invalid input!\n");
                break;
            }

            remove_item(&head, value);
        }
        else if (input == 3)
        {
            free_list(&head);
        }
        else if (input == 4)
        {
            show_list(head);
        }
        else if (input == -1)
        {
            show_menu();
        }
        else
        {
            printf("Invalid option!\n");
        }
    }

    free_list(&head);

    printf("Program terminated.\n");

    return 0;
}