/* history.c
   Activity history module (linked list) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"

struct History *historyHead = NULL;

// ACTIVITY HISTORY

void addHistory(char action[], int id)
{
    struct History *newNode, *temp;

    newNode = (struct History*)malloc(sizeof(struct History));

    if(newNode == NULL)
    {
        return;
    }

    strcpy(newNode->action, action);
    newNode->id = id;
    newNode->next = NULL;

    if(historyHead == NULL)
    {
        historyHead = newNode;
    }
    else
    {
        temp = historyHead;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }
}

void displayHistory()
{
    struct History *temp;
    int count = 1;

    if(historyHead == NULL)
    {
        printf("\nNo Activity Yet!");
        return;
    }

    printf("\n========== ACTIVITY HISTORY ==========");

    temp = historyHead;

    while(temp != NULL)
    {
        printf("\n%d. %s (ID: %d)", count, temp->action, temp->id);

        count++;
        temp = temp->next;
    }

    printf("\n");
}
