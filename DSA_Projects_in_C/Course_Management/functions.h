#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structures.h"

// COURSE
void addCourse();
void displayCourses();
void searchCourse();
void updateCourse();
void deleteCourse();
void sortCourses();
void courseManagement();

// STUDENT
void addstudent();
void displaystudent();
void searchstudent();
void updatestudent();
void deletestudent();
void sortstudent();
void swapstudent(struct student *a, struct student *b);
void viewstudentregistration();
void studentManagement();

// REGISTRATION
void registerstudent();
void displayregistration();
void searchregistration();
void viewstudentcourse();
void viewcoursestudent();
void cancelregistration();
void completeregistration();
void registrationManagement();

// WAITING LIST
void addwaiting();
void displaywaiting();
void processwaiting();
void removewaiting();
void waitingListManagement();

// UNDO
void pushOperation(int type, int id, int studentID, int courseID);
void undoLastOperation();

// HISTORY
void addHistory(char action[], int id);
void displayHistory();

// REPORTS
void summaryreport();
void coursereport();
void popularcourse();
void reportsAnalytics();

// MAIN
void saveRecords();
void mainMenu();

#endif
