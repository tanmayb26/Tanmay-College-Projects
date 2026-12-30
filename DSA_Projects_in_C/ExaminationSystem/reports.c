#include <stdio.h>
#include "student.h"
#include "marks.h"
#include "examination.h"
void displaySubjectReport(void){
    FILE *fp=fopen("data/marks.dat","rb");Marks m;int id,n=0;Student s;
    puts("\n--- Subject-wise Report ---");printf("Subject ID: ");scanf("%d",&id);
    if(!fp){puts("No marks data.");return;}
    while(fread(&m,sizeof m,1,fp)==1)if(m.subjectId==id){if(findStudent(m.roll,&s))printf("Roll:%d | %s | Total:%d\n",m.roll,s.name,m.internalMarks+m.externalMarks);n++;}
    fclose(fp);if(!n)puts("No records for this subject.");
}
void displayClassReport(void){
    FILE *fp=fopen("data/students.dat","rb");Student s;int sem,n=0;
    puts("\n--- Class-wise Report ---");printf("Semester: ");scanf("%d",&sem);
    if(!fp){puts("No student data.");return;}
    while(fread(&s,sizeof s,1,fp)==1)if(s.semester==sem){printf("Roll:%d | %s | %s\n",s.roll,s.name,s.course);n++;}
    fclose(fp);if(!n)puts("No students in this semester.");
}
void displayFailedStudents(void){
    FILE *fp=fopen("data/marks.dat","rb");Marks m;Subject sub;Student s;int n=0;
    puts("\n--- Failed Students ---");if(!fp){puts("No marks data.");return;}
    while(fread(&m,sizeof m,1,fp)==1)if(findSubject(m.subjectId,&sub)&&m.internalMarks+m.externalMarks<sub.passMarks){
        if(findStudent(m.roll,&s))
            printf("Roll:%d | %s | Subject:%s | Marks:%d\n",m.roll,s.name,sub.name,m.internalMarks+m.externalMarks);
        n++;
    }
    fclose(fp);if(!n)puts("No failed students found.");
}
