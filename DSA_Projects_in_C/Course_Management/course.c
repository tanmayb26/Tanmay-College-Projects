/* course.c
   Course module: add, display, search, update, deactivate, sort + Course menu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct CourseNode *head = NULL;

// ADD COURSE

void addCourse()
{
    struct CourseNode *newNode, *temp;
    int id;

    newNode = (struct CourseNode*)malloc(sizeof(struct CourseNode));

    if(newNode == NULL)
    {
        printf("\nMemory Allocation Failed");
        return;
    }

    printf("\nEnter a course ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    if(id <= 0)
    {
        printf("\nInvalid Course ID");
        free(newNode);
        return;
    }

    temp = head;

    while(temp != NULL)
    {
        if(temp->data.courseId == id)
        {
            printf("\nCourse already exists");
            free(newNode);
            return;
        }

        temp = temp->next;
    }

    newNode->data.courseId = id;

    printf("\nEnter Course Name: ");
    scanf(" %99[^\n]",newNode->data.courseName);

    printf("\nEnter Description: ");
    scanf(" %199[^\n]",newNode->data.description);

    printf("\nEnter Duration: ");
    if(scanf("%d", &newNode->data.duration) != 1)
    {
        while(getchar() != '\n');
        newNode->data.duration = 0;
    }

    printf("\nEnter Fees: ");
    if(scanf("%f", &newNode->data.fees) != 1)
    {
        while(getchar() != '\n');
        newNode->data.fees = -1;
    }

    printf("\nEnter Capacity: ");
    if(scanf("%d", &newNode->data.capacity) != 1)
    {
        while(getchar() != '\n');
        newNode->data.capacity = 0;
    }

    if(newNode->data.duration <= 0 ||
       newNode->data.fees < 0 ||
       newNode->data.capacity <= 0)
    {
        printf("\nInvalid course details\n");
        free(newNode);
        return;
    }

    newNode->data.enrolledCount = 0;
    newNode->data.status = 1;

    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    pushOperation(1, id, 0, 0);
    addHistory("Course Added", id);

    printf("\nCourse added successfully\n");
}

// DISPLAY COURSES

void displayCourses()
{
    struct CourseNode *temp;

    temp = head;

    if(temp == NULL)
    {
        printf("\nNo Courses Available!\n");
        return;
    }

    while(temp != NULL)
    {
        printf("\n\nCourse ID: %d",temp->data.courseId);
        printf("\nCourse Name: %s",temp->data.courseName);
        printf("\nDescription: %s",temp->data.description);
        printf("\nDuration: %d",temp->data.duration);
        printf("\nFees: %.2f",temp->data.fees);
        printf("\nCapacity: %d",temp->data.capacity);
        printf("\nEnrolled Count: %d",temp->data.enrolledCount);

        printf("\nStatus: %s",
        temp->data.status == 1 ? "Active" : "Inactive");

        temp = temp->next;
    }
}

// SEARCH COURSE

void searchCourse()
{
    struct CourseNode *temp;
    int id;

    printf("\nEnter Course ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = head;

    while(temp != NULL)
    {
        if(temp->data.courseId == id)
        {
            printf("\nCourse Found!");
            printf("\nCourse Name: %s",temp->data.courseName);
            printf("\nFees: %.2f",temp->data.fees);
            printf("\nDuration: %d",temp->data.duration);
            printf("\nCapacity: %d",temp->data.capacity);

            return;
        }

        temp = temp->next;
    }

    printf("\nCourse Not Found!");
}

// UPDATE COURSE

void updateCourse()
{
    struct CourseNode *temp;
    int id, duration, capacity;
    float fees;
    char name[100], description[200];

    printf("\nEnter Course ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = head;

    while(temp != NULL)
    {
        if(temp->data.courseId == id)
        {
            printf("\nEnter New Course Name: ");
            scanf(" %99[^\n]",name);

            printf("Enter New Description: ");
            scanf(" %199[^\n]",description);

            printf("Enter New Duration: ");
            if(scanf("%d", &duration) != 1)
            {
                while(getchar() != '\n');
                duration = 0;
            }

            printf("Enter New Fees: ");
            if(scanf("%f", &fees) != 1)
            {
                while(getchar() != '\n');
                fees = -1;
            }

            printf("Enter New Capacity: ");
            if(scanf("%d", &capacity) != 1)
            {
                while(getchar() != '\n');
                capacity = 0;
            }

            if(duration <= 0 || fees < 0 || capacity <= 0 ||
               capacity < temp->data.enrolledCount)
            {
                printf("\nInvalid Course Details!");
                return;
            }

            strcpy(temp->data.courseName,name);
            strcpy(temp->data.description,description);

            temp->data.duration = duration;
            temp->data.fees = fees;
            temp->data.capacity = capacity;

            addHistory("Course Updated", id);

            printf("\nCourse Updated Successfully!");
            return;
        }

        temp = temp->next;
    }

    printf("\nCourse Not Found!");
}

// DELETE / DEACTIVATE COURSE

void deleteCourse()
{
    struct CourseNode *temp;
    int id;

    printf("\nEnter Course ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = head;

    while(temp != NULL)
    {
        if(temp->data.courseId == id)
        {
            if(temp->data.enrolledCount > 0)
            {
                printf("\nCannot Deactivate Course!");
                printf("\nActive Registrations Exist.");
                return;
            }

            temp->data.status = 0;

            addHistory("Course Deactivated", id);

            printf("\nCourse Deactivated Successfully!");
            return;
        }

        temp = temp->next;
    }

    printf("\nCourse Not Found!");
}

// SORT COURSES

void sortCourses()
{
    struct CourseNode *temp, *ptr;
    struct course t;
    int choice, swap;

    printf("\n1. Sort By Name");
    printf("\n2. Sort By Fees");

    printf("\nEnter Choice: ");
    if(scanf("%d", &choice) != 1)
    {
        while(getchar() != '\n');
        choice = 0;
    }

    if(choice != 1 && choice != 2)
    {
        printf("\nInvalid Choice!");
        return;
    }

    for(temp = head; temp != NULL; temp = temp->next)
    {
        for(ptr = temp->next; ptr != NULL; ptr = ptr->next)
        {
            swap = 0;

            if(choice == 1 &&
               strcmp(temp->data.courseName,
               ptr->data.courseName) > 0)
                swap = 1;

            if(choice == 2 &&
               temp->data.fees > ptr->data.fees)
                swap = 1;

            if(swap == 1)
            {
                t = temp->data;
                temp->data = ptr->data;
                ptr->data = t;
            }
        }
    }

    printf("\nCourses Sorted Successfully!");

    displayCourses();
}

// COURSE MANAGEMENT

void courseManagement()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       COURSE MANAGEMENT");
        printf("\n================================");

        printf("\n1. Add New Course");
        printf("\n2. Display All Courses");
        printf("\n3. Search Course");
        printf("\n4. Update Course");
        printf("\n5. Delete Course");
        printf("\n6. Sort Courses");
        printf("\n7. Back To Main Menu");

        printf("\n================================");
        printf("\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = 0;
        }

        switch(choice)
        {
            case 1:
                addCourse();
                break;

            case 2:
                displayCourses();
                break;

            case 3:
                searchCourse();
                break;

            case 4:
                updateCourse();
                break;

            case 5:
                deleteCourse();
                break;

            case 6:
                sortCourses();
                break;

            case 7:
                printf("\nReturning To Main Menu...");
                break;

            default:
                printf("\nInvalid Choice!");
        }

    }while(choice != 7);
}


void addstudent();
void displaystudent();
void searchstudent();
void updatestudent();
void deletestudent();
void sortstudent();
void swapstudent(struct student *a, struct student *b);
void viewstudentregistration();
void registerstudent();
void displayregistration();
void searchregistration();
void viewstudentcourse();
void viewcoursestudent();
void cancelregistration();
void completeregistration();
