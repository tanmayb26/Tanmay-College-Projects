#ifndef PROCESSING_H
#define PROCESSING_H
#include "common.h"

void processNextEmergency(Emergency **pending, Emergency **current);
void allocateResource(Emergency **current, Resource *resources,
                      ProcessedEmergency **reportHead, ProcessedEmergency **reportTail);

#endif
