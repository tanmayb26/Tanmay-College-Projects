#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "emergency.h"

static void readLine(char *buffer, int size) {
    size_t n;
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    n = strlen(buffer);
    if (n > 0 && buffer[n - 1] == '\n') buffer[n - 1] = '\0';
    else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int readInt(const char *prompt) {
    char line[100], *end;
    long value;
    for (;;) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (line[0] != '\0' && *end == '\0') return (int)value;
        printf("Please enter a valid number.\n");
    }
}

int emergencyIdExists(const Emergency *head, int id) {
    while (head) {
        if (head->request_id == id) return 1;
        head = head->next;
    }
    return 0;
}

void registerEmergency(Emergency **head) {
    Emergency *node, *cur;
    int id, priority;

    id = readInt("Enter Request ID: ");
    if (id <= 0 || emergencyIdExists(*head, id)) {
        printf("Invalid or duplicate Request ID.\n");
        return;
    }

    node = (Emergency *)malloc(sizeof(Emergency));
    if (!node) {
        printf("Memory allocation failed.\n");
        return;
    }
    node->request_id = id;
    node->next = NULL;

    printf("Enter Person Name: ");
    readLine(node->person_name, NAME_LEN);
    printf("Enter Emergency Type: ");
    readLine(node->emergency_type, TYPE_LEN);

    printf("\nPriority: 1-Critical  2-High  3-Medium  4-Low\n");
    for (;;) {
        priority = readInt("Enter Priority (1-4): ");
        if (priority >= 1 && priority <= 4) break;
        printf("Priority must be between 1 and 4.\n");
    }
    node->priority = priority;

    /* Sorted linked list acts as a priority queue.
       <= keeps earlier requests first when priorities are equal (FIFO). */
    if (*head == NULL || priority < (*head)->priority) {
        node->next = *head;
        *head = node;
    } else {
        cur = *head;
        while (cur->next && cur->next->priority <= priority)
            cur = cur->next;
        node->next = cur->next;
        cur->next = node;
    }
    printf("Emergency Registered Successfully!\n");
}

void displayPendingEmergencies(const Emergency *head) {
    if (!head) {
        printf("No pending emergencies.\n");
        return;
    }
    printf("\n%-10s %-20s %-20s %-10s\n", "ID", "Person", "Emergency", "Priority");
    printf("----------------------------------------------------------------\n");
    while (head) {
        const char *p = head->priority == 1 ? "CRITICAL" :
                        head->priority == 2 ? "HIGH" :
                        head->priority == 3 ? "MEDIUM" : "LOW";
        printf("%-10d %-20.20s %-20.20s %-10s\n",
               head->request_id, head->person_name, head->emergency_type, p);
        head = head->next;
    }
}

Emergency *takeHighestPriorityEmergency(Emergency **head) {
    Emergency *picked;
    if (!head || !*head) return NULL;
    picked = *head;
    *head = (*head)->next;
    picked->next = NULL;
    return picked;
}
