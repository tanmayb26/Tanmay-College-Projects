#ifndef EMERGENCY_H
#define EMERGENCY_H
#include "common.h"

void registerEmergency(Emergency **head);
void displayPendingEmergencies(const Emergency *head);
Emergency *takeHighestPriorityEmergency(Emergency **head);
int emergencyIdExists(const Emergency *head, int id);

#endif
