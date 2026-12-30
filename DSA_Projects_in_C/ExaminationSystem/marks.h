#ifndef MARKS_H
#define MARKS_H
typedef struct {
    int roll, subjectId, examId, internalMarks, externalMarks;
} Marks;
void enterStudentMarks(void);
void viewStudentMarks(void);
void updateStudentMarks(void);
int getMarksForRoll(int roll, int *total, int *count, int *failed);
#endif
