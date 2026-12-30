#include <stdio.h>
#include "marks.h"
#include "student.h"
#include "examination.h"
#define FILE_NAME "data/marks.dat"
void enterStudentMarks(void){
    Marks m;Student st;Subject sub;FILE *fp;
    puts("\n--- Enter Student Marks ---");
    printf("Roll number: ");scanf("%d",&m.roll);
    if(!findStudent(m.roll,&st)){puts("Student not found. Add student first.");return;}
    printf("Subject ID: ");scanf("%d",&m.subjectId);
    if(!findSubject(m.subjectId,&sub)){puts("Subject not found. Add subject first.");return;}
    printf("Examination ID: ");scanf("%d",&m.examId);
    printf("Internal marks: ");scanf("%d",&m.internalMarks);
    printf("External marks: ");scanf("%d",&m.externalMarks);
    if(m.internalMarks<0||m.externalMarks<0||m.internalMarks+m.externalMarks>sub.maxMarks){puts("Invalid marks. Total exceeds maximum marks.");return;}
    fp=fopen(FILE_NAME,"ab");if(!fp){puts("Cannot open marks file.");return;}
    fwrite(&m,sizeof m,1,fp);fclose(fp);puts("Marks entered successfully.");
}
void viewStudentMarks(void){
    Marks m;FILE *fp=fopen(FILE_NAME,"rb");Student s;int n=0;
    puts("\n--- View Student Marks ---");if(!fp){puts("No marks data.");return;}
    while(fread(&m,sizeof m,1,fp)==1){if(findStudent(m.roll,&s))printf("Roll:%d | %s | Subject ID:%d | Exam:%d | Internal:%d | External:%d | Total:%d\n",m.roll,s.name,m.subjectId,m.examId,m.internalMarks,m.externalMarks,m.internalMarks+m.externalMarks);n++;}
    fclose(fp);if(!n)puts("No marks entered.");
}
void updateStudentMarks(void){
    FILE *fp=fopen(FILE_NAME,"rb+");Marks m;Subject sub;int roll,id,found=0;
    puts("\n--- Update Marks ---");if(!fp){puts("No marks data.");return;}
    printf("Roll number: ");scanf("%d",&roll);printf("Subject ID: ");scanf("%d",&id);
    while(fread(&m,sizeof m,1,fp)==1)if(m.roll==roll&&m.subjectId==id){
        long pos=ftell(fp)-sizeof m;
        printf("New internal marks: ");scanf("%d",&m.internalMarks);
        printf("New external marks: ");scanf("%d",&m.externalMarks);
        if(findSubject(id,&sub)&&m.internalMarks>=0&&m.externalMarks>=0&&m.internalMarks+m.externalMarks<=sub.maxMarks){
            fseek(fp,pos,SEEK_SET);fwrite(&m,sizeof m,1,fp);found=1;
        } break;
    }
    fclose(fp);puts(found?"Marks updated successfully.":"Record not found or marks invalid.");
}
int getMarksForRoll(int roll,int *total,int *count,int *failed){
    FILE *fp=fopen(FILE_NAME,"rb");Marks m;Subject s;
    *total=0;*count=0;*failed=0;if(!fp)return 0;
    while(fread(&m,sizeof m,1,fp)==1)if(m.roll==roll){
        int t=m.internalMarks+m.externalMarks;*total+=t;(*count)++;
        if(findSubject(m.subjectId,&s)&&t<s.passMarks)(*failed)++;
    }
    fclose(fp);return *count;
}
