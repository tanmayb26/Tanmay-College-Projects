
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Employee
{
    int empID;
    char name[50];
    char designation[50];
    struct Employee *next;
};

struct Employee *hashTable[SIZE] = {NULL};

// Hash Function
int hashFunction(int id)
{
    return id % SIZE;
}

// Insert Employee
void insertEmployee()
{
    int id, index;

    struct Employee *newNode;

    newNode = (struct Employee*)malloc(sizeof(struct Employee));

    printf("Enter Employee ID: ");
    scanf("%d", &id);

    index = hashFunction(id);

    struct Employee *temp = hashTable[index];

    while(temp != NULL)
    {
        if(temp->empID == id)
        {
            printf("Employee ID already exists!\n");
            free(newNode);
            return;
        }
        temp = temp->next;
    }

    newNode->empID = id;

    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Designation: ");
    scanf(" %[^\n]", newNode->designation);

    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("Employee Inserted Successfully!\n");
}

// Search Employee
void searchEmployee()
{
    int id, index;

    struct Employee *temp;

    printf("Enter Employee ID: ");
    scanf("%d", &id);

    index = hashFunction(id);

    temp = hashTable[index];

    while(temp != NULL)
    {
        if(temp->empID == id)
        {
            printf("\nEmployee Found!\n");
            printf("ID: %d\n", temp->empID);
            printf("Name: %s\n", temp->name);
            printf("Designation: %s\n", temp->designation);
            return;
        }

        temp = temp->next;
    }

    printf("Employee Not Found!\n");
}

// Display Hash Table
void displayTable()
{
    int i;
    struct Employee *temp;

    printf("\nEMPLOYEE HASH TABLE\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("\nIndex %d: ", i);

        temp = hashTable[i];

        if(temp == NULL)
            printf("Empty");

        while(temp != NULL)
        {
            printf(" -> %d (%s)", temp->empID, temp->name);
            temp = temp->next;
        }
    }

    printf("\n");
}

int main()
{
    int choice;

    do
    {
        printf("\nEMPLOYEE MANAGEMENT SYSTEM\n");
        printf("1. Insert Employee\n");
        printf("2. Search Employee\n");
        printf("3. Display Hash Table\n");
        printf("4. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insertEmployee();
                break;

            case 2:
                searchEmployee();
                break;

            case 3:
                displayTable();
                break;

            case 4:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
