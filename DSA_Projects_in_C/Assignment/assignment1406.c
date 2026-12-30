
#include <stdio.h>

#define SIZE 10
#define EMPTY -1

struct Employee
{
    int empID;
    char name[50];
    char designation[50];
};

struct Employee hashTable[SIZE];

// Hash Function
int hashFunction(int key)
{
    return key % SIZE;
}

// Insert Employee
void insertEmployee()
{
    int empID, index, originalIndex;

    printf("Enter Employee ID: ");
    scanf("%d", &empID);

    index = hashFunction(empID);
    originalIndex = index;

    while(hashTable[index].empID != EMPTY)
    {
        if(hashTable[index].empID == empID)
        {
            printf("Employee ID already exists!\n");
            return;
        }

        index = (index + 1) % SIZE;

        if(index == originalIndex)
        {
            printf("Hash Table is Full!\n");
            return;
        }
    }

    hashTable[index].empID = empID;

    printf("Enter Employee Name: ");
    scanf(" %[^\n]", hashTable[index].name);

    printf("Enter Designation: ");
    scanf(" %[^\n]", hashTable[index].designation);

    printf("Employee Inserted Successfully!\n");
}

// Search Employee
void searchEmployee()
{
    int empID, index, originalIndex;

    printf("Enter Employee ID to Search: ");
    scanf("%d", &empID);

    index = hashFunction(empID);
    originalIndex = index;

    while(hashTable[index].empID != EMPTY)
    {
        if(hashTable[index].empID == empID)
        {
            printf("\nEmployee Found!\n");
            printf("Employee ID: %d\n", hashTable[index].empID);
            printf("Name: %s\n", hashTable[index].name);
            printf("Designation: %s\n", hashTable[index].designation);
            printf("Hash Index: %d\n", index);
            return;
        }

        index = (index + 1) % SIZE;

        if(index == originalIndex)
            break;
    }

    printf("Employee Not Found!\n");
}

// Display Hash Table
void displayTable()
{
    int i;

    printf("\nEMPLOYEE HASH TABLE\n");

    for(i = 0; i < SIZE; i++)
    {
        if(hashTable[i].empID == EMPTY)
            printf("Index %d : Empty\n", i);
        else
        {
            printf("\nIndex: %d\n", i);
            printf("ID: %d\n", hashTable[i].empID);
            printf("Name: %s\n", hashTable[i].name);
            printf("Designation: %s\n", hashTable[i].designation);
        }
    }
}

int main()
{
    int i, choice;

    for(i = 0; i < SIZE; i++)
    {
        hashTable[i].empID = EMPTY;
    }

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
