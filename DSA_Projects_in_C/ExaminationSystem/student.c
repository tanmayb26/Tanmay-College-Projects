#include <stdio.h>
#include <string.h>
#include "student.h"
#define FILE_NAME "data/students.dat"

int findStudent(int roll, Student *out) {
    FILE *fp=fopen(FILE_NAME,"rb"); Student s;
    if(!fp) return 0;
    while(fread(&s,sizeof s,1,fp)==1) if(s.roll==roll){ if(out)*out=s; fclose(fp); return 1; }
    fclose(fp); return 0;
}
void addStudent(void) {
    Student s; FILE *fp;
    puts("\n--- Add Student ---");
    printf("Student ID: "); if(scanf("%d",&s.id)!=1)return;
    printf("Roll number: "); scanf("%d",&s.roll);
    if(findStudent(s.roll,NULL)){ puts("Roll number already exists."); return; }
    printf("Full name: "); scanf(" %59[^\n]",s.name);
    printf("Course: "); scanf(" %49[^\n]",s.course);
    printf("Department: "); scanf(" %49[^\n]",s.department);
    printf("Semester: "); scanf("%d",&s.semester);
    printf("Mobile: "); scanf("%19s",s.mobile);
    printf("Email: "); scanf("%59s",s.email);
    printf("Admission year: "); scanf("%d",&s.admissionYear);
    fp=fopen(FILE_NAME,"ab");
    if(!fp){ puts("Cannot open student data file. Check data folder."); return; }
    fwrite(&s,sizeof s,1,fp); fclose(fp); puts("Student added successfully.");
}
void viewStudents(void) {
    FILE *fp=fopen(FILE_NAME,"rb"); Student s; int n=0;
    puts("\n--- View Students ---");
    if(!fp){ puts("No student data found."); return; }
    while(fread(&s,sizeof s,1,fp)==1){
        printf("ID:%d | Roll:%d | Name:%s | Course:%s | Department:%s | Semester:%d\n",
               s.id,s.roll,s.name,s.course,s.department,s.semester); n++;
    }
    fclose(fp); if(!n)puts("No students found.");
}
void deleteStudent(void) {
    FILE *in=fopen(FILE_NAME,"rb"), *out=fopen("data/students.tmp","wb");
    Student s; int roll,found=0;
    puts("\n--- Delete Student ---");
    if(!in||!out){if(in)fclose(in);if(out)fclose(out);puts("Cannot open student data.");return;}
    printf("Enter roll number: ");scanf("%d",&roll);
    while(fread(&s,sizeof s,1,in)==1){if(s.roll==roll)found=1;else fwrite(&s,sizeof s,1,out);}
    fclose(in);fclose(out);remove(FILE_NAME);rename("data/students.tmp",FILE_NAME);
    puts(found?"Student deleted successfully.":"Student not found.");
}
