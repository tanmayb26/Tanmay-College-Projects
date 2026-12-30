#ifndef RESULTS_H
#define RESULTS_H
typedef struct {
    int roll, total, subjects;
    float percentage;
    char grade[4], status[10];
} Result;
void calculateGrades(void);
void generateStudentResult(void);
void generateMarksheet(void);
void searchResultByRoll(void);
void displayRanking(void);
void displaySubjectReport(void);
void displayClassReport(void);
void displayFailedStudents(void);
void displayTopTen(void);
#endif
