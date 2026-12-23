#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char name[50];
    struct Node *prev, *next;
};

struct Node *head = NULL, *tail = NULL;
int circular = 0;

void create()
{
    int n, i;
    struct Node *newNode;

    printf("Enter total number of stations: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++)
    {
        newNode = malloc(sizeof(struct Node));

        if (newNode == NULL)
            return;

        printf("Enter station %d: ", i);
        scanf("%49s", newNode->name);

        newNode->prev = tail;
        newNode->next = NULL;

        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;

        tail = newNode;
    }
}

void insertStation()
{
    struct Node *temp, *newNode;
    char existing[50], name[50];

    printf("Enter station after which to insert: ");
    scanf("%49s", existing);

    temp = head;

    if (head != NULL)
    {
        do
        {
            if (strcmp(temp->name, existing) == 0)
                break;

            temp = temp->next;
        }
        while (temp != NULL && temp != head);
    }

    if (head == NULL || (temp == head &&
        strcmp(head->name, existing) != 0))
    {
        printf("Station not found.\n");
        return;
    }

    printf("Enter new station name: ");
    scanf("%49s", name);

    newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
        return;

    strcpy(newNode->name, name);
    newNode->prev = temp;
    newNode->next = temp->next;

    if (temp == tail)
    {
        tail = newNode;

        if (circular)
            head->prev = newNode;
    }
    else
        temp->next->prev = newNode;

    temp->next = newNode;

    printf("Station inserted successfully.\n");
}

void deleteStation()
{
    struct Node *temp;
    char name[50];

    printf("Enter station to delete: ");
    scanf("%49s", name);

    temp = head;

    if (head != NULL)
    {
        do
        {
            if (strcmp(temp->name, name) == 0)
                break;

            temp = temp->next;
        }
        while (temp != NULL && temp != head);
    }

    if (head == NULL || (temp == head &&
        strcmp(head->name, name) != 0))
    {
        printf("Station not found.\n");
        return;
    }

    if (head == tail)
        head = tail = NULL;
    else
    {
        if (temp == head)
            head = temp->next;
        else
            temp->prev->next = temp->next;

        if (temp == tail)
            tail = temp->prev;
        else
            temp->next->prev = temp->prev;

        if (circular)
        {
            head->prev = tail;
            tail->next = head;
        }
    }

    free(temp);
    printf("Station deleted successfully.\n");
}

void displayForward()
{
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    printf("DLL Forward: ");

    while (temp != NULL)
    {
        printf("%s", temp->name);
        temp = temp->next;

        if (temp != NULL)
            printf(" -> ");
    }

    printf("\n");
}

void displayBackward()
{
    struct Node *temp = tail;

    if (tail == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    printf("DLL Backward: ");

    while (temp != NULL)
    {
        printf("%s", temp->name);
        temp = temp->prev;

        if (temp != NULL)
            printf(" -> ");
    }

    printf("\n");
}

void convertToCircular()
{
    if (head == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    if (circular)
    {
        printf("Already circular.\n");
        return;
    }

    head->prev = tail;
    tail->next = head;
    circular = 1;

    printf("Converted to Circular DLL.\n");
}

void circularForward()
{
    struct Node *temp;

    if (head == NULL || !circular)
    {
        printf("Convert to Circular DLL first.\n");
        return;
    }

    printf("Circular DLL Forward: ");

    temp = head;

    do
    {
        printf("%s -> ", temp->name);
        temp = temp->next;
    }
    while (temp != head);

    printf("%s\n", head->name);
}

void circularBackward()
{
    struct Node *temp;

    if (tail == NULL || !circular)
    {
        printf("Convert to Circular DLL first.\n");
        return;
    }

    printf("Circular DLL Backward: ");

    temp = tail;

    do
    {
        printf("%s -> ", temp->name);
        temp = temp->prev;
    }
    while (temp != tail);

    printf("%s\n", tail->name);
}

void displayCompleteCircular()
{
    struct Node *temp;

    if (head == NULL || !circular)
    {
        printf("Convert to Circular DLL first.\n");
        return;
    }

    printf("\nCOMPLETE CIRCULAR DOUBLY LINKED LIST\n\n");

    temp = head;

    do
    {
        printf("%s <- [%s] -> %s\n",
               temp->prev->name,
               temp->name,
               temp->next->name);

        temp = temp->next;
    }
    while (temp != head);

    printf("\n");
    circularForward();
    circularBackward();
}

void freeList()
{
    struct Node *temp;

    if (head == NULL)
        return;

    tail->next = NULL;
    head->prev = NULL;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    tail = NULL;
}

int main()
{
    int choice;

    printf("METRO LINE STATION MANAGER\n");

    create();

    do
    {
        printf("\n1. Insert Station\n");
        printf("2. Delete Station\n");
        printf("3. Display DLL Forward\n");
        printf("4. Display DLL Backward\n");
        printf("5. Convert to Circular DLL\n");
        printf("6. Circular DLL Forward\n");
        printf("7. Circular DLL Backward\n");
        printf("8. Display Complete Circular DLL\n");
        printf("9. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insertStation();
                break;

            case 2:
                deleteStation();
                break;

            case 3:
                if (!circular)
                    displayForward();
                else
                    printf("Already converted to Circular DLL.\n");
                break;

            case 4:
                if (!circular)
                    displayBackward();
                else
                    printf("Already converted to Circular DLL.\n");
                break;

            case 5:
                convertToCircular();
                break;

            case 6:
                circularForward();
                break;

            case 7:
                circularBackward();
                break;

            case 8:
                displayCompleteCircular();
                break;

            case 9:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 9);

    freeList();

    return 0;
}
