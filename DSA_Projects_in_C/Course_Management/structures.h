#ifndef STRUCTURES_H
#define STRUCTURES_H

struct course
{
    int courseId;
    char courseName[100];
    char description[200];
    int duration;
    float fees;
    int capacity;
    int enrolledCount;
    int status;
};

struct CourseNode
{
    struct course data;
    struct CourseNode *next;
};

extern struct CourseNode *head;

struct student
{   
    int studentID;
    char name[50];
    char gender[5];
    char email[100];
    char mobile[15];
    char address[50];
    char addmissiondate[20];
    char status[50];

    struct student *next;
};

extern struct student *studentHead;

struct Registration
{
    int registrationID;
    int studentID;
    int courseID;
    char status[50];

    struct Registration *next;
};

extern struct Registration *registrationHead;

// WAITING LIST (queue)
struct Waiting
{
    int studentID;
    int courseID;

    struct Waiting *next;
};

extern struct Waiting *waitingHead;

// UNDO (stack)
// type 1 = Add Course, 2 = Add Student, 3 = Register Student, 4 = Cancel Registration
struct Operation
{
    int type;
    int id;
    int studentID;
    int courseID;

    struct Operation *next;
};

extern struct Operation *undoTop;

// ACTIVITY HISTORY
struct History
{
    char action[50];
    int id;

    struct History *next;
};

extern struct History *historyHead;

#endif
