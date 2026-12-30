#ifndef REPORT_H
#define REPORT_H
#include "common.h"
void displayEmergencyReport(const ProcessedEmergency *head);
void freeAll(Emergency *pending, Emergency *current, Resource *resources,
             ProcessedEmergency *report);
#endif
