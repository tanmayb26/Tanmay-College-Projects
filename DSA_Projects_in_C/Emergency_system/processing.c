#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "processing.h"
#include "emergency.h"
#include "resources.h"

void processNextEmergency(Emergency **pending, Emergency **current) {
    if (*current) {
        printf("An emergency is already selected. Allocate a resource first.\n");
        return;
    }
    *current = takeHighestPriorityEmergency(pending);
    if (!*current) {
        printf("No pending emergencies to process.\n");
        return;
    }
    printf("\n========== EMERGENCY PROCESSING ==========\n");
    printf("Request ID : %d\n", (*current)->request_id);
    printf("Person     : %s\n", (*current)->person_name);
    printf("Emergency  : %s\n", (*current)->emergency_type);
    printf("Priority   : %s\n", (*current)->priority == 1 ? "CRITICAL" :
           (*current)->priority == 2 ? "HIGH" :
           (*current)->priority == 3 ? "MEDIUM" : "LOW");
    printf("Highest-priority request selected.\n");
    printf("Now choose Allocate Resource (Menu 6).\n");
}

void allocateResource(Emergency **current, Resource *resources,
                      ProcessedEmergency **reportHead, ProcessedEmergency **reportTail) {
    Resource *chosen;
    ProcessedEmergency *record;
    if (!*current) {
        printf("No emergency selected. First use Process Emergency.\n");
        return;
    }
    chosen = findAvailableResource(resources, (*current)->emergency_type);
    if (!chosen) {
        printf("No compatible available resource found.\n");
        printf("The selected emergency is kept. Register a suitable resource and retry.\n");
        return;
    }
    record = (ProcessedEmergency *)malloc(sizeof(ProcessedEmergency));
    if (!record) { printf("Memory allocation failed.\n"); return; }

    chosen->available = 0;
    record->request_id = (*current)->request_id;
    strcpy(record->person_name, (*current)->person_name);
    strcpy(record->emergency_type, (*current)->emergency_type);
    record->priority = (*current)->priority;
    record->resource_id = chosen->resource_id;
    strcpy(record->resource_name, chosen->resource_name);
    record->next = NULL;

    if (!*reportHead) *reportHead = record;
    else (*reportTail)->next = record;
    *reportTail = record;

    printf("\nAllocated Resource: %s (ID: %d)\n", chosen->resource_name, chosen->resource_id);
    printf("Emergency Processed Successfully!\n");
    free(*current);
    *current = NULL;
}
