#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char stationName[50];
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;
struct Node *tail = NULL;
int circular = 0;

int exists(char name[])
{
    struct Node *temp = head;

    if (head == NULL)
        return 0;

    do
    {
        if (strcmp(temp->stationName, name) == 0)
            return 1;

        temp = temp->next;
    }
    while (circular ? temp != head : temp != NULL);

    return 0;
}

void addStation()
{
    struct Node *newNode;
    char name[50];

    printf("Enter station name: ");
    scanf("%49s", name);

    if (exists(name))
    {
        printf("Station already exists.\n");
        return;
    }

    newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(newNode->stationName, name);

    if (head == NULL)
    {
        head = tail = newNode;

        if (circular)
        {
            newNode->next = newNode;
            newNode->prev = newNode;
        }
        else
        {
            newNode->next = NULL;
            newNode->prev = NULL;
        }
    }
    else
    {
        newNode->prev = tail;
        newNode->next = circular ? head : NULL;
        tail->next = newNode;

        if (circular)
            head->prev = newNode;

        tail = newNode;
    }

    printf("Station added successfully.\n");
}

void insertStation()
{
    struct Node *temp, *newNode;
    char existing[50], name[50];

    if (head == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    printf("Enter station after which to insert: ");
    scanf("%49s", existing);

    temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->stationName, existing) == 0)
            break;

        temp = temp->next;

        if (circular && temp == head)
            break;
    }

    if (temp == NULL || (circular && temp == head &&
        strcmp(head->stationName, existing) != 0))
    {
        printf("Station not found.\n");
        return;
    }

    printf("Enter new station name: ");
    scanf("%49s", name);

    if (exists(name))
    {
        printf("Station already exists.\n");
        return;
    }

    newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(newNode->stationName, name);

    newNode->prev = temp;
    newNode->next = temp->next;

    if (temp == tail)
    {
        if (circular)
            head->prev = newNode;

        tail = newNode;
    }
    else
    {
        temp->next->prev = newNode;
    }

    temp->next = newNode;

    printf("Station inserted successfully.\n");
}

void deleteStation()
{
    struct Node *temp;
    char name[50];

    if (head == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    printf("Enter station to delete: ");
    scanf("%49s", name);

    temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->stationName, name) == 0)
            break;

        temp = temp->next;

        if (circular && temp == head)
            break;
    }

    if (temp == NULL || (circular && temp == head &&
        strcmp(head->stationName, name) != 0))
    {
        printf("Station not found.\n");
        return;
    }

    if (head == tail)
    {
        head = tail = NULL;
    }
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
        else
        {
            head->prev = NULL;
            tail->next = NULL;
        }
    }

    free(temp);
    printf("Station deleted successfully.\n");
}

void searchStation()
{
    struct Node *temp;
    char name[50];

    printf("Enter station to search: ");
    scanf("%49s", name);

    temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->stationName, name) == 0)
        {
            printf("Station found.\n");
            return;
        }

        temp = temp->next;

        if (circular && temp == head)
            break;
    }

    printf("Station not found.\n");
}

void displayForward()
{
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("No stations available.\n");
        return;
    }

    printf("DLL Forward:\n");

    while (temp != NULL)
    {
        printf("%s", temp->stationName);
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

    printf("DLL Backward:\n");

    while (temp != NULL)
    {
        printf("%s", temp->stationName);
        temp = temp->prev;

        if (temp != NULL)
            printf(" -> ");
    }

    printf("\n");
}

void countStations()
{
    struct Node *temp = head;
    int count = 0;

    if (head == NULL)
    {
        printf("Total stations: 0\n");
        return;
    }

    do
    {
        count++;
        temp = temp->next;
    }
    while (circular ? temp != head : temp != NULL);

    printf("Total stations: %d\n", count);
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
        printf("Already a Circular Doubly Linked List.\n");
        return;
    }

    head->prev = tail;
    tail->next = head;
    circular = 1;

    printf("Converted to Circular Doubly Linked List.\n");
}

