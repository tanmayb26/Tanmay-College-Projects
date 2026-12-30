#include <stdio.h>
#include "examination.h"
#define FILE_NAME "data/subjects.dat"
int findSubject(int id, Subject *out){
    FILE *fp=fopen(FILE_NAME,"rb");Subject s;if(!fp)return 0;
    while(fread(&s,sizeof s,1,fp)==1)if(s.id==id){if(out)*out=s;fclose(fp);return 1;}
    fclose(fp);return 0;
}
void addSubject(void){
    Subject s;FILE *fp;puts("\n--- Add Subject ---");
    printf("Subject ID: ");scanf("%d",&s.id);
    printf("Subject code: ");scanf("%19s",s.code);
    printf("Subject name: ");scanf(" %59[^\n]",s.name);
    printf("Course: ");scanf(" %49[^\n]",s.course);
    printf("Semester: ");scanf("%d",&s.semester);
    printf("Maximum marks: ");scanf("%d",&s.maxMarks);
    printf("Passing marks: ");scanf("%d",&s.passMarks);
    if(s.maxMarks<=0||s.passMarks<0||s.passMarks>s.maxMarks){puts("Invalid marks limit.");return;}
    fp=fopen(FILE_NAME,"ab");if(!fp){puts("Cannot open subjects file.");return;}
    fwrite(&s,sizeof s,1,fp);fclose(fp);puts("Subject added successfully.");
}
void viewSubjects(void){
    Subject s;FILE *fp=fopen(FILE_NAME,"rb");int n=0;
    puts("\n--- View Subjects ---");if(!fp){puts("No subjects found.");return;}
    while(fread(&s,sizeof s,1,fp)==1){printf("ID:%d | Code:%s | Name:%s | Course:%s | Sem:%d | Max:%d | Pass:%d\n",s.id,s.code,s.name,s.course,s.semester,s.maxMarks,s.passMarks);n++;}
    fclose(fp);if(!n)puts("No subjects found.");
}
