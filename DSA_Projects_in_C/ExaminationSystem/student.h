#ifndef STUDENT_H
#define STUDENT_H
typedef struct {
    int id, roll, semester, admissionYear;
    char name[60], course[50], department[50], mobile[20], email[60];
} Student;
void addStudent(void);
void viewStudents(void);
void deleteStudent(void);
int findStudent(int roll, Student *out);
#endif
