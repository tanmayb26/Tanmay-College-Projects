/* reports.c
   Reports and analytics module + Reports menu */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

// REPORTS AND ANALYTICS

void summaryreport()
{
    struct CourseNode *c;
    struct student *st;
    struct Registration *r;
    struct Waiting *w;

    int totalCourses = 0, activeCourses = 0, totalStudents = 0;
    int totalReg = 0, activeReg = 0, completedReg = 0, waiting = 0;

    c = head;

    while(c != NULL)
    {
        totalCourses++;

        if(c->data.status == 1)
        {
            activeCourses++;
        }

        c = c->next;
    }

    st = studentHead;

    while(st != NULL)
    {
        totalStudents++;
        st = st->next;
    }

    r = registrationHead;

    while(r != NULL)
    {
        totalReg++;

        if(strcmp(r->status, "Active") == 0)
        {
            activeReg++;
        }
        else if(strcmp(r->status, "Completed") == 0)
        {
            completedReg++;
        }

        r = r->next;
    }

    w = waitingHead;

    while(w != NULL)
    {
        waiting++;
        w = w->next;
    }

    printf("\n========== SUMMARY REPORT ==========");
    printf("\nTotal Courses: %d", totalCourses);
    printf("\nActive Courses: %d", activeCourses);
    printf("\nTotal Students: %d", totalStudents);
    printf("\nTotal Registrations: %d", totalReg);
    printf("\nActive Registrations: %d", activeReg);
    printf("\nCompleted Registrations: %d", completedReg);
    printf("\nStudents In Waiting List: %d\n", waiting);
}

void coursereport()
{
    struct CourseNode *c;
    struct Registration *r;
    int total;

    if(head == NULL)
    {
        printf("\nNo Courses Available!");
        return;
    }

    printf("\n========== COURSE WISE REPORT ==========");

    c = head;

    while(c != NULL)
    {
        total = 0;
        r = registrationHead;

        while(r != NULL)
        {
            if(r->courseID == c->data.courseId)
            {
                total++;
            }

            r = r->next;
        }

        printf("\n\nCourse ID: %d", c->data.courseId);
        printf("\nCourse Name: %s", c->data.courseName);
        printf("\nCapacity: %d", c->data.capacity);
        printf("\nActive Enrolled: %d", c->data.enrolledCount);
        printf("\nSeats Available: %d", c->data.capacity - c->data.enrolledCount);
        printf("\nTotal Registrations: %d", total);
        printf("\nTotal Revenue: %.2f", total * c->data.fees);

        c = c->next;
    }

    printf("\n");
}

void popularcourse()
{
    struct CourseNode *c, *popular;
    struct Registration *r;
    int total, max;

    max = 0;
    popular = NULL;

    c = head;

    while(c != NULL)
    {
        total = 0;
        r = registrationHead;

        while(r != NULL)
        {
            if(r->courseID == c->data.courseId)
            {
                total++;
            }

            r = r->next;
        }

        if(total > max)
        {
            max = total;
            popular = c;
        }

        c = c->next;
    }

    if(popular == NULL)
    {
        printf("\nNo Registrations Yet!");
        return;
    }

    printf("\nMost Popular Course");
    printf("\nCourse ID: %d", popular->data.courseId);
    printf("\nCourse Name: %s", popular->data.courseName);
    printf("\nTotal Registrations: %d\n", max);
}

void reportsAnalytics()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n       REPORTS AND ANALYTICS");
        printf("\n================================");
        printf("\n1. Summary Report");
        printf("\n2. Course Wise Report");
        printf("\n3. Most Popular Course");
        printf("\n4. Back To Main Menu");
        printf("\n================================");
        printf("\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = 0;
        }

        switch(choice)
        {
            case 1: summaryreport(); break;
            case 2: coursereport(); break;
            case 3: popularcourse(); break;
            case 4: printf("\nReturning To Main Menu..."); break;
            default: printf("\nInvalid Choice!");
        }
    }while(choice != 4);
}
