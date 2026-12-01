#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

void Smaller(struct node **head)
{
    struct node *temp;
    int sum;

    temp = *head;
    sum = temp->data + temp->next->data;

    while (temp->next != NULL)
    {
        if (temp->data + temp->next->data <= sum)
        {
            sum = temp->data + temp->next->data;
        }
        temp = temp->next;
    }

    temp = *head;

    while (temp->next != NULL &&
           temp->data + temp->next->data != sum)
    {
        temp = temp->next;
    }

    struct node *newnode =
        (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed");
        return;
    }

    newnode->data = sum;
    newnode->prev = temp->prev;
    newnode->next = temp->next->next;

    if (temp->prev != NULL)
        temp->prev->next = newnode;
    else
        *head = newnode;

    if (newnode->next != NULL)
        newnode->next->prev = newnode;

    free(temp->next);
    free(temp);
}

void display(struct node *head)
{
    struct node *temp = head;

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main()
{
    struct node *head = NULL;
    struct node *temp, *newnode;
    int n, i, count = 0;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->prev = NULL;
        newnode->next = NULL;

        if (head == NULL)
        {
            head = newnode;
            temp = head;
        }
        else
        {
            temp->next = newnode;
            newnode->prev = temp;
            temp = newnode;
        }
    }

    printf("\nOriginal linked list: ");
    display(head);

    count = n;

    while (count > 2)
    {
        Smaller(&head);
        count--;

        printf("\nUpdated linked list: ");
        display(head);
    }

    printf("\nFinal linked list: ");
    display(head);

    return 0;
}
