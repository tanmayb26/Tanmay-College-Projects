#ifndef EXAMINATION_H
#define EXAMINATION_H
typedef struct {
    int id;
    char name[60], department[50];
} Course;
typedef struct {
    int id, semester, maxMarks, passMarks;
    char code[20], name[60], course[50];
} Subject;
typedef struct {
    int id, semester;
    char name[60], date[20];
} Examination;
void addCourse(void);
void viewCourses(void);
void addSubject(void);
void viewSubjects(void);
void createExamination(void);
void viewExaminations(void);
int findSubject(int id, Subject *out);
#endif
