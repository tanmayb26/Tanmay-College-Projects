/* undo.c
   Undo module (Stack / LIFO) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct Operation *undoTop = NULL;

// UNDO LAST OPERATION

void pushOperation(int type, int id, int studentID, int courseID)
{
    struct Operation *newNode;

    newNode = (struct Operation*)malloc(sizeof(struct Operation));

    if(newNode == NULL)
    {
        return;
    }

    newNode->type = type;
    newNode->id = id;
    newNode->studentID = studentID;
    newNode->courseID = courseID;

    // Insertion at beginning (stack)
    newNode->next = undoTop;
    undoTop = newNode;
}

void undoLastOperation()
{
    struct Operation *op;
    struct CourseNode *course, *cprev;
    struct student *st, *sprev;
    struct Registration *reg, *rprev, *newregistration;
    int used;

    if(undoTop == NULL)
    {
        printf("\nNothing To Undo!");
        return;
    }

    op = undoTop;
    undoTop = op->next;

    // UNDO ADD COURSE
    if(op->type == 1)
    {
        used = 0;
        reg = registrationHead;

        while(reg != NULL)
        {
            if(reg->courseID == op->id)
            {
                used = 1;
            }

            reg = reg->next;
        }

        if(used == 1)
        {
            printf("\nCannot Undo! Course has registrations.");
        }
        else
        {
            cprev = NULL;
            course = head;

            while(course != NULL)
            {
                if(course->data.courseId == op->id)
                {
                    break;
                }

                cprev = course;
                course = course->next;
            }

            if(course == NULL)
            {
                printf("\nCourse Not Found! Cannot Undo.");
            }
            else
            {
                if(course == head)
                {
                    head = course->next;
                }
                else
                {
                    cprev->next = course->next;
                }

                free(course);

                addHistory("Undo Add Course", op->id);
                printf("\nUndo Successful: Course Removed!");
            }
        }
    }

    // UNDO ADD STUDENT
    else if(op->type == 2)
    {
        used = 0;
        reg = registrationHead;

        while(reg != NULL)
        {
            if(reg->studentID == op->id)
            {
                used = 1;
            }

            reg = reg->next;
        }

        if(used == 1)
        {
            printf("\nCannot Undo! Student has registrations.");
        }
        else
        {
            sprev = NULL;
            st = studentHead;

            while(st != NULL)
            {
                if(st->studentID == op->id)
                {
                    break;
                }

                sprev = st;
                st = st->next;
            }

            if(st == NULL)
            {
                printf("\nStudent Not Found! Cannot Undo.");
            }
            else
            {
                if(st == studentHead)
                {
                    studentHead = st->next;
                }
                else
                {
                    sprev->next = st->next;
                }

                free(st);

                addHistory("Undo Add Student", op->id);
                printf("\nUndo Successful: Student Removed!");
            }
        }
    }

    // UNDO REGISTER STUDENT
    else if(op->type == 3)
    {
        rprev = NULL;
        reg = registrationHead;

        while(reg != NULL)
        {
            if(reg->registrationID == op->id &&
               reg->studentID == op->studentID &&
               reg->courseID == op->courseID)
            {
                break;
            }

            rprev = reg;
            reg = reg->next;
        }

        if(reg == NULL)
        {
            printf("\nRegistration Not Found! Cannot Undo.");
        }
        else
        {
            // seat was used only if registration is still active
            if(strcmp(reg->status, "Active") == 0)
            {
                course = head;

                while(course != NULL)
                {
                    if(course->data.courseId == reg->courseID)
                    {
                        course->data.enrolledCount--;
                        break;
                    }

                    course = course->next;
                }
            }

            if(reg == registrationHead)
            {
                registrationHead = reg->next;
            }
            else
            {
                rprev->next = reg->next;
            }

            free(reg);

            addHistory("Undo Register Student", op->id);
            printf("\nUndo Successful: Registration Removed!");
        }
    }

    // UNDO CANCEL REGISTRATION
    else if(op->type == 4)
    {
        st = studentHead;

        while(st != NULL)
        {
            if(st->studentID == op->studentID)
            {
                break;
            }

            st = st->next;
        }

        course = head;

        while(course != NULL)
        {
            if(course->data.courseId == op->courseID)
            {
                break;
            }

            course = course->next;
        }

        used = 0;
        reg = registrationHead;

        while(reg != NULL)
        {
            if(reg->registrationID == op->id)
            {
                used = 1;
            }

            reg = reg->next;
        }

        if(st == NULL || course == NULL)
        {
            printf("\nCannot Undo! Student or Course not found.");
        }
        else if(course->data.status == 0 ||
                course->data.enrolledCount >= course->data.capacity)
        {
            printf("\nCannot Undo! Course is inactive or full.");
        }
        else if(used == 1)
        {
            printf("\nCannot Undo! Registration ID already in use.");
        }
        else
        {
            newregistration = (struct Registration*)malloc(sizeof(struct Registration));

            if(newregistration == NULL)
            {
                printf("\nMemory allocation failed!");
            }
            else
            {
                newregistration->registrationID = op->id;
                newregistration->studentID = op->studentID;
                newregistration->courseID = op->courseID;

                strcpy(newregistration->status, "Active");

                newregistration->next = registrationHead;
                registrationHead = newregistration;

                course->data.enrolledCount++;

                addHistory("Undo Cancel Registration", op->id);
                printf("\nUndo Successful: Registration Restored!");
            }
        }
    }

    free(op);
}
