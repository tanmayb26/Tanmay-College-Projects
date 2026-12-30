/* main.c
   Main menu, Save All Records and main() */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

// SAVE ALL RECORDS (writes to records.txt)

void saveRecords()
{
    FILE *fp;
    struct CourseNode *c;
    struct student *st;
    struct Registration *r;
    struct Waiting *w;

    fp = fopen("records.txt", "w");

    if(fp == NULL)
    {
        printf("\nUnable To Save Records!");
        return;
    }

    fprintf(fp, "COURSES\n");
    c = head;

    while(c != NULL)
    {
        fprintf(fp, "%d | %s | %s | %d | %.2f | %d | %d | %d\n",
                c->data.courseId, c->data.courseName, c->data.description,
                c->data.duration, c->data.fees, c->data.capacity,
                c->data.enrolledCount, c->data.status);
        c = c->next;
    }

    fprintf(fp, "\nSTUDENTS\n");
    st = studentHead;

    while(st != NULL)
    {
        fprintf(fp, "%d | %s | %s | %s | %s | %s | %s | %s\n",
                st->studentID, st->name, st->gender, st->email,
                st->mobile, st->address, st->addmissiondate, st->status);
        st = st->next;
    }

    fprintf(fp, "\nREGISTRATIONS\n");
    r = registrationHead;

    while(r != NULL)
    {
        fprintf(fp, "%d | %d | %d | %s\n",
                r->registrationID, r->studentID, r->courseID, r->status);
        r = r->next;
    }

    fprintf(fp, "\nWAITING LIST\n");
    w = waitingHead;

    while(w != NULL)
    {
        fprintf(fp, "%d | %d\n", w->studentID, w->courseID);
        w = w->next;
    }

    fclose(fp);

    addHistory("Records Saved", 0);

    printf("\nAll Records Saved Successfully In records.txt");
}

// MAIN MENU
void mainMenu()
{
    int choice;

    do
    {
        printf("\n\n========================================");
        printf("\n       COURSE MANAGEMENT PORTAL");
        printf("\n========================================");
        printf("\n1. Course Management");
        printf("\n2. Student Management");
        printf("\n3. Course Registration");
        printf("\n4. Waiting List Management");
        printf("\n5. Reports and Analytics");
        printf("\n6. Undo Last Operation");
        printf("\n7. View Activity History");
        printf("\n8. Save All Records");
        printf("\n9. Exit");
        printf("\n========================================");
        printf("\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            while(getchar() != '\n');
            choice = 0;
        }

        switch(choice)
        {
            case 1: courseManagement(); break;
            case 2: studentManagement(); break;
            case 3: registrationManagement(); break;
            case 4: waitingListManagement(); break;
            case 5: reportsAnalytics(); break;
            case 6: undoLastOperation(); break;
            case 7: displayHistory(); break;
            case 8: saveRecords(); break;
            case 9: printf("\nThank You For Using Course Management Portal!"); break;
            default: printf("\nInvalid Choice!");
        }
    }while(choice != 9);
}

int main()
{
    mainMenu();
    return 0;
}
