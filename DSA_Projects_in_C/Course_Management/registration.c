/* registration.c
   Registration module: register, cancel, complete, views + Registration menu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct Registration *registrationHead = NULL;

// REGISTER STUDENT
void registerstudent()
{
    struct Registration *newregistration;
    struct Registration *temp;
    struct student *st;
    struct CourseNode *course;

    int sid, cid, rid;

    // Check student list
    if(studentHead == NULL)
    {
        printf("No Students Available!");
        return;
    }

    printf("Enter Registration ID: ");
    if(scanf("%d", &rid) != 1)
    {
        while(getchar() != '\n');
        rid = 0;
    }

    if(rid <= 0)
    {
        printf("Invalid Registration ID!");
        return;
    }

    // Duplicate Registration ID check
    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->registrationID == rid)
        {
            printf("Registration ID already exists!");
            return;
        }

        temp = temp->next;
    }

    printf("Enter Student ID: ");
    if(scanf("%d", &sid) != 1)
    {
        while(getchar() != '\n');
        sid = 0;
    }

    // Check whether student exists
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
        printf("Student Not Found!");
        return;
    }

    printf("Enter Course ID: ");
    if(scanf("%d", &cid) != 1)
    {
        while(getchar() != '\n');
        cid = 0;
    }

    // Check whether course exists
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
        printf("Course Not Found!");
        return;
    }

    if(course->data.status == 0)
    {
        printf("Course is Inactive!");
        return;
    }

    if(course->data.enrolledCount >= course->data.capacity)
    {
        printf("Course is Full!");
        return;
    }

    // Check duplicate student-course registration
    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->studentID == sid && temp->courseID == cid)
        {
            printf("Student already registered in this course!");
            return;
        }

        temp = temp->next;
    }

    // Memory allocation
    newregistration = (struct Registration*)malloc(sizeof(struct Registration));

    if(newregistration == NULL)
    {
        printf("Memory allocation failed!");
        return;
    }

    newregistration->registrationID = rid;
    newregistration->studentID = sid;
    newregistration->courseID = cid;

    strcpy(newregistration->status, "Active");

    // Insertion at beginning
    newregistration->next = registrationHead;
    registrationHead = newregistration;

    course->data.enrolledCount++;

    pushOperation(3, rid, sid, cid);
    addHistory("Student Registered", rid);

    printf("Student Registered Successfully!");
}

// DISPLAY ALL REGISTRATIONS
void displayregistration()
{
    struct Registration *temp;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    temp = registrationHead;

    while(temp != NULL)
    {
        printf("\nRegistration ID: %d", temp->registrationID);
        printf("\nStudent ID: %d", temp->studentID);
        printf("\nCourse ID: %d", temp->courseID);
        printf("\nStatus: %s\n", temp->status);

        temp = temp->next;
    }
}

// SEARCH REGISTRATION
void searchregistration()
{
    struct Registration *temp;
    int id;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    printf("Enter Registration ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->registrationID == id)
        {
            printf("\nRegistration Found!");

            printf("\nRegistration ID: %d", temp->registrationID);
            printf("\nStudent ID: %d", temp->studentID);
            printf("\nCourse ID: %d", temp->courseID);
            printf("\nStatus: %s", temp->status);

            return;
        }

        temp = temp->next;
    }

    printf("Registration Not Found!");
}

// VIEW COURSES OF A STUDENT
void viewstudentcourse()
{
    struct Registration *temp;
    int id;
    int found = 0;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    printf("Enter Student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->studentID == id)
        {
            printf("\nCourse ID: %d", temp->courseID);
            printf("\nRegistration ID: %d", temp->registrationID);
            printf("\nStatus: %s\n", temp->status);

            found = 1;
        }

        temp = temp->next;
    }

    if(found == 0)
    {
        printf("No Courses Registered for this Student!");
    }
}

// VIEW STUDENTS OF A COURSE
void viewcoursestudent()
{
    struct Registration *temp;
    int id;
    int found = 0;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    printf("Enter Course ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->courseID == id)
        {
            printf("\nStudent ID: %d", temp->studentID);
            printf("\nRegistration ID: %d", temp->registrationID);
            printf("\nStatus: %s\n", temp->status);

            found = 1;
        }

        temp = temp->next;
    }

    if(found == 0)
    {
        printf("No Students Registered in this Course!");
    }
}

// CANCEL REGISTRATION
void cancelregistration()
{
    struct Registration *temp;
    struct Registration *prev;
    struct CourseNode *course;

    int id;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    printf("Enter Registration ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = registrationHead;
    prev = NULL;

    while(temp != NULL)
    {
        if(temp->registrationID == id)
        {
            if(temp == registrationHead)
            {
                registrationHead = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            // Reduce enrolled count if registration was active
            if(strcmp(temp->status, "Active") == 0)
            {
                pushOperation(4, temp->registrationID, temp->studentID, temp->courseID);

                course = head;

                while(course != NULL)
                {
                    if(course->data.courseId == temp->courseID)
                    {
                        course->data.enrolledCount--;
                        break;
                    }

                    course = course->next;
                }
            }

            addHistory("Registration Cancelled", id);

            free(temp);

            printf("Registration Cancelled Successfully!");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Registration Not Found!");
}

// COMPLETE REGISTRATION
void completeregistration()
{
    struct Registration *temp;
    struct CourseNode *course;
    int id;

    if(registrationHead == NULL)
    {
        printf("No Registrations Found!");
        return;
    }

    printf("Enter Registration ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->registrationID == id)
        {
            if(strcmp(temp->status, "Completed") == 0)
            {
                printf("Registration Already Completed!");
                return;
            }

            strcpy(temp->status, "Completed");

            // Reduce enrolled count
            course = head;

            while(course != NULL)
            {
                if(course->data.courseId == temp->courseID)
                {
                    course->data.enrolledCount--;
                    break;
                }

                course = course->next;
            }

            addHistory("Registration Completed", id);

            printf("Registration Completed Successfully!");
            return;
        }

        temp = temp->next;
    }

    printf("Registration Not Found!");
}

// COURSE REGISTRATION MENU
void registrationManagement()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       COURSE REGISTRATION");
        printf("\n================================");
        printf("\n1. Register Student");
        printf("\n2. Display All Registrations");
        printf("\n3. Search Registration");
        printf("\n4. View Courses Of A Student");
        printf("\n5. View Students Of A Course");
        printf("\n6. Cancel Registration");
        printf("\n7. Complete Registration");
        printf("\n8. Back To Main Menu");
        printf("\n================================");
        printf("\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = 0;
        }

        switch(choice)
        {
            case 1: registerstudent(); break;
            case 2: displayregistration(); break;
            case 3: searchregistration(); break;
            case 4: viewstudentcourse(); break;
            case 5: viewcoursestudent(); break;
            case 6: cancelregistration(); break;
            case 7: completeregistration(); break;
            case 8: printf("\nReturning To Main Menu..."); break;
            default: printf("\nInvalid Choice!");
        }
    }while(choice != 8);
}
