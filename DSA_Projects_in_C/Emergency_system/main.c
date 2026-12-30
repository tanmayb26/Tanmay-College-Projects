#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "emergency.h"
#include "resources.h"
#include "processing.h"
#include "report.h"

int main(void) {
    Emergency *pending = NULL, *current = NULL;
    Resource *resources = NULL;
    ProcessedEmergency *reportHead = NULL, *reportTail = NULL;
    char line[40], *end;
    int choice;

    for (;;) {
        printf("\n==============================================\n");
        printf("                  RESQNET\n");
        printf("       EMERGENCY RESOURCE ALLOCATION\n");
        printf("==============================================\n");
        printf("1. Register Emergency\n");
        printf("2. Display Pending Emergencies\n");
        printf("3. Register Resources\n");
        printf("4. View Available Resources\n");
        printf("5. Process Emergency\n");
        printf("6. Allocate Resource\n");
        printf("7. Emergency Report\n");
        printf("8. Exit\n");
        printf("----------------------------------------------\n");
        printf("Enter Your Choice: ");

        if (!fgets(line, sizeof(line), stdin)) break;
        choice = (int)strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\n') end++;
        if (line[0] == '\0' || *end != '\0') choice = 0;

        switch (choice) {
            case 1: registerEmergency(&pending); break;
            case 2: displayPendingEmergencies(pending); break;
            case 3: registerResource(&resources); break;
            case 4: displayResources(resources); break;
            case 5: processNextEmergency(&pending, &current); break;
            case 6: allocateResource(&current, resources, &reportHead, &reportTail); break;
            case 7: displayEmergencyReport(reportHead); break;
            case 8:
                freeAll(pending, current, resources, reportHead);
                printf("Thank you for using RESQNET.\n");
                return 0;
            default: printf("Invalid choice. Please select 1 to 8.\n");
        }
    }
    freeAll(pending, current, resources, reportHead);
    return 0;
}
