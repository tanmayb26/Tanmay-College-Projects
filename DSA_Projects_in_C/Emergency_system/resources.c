#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "resources.h"

static void readLine(char *buffer, int size) {
    size_t n;
    if (fgets(buffer, size, stdin) == NULL) { buffer[0] = '\0'; return; }
    n = strlen(buffer);
    if (n && buffer[n - 1] == '\n') buffer[n - 1] = '\0';
    else { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} }
}
static int readInt(const char *prompt) {
    char line[100], *end; long v;
    for (;;) {
        printf("%s", prompt); readLine(line, sizeof(line));
        v = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (line[0] && *end == '\0') return (int)v;
        printf("Please enter a valid number.\n");
    }
}
static int resourceIdExists(const Resource *head, int id) {
    while (head) { if (head->resource_id == id) return 1; head = head->next; }
    return 0;
}
void registerResource(Resource **head) {
    Resource *node, *tail;
    int id;
    id = readInt("Enter Resource ID: ");
    if (id <= 0 || resourceIdExists(*head, id)) {
        printf("Invalid or duplicate Resource ID.\n"); return;
    }
    node = (Resource *)malloc(sizeof(Resource));
    if (!node) { printf("Memory allocation failed.\n"); return; }
    node->resource_id = id;
    printf("Enter Resource Name (e.g. Ambulance, Fire Engine, Doctor, Food Kit): ");
    readLine(node->resource_name, NAME_LEN);
    node->available = 1;
    node->next = NULL;
    if (!*head) *head = node;
    else {
        tail = *head;
        while (tail->next) tail = tail->next;
        tail->next = node;
    }
    printf("Resource Registered Successfully!\n");
}
void displayResources(const Resource *head) {
    if (!head) { printf("No resources registered.\n"); return; }
    printf("\n%-10s %-25s %-15s\n", "ID", "Resource", "Availability");
    printf("----------------------------------------------------\n");
    while (head) {
        printf("%-10d %-25.25s %-15s\n", head->resource_id,
               head->resource_name, head->available ? "Available" : "Allocated");
        head = head->next;
    }
}
static int containsIgnoreCase(const char *text, const char *word) {
    size_t i, j, n = strlen(text), m = strlen(word);
    if (m > n) return 0;
    for (i = 0; i + m <= n; i++) {
        for (j = 0; j < m; j++)
            if (tolower((unsigned char)text[i+j]) != tolower((unsigned char)word[j])) break;
        if (j == m) return 1;
    }
    return 0;
}
static int isCompatible(const char *resource, const char *emergency) {
    /* Classroom simulation rules. Unmatched emergency types can use any resource. */
    if (containsIgnoreCase(emergency, "accident") ||
        containsIgnoreCase(emergency, "medical") ||
        containsIgnoreCase(emergency, "injury") ||
        containsIgnoreCase(emergency, "health"))
        return containsIgnoreCase(resource, "ambulance") ||
               containsIgnoreCase(resource, "doctor") ||
               containsIgnoreCase(resource, "medical");
    if (containsIgnoreCase(emergency, "fire"))
        return containsIgnoreCase(resource, "fire");
    if (containsIgnoreCase(emergency, "rescue"))
        return containsIgnoreCase(resource, "rescue") ||
               containsIgnoreCase(resource, "team");
    if (containsIgnoreCase(emergency, "food"))
        return containsIgnoreCase(resource, "food");
    return 1;
}
Resource *findAvailableResource(Resource *head, const char *emergencyType) {
    /* Linear search through the resource linked list. */
    while (head) {
        if (head->available && isCompatible(head->resource_name, emergencyType))
            return head;
        head = head->next;
    }
    return NULL;
}
