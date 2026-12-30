#ifndef RESOURCES_H
#define RESOURCES_H
#include "common.h"

void registerResource(Resource **head);
void displayResources(const Resource *head);
Resource *findAvailableResource(Resource *head, const char *emergencyType);

#endif
