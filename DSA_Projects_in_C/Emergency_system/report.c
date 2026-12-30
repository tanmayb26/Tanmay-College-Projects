#include <stdio.h>
#include <stdlib.h>
#include "report.h"

void displayEmergencyReport(const ProcessedEmergency *head) {
    if (!head) { printf("No processed emergencies yet.\n"); return; }
    printf("\n================ EMERGENCY REPORT ================\n");
    printf("%-8s %-18s %-18s %-9s %-10s %-20s\n",
           "ID", "Person", "Emergency", "Priority", "ResourceID", "Resource");
    printf("--------------------------------------------------------------------------------------\n");
    while (head) {
        const char *p = head->priority == 1 ? "CRITICAL" :
                        head->priority == 2 ? "HIGH" :
                        head->priority == 3 ? "MEDIUM" : "LOW";
        printf("%-8d %-18.18s %-18.18s %-9s %-10d %-20.20s\n",
               head->request_id, head->person_name, head->emergency_type,
               p, head->resource_id, head->resource_name);
        head = head->next;
    }
}
void freeAll(Emergency *pending, Emergency *current, Resource *resources,
             ProcessedEmergency *report) {
    Emergency *e;
    Resource *r;
    ProcessedEmergency *p;
    while (pending) { e = pending; pending = pending->next; free(e); }
    free(current);
    while (resources) { r = resources; resources = resources->next; free(r); }
    while (report) { p = report; report = report->next; free(p); }
}
