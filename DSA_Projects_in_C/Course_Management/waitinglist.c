/* waitinglist.c
   Waiting list module (Queue / FIFO) + Waiting list menu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct Waiting *waitingHead = NULL;

// WAITING LIST

void addwaiting()
{
    struct Waiting *newNode, *temp;
    struct student *st;
    struct CourseNode *course;
    struct Registration *reg;
    int sid, cid;

    printf("\nEnter Student ID: ");
    if(scanf("%d", &sid) != 1)
    {
        while(getchar() != '\n');
        sid = 0;
    }

    st = studentHead;

    while(st != NULL)
    {
        if(st->studentID == sid)
        {
            break;
        }

        st = st->next;
    }

    if(st == NULL)
    {
        printf("\nStudent Not Found!");
        return;
    }

    printf("Enter Course ID: ");
    if(scanf("%d", &cid) != 1)
    {
        while(getchar() != '\n');
        cid = 0;
    }

    course = head;

    while(course != NULL)
    {
        if(course->data.courseId == cid)
        {
            break;
        }

        course = course->next;
    }

    if(course == NULL)
    {
        printf("\nCourse Not Found!");
        return;
    }

    if(course->data.status == 0)
    {
        printf("\nCourse is Inactive!");
        return;
    }

    if(course->data.enrolledCount < course->data.capacity)
    {
        printf("\nSeats are available. Register the student directly.");
        return;
    }

    // Already registered check
    reg = registrationHead;

    while(reg != NULL)
    {
        if(reg->studentID == sid && reg->courseID == cid &&
           strcmp(reg->status, "Active") == 0)
        {
            printf("\nStudent is already registered in this course!");
            return;
        }

        reg = reg->next;
    }

    // Already waiting check
    temp = waitingHead;

    while(temp != NULL)
    {
        if(temp->studentID == sid && temp->courseID == cid)
        {
            printf("\nStudent is already in the waiting list!");
            return;
        }

        temp = temp->next;
    }

    newNode = (struct Waiting*)malloc(sizeof(struct Waiting));

    if(newNode == NULL)
    {
        printf("\nMemory allocation failed!");
        return;
    }

    newNode->studentID = sid;
    newNode->courseID = cid;
    newNode->next = NULL;

    // Insertion at end (first come, first served)
    if(waitingHead == NULL)
    {
        waitingHead = newNode;
    }
    else
    {
        temp = waitingHead;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    addHistory("Added To Waiting List", sid);

    printf("\nStudent Added To Waiting List!");
}

void displaywaiting()
{
    struct Waiting *temp;
    int count = 1;

    if(waitingHead == NULL)
    {
        printf("\nWaiting List Is Empty!");
        return;
    }

    temp = waitingHead;

    while(temp != NULL)
    {
        printf("\n%d. Student ID: %d    Course ID: %d", count, temp->studentID, temp->courseID);

        count++;
        temp = temp->next;
    }

    printf("\n");
}

void processwaiting()
{
    struct Waiting *wait, *prev;
    struct Registration *newregistration, *reg;
    struct CourseNode *course;
    struct student *st;
    int cid, rid, already;

    printf("\nEnter Course ID: ");
    if(scanf("%d", &cid) != 1)
    {
        while(getchar() != '\n');
        cid = 0;
    }

    course = head;

    while(course != NULL)
    {
        if(course->data.courseId == cid)
        {
            break;
        }

        course = course->next;
    }

    if(course == NULL)
    {
        printf("\nCourse Not Found!");
        return;
    }

    if(course->data.status == 0)
    {
        printf("\nCourse is Inactive!");
        return;
    }

    if(course->data.enrolledCount >= course->data.capacity)
    {
        printf("\nNo seat available in this course!");
        return;
    }

    // Find first student waiting for this course
    prev = NULL;
    wait = waitingHead;

    while(wait != NULL)
    {
        if(wait->courseID == cid)
        {
            break;
        }

        prev = wait;
        wait = wait->next;
    }

    if(wait == NULL)
    {
        printf("\nNo student is waiting for this course!");
        return;
    }

    // Student must still exist
    st = studentHead;

    while(st != NULL)
    {
        if(st->studentID == wait->studentID)
        {
            break;
        }

        st = st->next;
    }

    // New registration ID = highest ID + 1, also check already registered
    rid = 1;
    already = 0;
    reg = registrationHead;

    while(reg != NULL)
    {
        if(reg->registrationID >= rid)
        {
            rid = reg->registrationID + 1;
        }

        if(reg->studentID == wait->studentID && reg->courseID == cid &&
           strcmp(reg->status, "Active") == 0)
        {
            already = 1;
        }

        reg = reg->next;
    }

    if(st != NULL && already == 0)
    {
        newregistration = (struct Registration*)malloc(sizeof(struct Registration));

        if(newregistration == NULL)
        {
            printf("\nMemory allocation failed!");
            return;
        }

        newregistration->registrationID = rid;
        newregistration->studentID = wait->studentID;
        newregistration->courseID = cid;

        strcpy(newregistration->status, "Active");

        newregistration->next = registrationHead;
        registrationHead = newregistration;

        course->data.enrolledCount++;

        pushOperation(3, rid, wait->studentID, cid);
        addHistory("Registered From Waiting List", rid);

        printf("\nStudent ID %d Registered From Waiting List!", wait->studentID);
        printf("\nRegistration ID: %d", rid);
    }
    else
    {
        printf("\nStudent no longer exists or is already registered.");
        printf("\nRemoved From Waiting List.");
    }

    // Remove from waiting list
    if(wait == waitingHead)
    {
        waitingHead = wait->next;
    }
    else
    {
        prev->next = wait->next;
    }

    free(wait);
}

void removewaiting()
{
    struct Waiting *temp, *prev;
    int sid, cid;

    if(waitingHead == NULL)
    {
        printf("\nWaiting List Is Empty!");
        return;
    }

    printf("\nEnter Student ID: ");
    if(scanf("%d", &sid) != 1)
    {
        while(getchar() != '\n');
        sid = 0;
    }

    printf("Enter Course ID: ");
    if(scanf("%d", &cid) != 1)
    {
        while(getchar() != '\n');
        cid = 0;
    }

    prev = NULL;
    temp = waitingHead;

    while(temp != NULL)
    {
        if(temp->studentID == sid && temp->courseID == cid)
        {
            if(temp == waitingHead)
            {
                waitingHead = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            free(temp);

            addHistory("Removed From Waiting List", sid);

            printf("\nRemoved From Waiting List!");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nEntry Not Found In Waiting List!");
}

void waitingListManagement()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       WAITING LIST MANAGEMENT");
        printf("\n================================");
        printf("\n1. Add Student To Waiting List");
        printf("\n2. Display Waiting List");
        printf("\n3. Register Next Waiting Student");
        printf("\n4. Remove From Waiting List");
        printf("\n5. Back To Main Menu");
        printf("\n================================");
        printf("\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = 0;
        }

        switch(choice)
        {
            case 1: addwaiting(); break;
            case 2: displaywaiting(); break;
            case 3: processwaiting(); break;
            case 4: removewaiting(); break;
            case 5: printf("\nReturning To Main Menu..."); break;
            default: printf("\nInvalid Choice!");
        }
    }while(choice != 5);
}
