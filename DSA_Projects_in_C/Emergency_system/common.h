#ifndef COMMON_H
#define COMMON_H

#define NAME_LEN 50
#define TYPE_LEN 50

typedef struct Emergency {
    int request_id;
    char person_name[NAME_LEN];
    char emergency_type[TYPE_LEN];
    int priority;
    struct Emergency *next;
} Emergency;

typedef struct Resource {
    int resource_id;
    char resource_name[NAME_LEN];
    int available; /* 1 = available, 0 = allocated */
    struct Resource *next;
} Resource;

typedef struct ProcessedEmergency {
    int request_id;
    char person_name[NAME_LEN];
    char emergency_type[TYPE_LEN];
    int priority;
    int resource_id;
    char resource_name[NAME_LEN];
    struct ProcessedEmergency *next;
} ProcessedEmergency;

#endif