void displayCircularForward()
{
    struct Node *temp;

    if (head == NULL || !circular)
    {
        printf("Circular DLL is not available.\n");
        return;
    }

    temp = head;

    printf("Circular DLL Forward:\n");

    do
    {
        printf("%s", temp->stationName);
        temp = temp->next;

        if (temp != head)
            printf(" -> ");
    }
    while (temp != head);

    printf(" -> %s\n", head->stationName);
}

void displayCircularBackward()
{
    struct Node *temp;

    if (tail == NULL || !circular)
    {
        printf("Circular DLL is not available.\n");
        return;
    }

    temp = tail;

    printf("Circular DLL Backward:\n");

    do
    {
        printf("%s", temp->stationName);
        temp = temp->prev;

        if (temp != tail)
            printf(" -> ");
    }
    while (temp != tail);

    printf(" -> %s\n", tail->stationName);
}

void displayCompleteCircular()
{
    struct Node *temp;

    if (head == NULL || !circular)
    {
        printf("Circular DLL is not available.\n");
        return;
    }

    printf("\nCOMPLETE CIRCULAR DOUBLY LINKED LIST\n\n");

    printf("       <--------- PREV (BACKWARD) ---------\n");
    printf("       |                                    |\n");

    temp = head;

    do
    {
        printf("    [%s]", temp->stationName);
        temp = temp->next;

        if (temp != head)
            printf(" <--> ");
    }
    while (temp != head);

    printf("\n       |                                    |\n");
    printf("       --------- NEXT (FORWARD) ---------->\n\n");
    printf("Each <--> represents both prev and next links.\n");
    printf("The first and last stations are also connected.\n");
}

void freeList()
{
    struct Node *temp;

    if (head == NULL)
        return;

    tail->next = NULL;
    head->prev = NULL;

    temp = head;

    while (temp != NULL)
    {
        struct Node *nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }

    head = tail = NULL;
}

int main()
{
    int n, choice, i;

    printf("METRO LINE STATION MANAGER\n");

    printf("Enter total number of stations: ");
    scanf("%d", &n);

    if (n < 0)
    {
        printf("Invalid number of stations.\n");
        return 0;
    }

    for (i = 1; i <= n; i++)
    {
        char name[50];

        printf("Enter station %d: ", i);
        scanf("%49s", name);

        if (exists(name))
        {
            printf("Station already exists. Enter another name.\n");
            i--;
            continue;
        }

        struct Node *newNode = malloc(sizeof(struct Node));

        if (newNode == NULL)
        {
            printf("Memory allocation failed.\n");
            freeList();
            return 1;
        }

        strcpy(newNode->stationName, name);
        newNode->prev = tail;
        newNode->next = NULL;

        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;

        tail = newNode;
    }

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Add New Station\n");
        printf("2. Insert Station After Given Station\n");
        printf("3. Delete Closed Station\n");
        printf("4. Search Station\n");
        printf("5. Display DLL Forward\n");
        printf("6. Display DLL Backward\n");
        printf("7. Count Total Stations\n");
        printf("8. Convert to Circular DLL\n");
        printf("9. Display Circular Forward\n");
        printf("10. Display Circular Backward\n");
        printf("11. Display Complete Circular DLL\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStation();
                break;

            case 2:
                insertStation();
                break;

            case 3:
                deleteStation();
                break;

            case 4:
                searchStation();
                break;

            case 5:
                if (!circular)
                    displayForward();
                else
                    printf("Already converted to Circular DLL.\n");
                break;

            case 6:
                if (!circular)
                    displayBackward();
                else
                    printf("Already converted to Circular DLL.\n");
                break;

            case 7:
                countStations();
                break;

            case 8:
                convertToCircular();
                break;

            case 9:
                displayCircularForward();
                break;

            case 10:
                displayCircularBackward();
                break;

            case 11:
                displayCompleteCircular();
                break;

            case 12:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    }
    while (choice != 12);

    freeList();

    return 0;
}