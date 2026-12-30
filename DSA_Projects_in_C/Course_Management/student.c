/* student.c
   Student module: add, display, search, update, delete, sort + Student menu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct student *studentHead = NULL;

void addstudent()
{
    struct student *newstudent;
    struct student *temp;

    int id;

    printf("Enter student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    if(id <= 0)
    {
        printf("Invalid Student ID.");
        return;
    }

    //Duplicate check
    temp = studentHead;
    while(temp != NULL)
    {
        if(temp->studentID == id)
        {
            printf("Student ID already exists.");
            return;
        }
        temp = temp->next;
    }

    //Memory allocation for new student
    newstudent = (struct student*)malloc(sizeof(struct student));
    if(newstudent == NULL)
    {
        printf("Memory allocation failed.");
        return;
    }

    newstudent->studentID = id;
    
    printf("Enter student name: ");
    while(getchar() != '\n');
    fgets(newstudent->name, sizeof(newstudent->name), stdin);
    newstudent->name[strcspn(newstudent->name, "\n")] = 0; // Remove newline character

    printf("Enter Gender: ");
    scanf("%4s", newstudent->gender);
    while(getchar() != '\n');

    printf("Enter Email: ");
    scanf("%99s", newstudent->email);
    while(getchar() != '\n');

    printf("Enter Mobile: ");
    scanf("%14s", newstudent->mobile);
    while(getchar() != '\n');

    printf("Enter Address: ");
    scanf(" %49[^\n]", newstudent->address);
    while(getchar() != '\n');

    printf("Enter AddmissionDate: ");
    scanf("%19s", newstudent->addmissiondate);
    while(getchar() != '\n');

    printf("Enter Status: ");
    scanf("%49s", newstudent->status);
    while(getchar() != '\n');

    //Insertion at beginning
    newstudent->next = studentHead;
    studentHead = newstudent;
    
    pushOperation(2, id, 0, 0);
    addHistory("Student Added", id);

    printf("Student added successfully.\n");
}

void displaystudent()
{
    struct student *temp;
    temp = studentHead;
    if(studentHead == NULL)
    {
        printf("No students found.\n");
        return;
    }
    while(temp != NULL)
    {
        printf("Student ID: %d\n", temp->studentID);
        printf("Student Name: %s\n", temp->name);
        printf("Student gender: %s\n", temp->gender);
        printf("Student Email: %s\n", temp->email);
        printf("Student Mobile NO.: %s\n", temp->mobile);
        printf("Student Address: %s\n", temp->address);
        printf("Student AddmissionDate %s\n", temp->addmissiondate);
        printf("Student status %s\n", temp->status);

        temp=temp->next;
    }
}

void searchstudent()
{
    struct student *temp;
    int id;

    if(studentHead == NULL)
    {
        printf("Student Not Found!!");
        return;
    }

    printf("Enter the Student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = studentHead;

    while(temp != NULL)
    {
        if(temp->studentID == id)
        {   
            printf("Student Found!!\n");
            printf("Student Name: %s\n", temp->name);
            printf("Student gender: %s\n", temp->gender);
            printf("Student Email: %s\n", temp->email);
            printf("Student Mobile NO.: %s\n", temp->mobile);
            printf("Student Address: %s\n", temp->address);
            printf("Student AddmissionDate %s\n", temp->addmissiondate);
            printf("Student status %s\n", temp->status);
            return;
        }
        temp=temp->next;
    }
    printf("\nStudent Not Found!!");
}

void updatestudent()
{
    struct student *temp;
    int id;

    if(studentHead == NULL)
    {
        printf("Student Not Found!!");
        return;
    }

    printf("Enter the Student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    temp = studentHead;

    while(temp != NULL)
    {
        if(temp->studentID == id)
            {
                printf("Enter student name: ");
                while(getchar() != '\n');
                fgets(temp->name, sizeof(temp->name), stdin);
                temp->name[strcspn(temp->name, "\n")] = 0; // Remove newline character

                printf("Enter Gender: ");
                scanf("%4s", temp->gender);
                while(getchar() != '\n');

                printf("Enter Email: ");
                scanf("%99s", temp->email);
                while(getchar() != '\n');

                printf("Enter Mobile: ");
                scanf("%14s", temp->mobile);
                while(getchar() != '\n');

                printf("Enter Address: ");
                scanf(" %49[^\n]", temp->address);
                while(getchar() != '\n');

                printf("Enter AddmissionDate: ");
                scanf("%19s", temp->addmissiondate);
                while(getchar() != '\n');

                printf("Enter Status: ");
                scanf("%49s", temp->status);
                while(getchar() != '\n');

                addHistory("Student Updated", id);
                printf("Student Updated Successfully!");

                return;
            }
        temp = temp->next;
    }
    printf("Student Not Found!!");   
}

void deletestudent()
{
    struct student *temp;
    struct student *prev;
    struct Registration *reg;
    int id;
    prev = NULL;

    if(studentHead == NULL)
    {
        printf("Student Not Found!!");
        return;
    }

    printf("Enter the student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    // Student with active registration cannot be deleted
    reg = registrationHead;

    while(reg != NULL)
    {
        if(reg->studentID == id && strcmp(reg->status, "Active") == 0)
        {
            printf("Cannot Delete Student! Active registration exists.");
            return;
        }

        reg = reg->next;
    }

    temp = studentHead;

    while(temp != NULL)
    {
        if(temp->studentID == id)
        {
            printf("Student Found!!\n");
            if(temp == studentHead)
            {
                studentHead=temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
        addHistory("Student Deleted", id);
        free(temp);
        printf("Student Deleted Successfully!");
        return;
        }
        prev=temp;
        temp=temp->next;
    }
    printf("Student Not Found!!");
}

// SWAP STUDENT DATA
void swapstudent(struct student *a, struct student *b)
{
    struct student temp;

    temp.studentID = a->studentID;
    a->studentID = b->studentID;
    b->studentID = temp.studentID;

    strcpy(temp.name, a->name);
    strcpy(a->name, b->name);
    strcpy(b->name, temp.name);

    strcpy(temp.gender, a->gender);
    strcpy(a->gender, b->gender);
    strcpy(b->gender, temp.gender);

    strcpy(temp.email, a->email);
    strcpy(a->email, b->email);
    strcpy(b->email, temp.email);

    strcpy(temp.mobile, a->mobile);
    strcpy(a->mobile, b->mobile);
    strcpy(b->mobile, temp.mobile);

    strcpy(temp.address, a->address);
    strcpy(a->address, b->address);
    strcpy(b->address, temp.address);

    strcpy(temp.addmissiondate, a->addmissiondate);
    strcpy(a->addmissiondate, b->addmissiondate);
    strcpy(b->addmissiondate, temp.addmissiondate);

    strcpy(temp.status, a->status);
    strcpy(a->status, b->status);
    strcpy(b->status, temp.status);
}

void sortstudent()
{
    struct student *temp;
    int swapped;

    if(studentHead == NULL || studentHead->next == NULL)
    {
        printf("Not enough student to sort");
        return;
    }

    do
    {
        swapped=0;
        temp=studentHead;

        while(temp->next != NULL)
        {
            if(temp->studentID > temp->next->studentID)
            {
                swapstudent(temp, temp->next);
                swapped = 1;
            }
            temp=temp->next;
        }
    } while (swapped == 1);
    printf("Student Sorted successfully.");
    
}

void viewstudentregistration()
{
    struct student *st;
    struct Registration *temp;
    int id;
    int studentFound = 0;
    int registrationFound = 0;

    if(studentHead == NULL)
    {
        printf("No Students Found!");
        return;
    }

    printf("Enter Student ID: ");
    if(scanf("%d", &id) != 1)
    {
        while(getchar() != '\n');
        id = 0;
    }

    // Check whether student exists
    st = studentHead;

    while(st != NULL)
    {
        if(st->studentID == id)
        {
            studentFound = 1;
            break;
        }

        st = st->next;
    }

    if(studentFound == 0)
    {
        printf("Student Not Found!");
        return;
    }

    // Search registrations of the student
    temp = registrationHead;

    while(temp != NULL)
    {
        if(temp->studentID == id)
        {
            printf("\nRegistration ID: %d", temp->registrationID);
            printf("\nStudent ID: %d", temp->studentID);
            printf("\nCourse ID: %d", temp->courseID);
            printf("\nStatus: %s\n", temp->status);

            registrationFound = 1;
        }

        temp = temp->next;
    }

    if(registrationFound == 0)
    {
        printf("\nNo Registrations Found for this Student.");
    }
}

// STUDENT MANAGEMENT MENU
void studentManagement()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       STUDENT MANAGEMENT");
        printf("\n================================");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Sort Students");
        printf("\n7. View Student Registration");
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
            case 1: addstudent(); break;
            case 2: displaystudent(); break;
            case 3: searchstudent(); break;
            case 4: updatestudent(); break;
            case 5: deletestudent(); break;
            case 6: sortstudent(); break;
            case 7: viewstudentregistration(); break;
            case 8: printf("\nReturning To Main Menu..."); break;
            default: printf("\nInvalid Choice!");
        }
    }while(choice != 8);
}
