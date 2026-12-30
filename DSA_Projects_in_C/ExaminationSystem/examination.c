#include <stdio.h>
#include "examination.h"
#define FILE_NAME "data/examinations.dat"
void createExamination(void){
    Examination e;FILE *fp;puts("\n--- Create Examination ---");
    printf("Examination ID: ");scanf("%d",&e.id);
    printf("Examination name: ");scanf(" %59[^\n]",e.name);
    printf("Semester: ");scanf("%d",&e.semester);
    printf("Date (DD-MM-YYYY): ");scanf("%19s",e.date);
    fp=fopen(FILE_NAME,"ab");if(!fp){puts("Cannot open examinations file.");return;}
    fwrite(&e,sizeof e,1,fp);fclose(fp);puts("Examination created successfully.");
}
void viewExaminations(void){
    Examination e;FILE *fp=fopen(FILE_NAME,"rb");int n=0;
    puts("\n--- View Examinations ---");if(!fp){puts("No examinations found.");return;}
    while(fread(&e,sizeof e,1,fp)==1){printf("ID:%d | %s | Semester:%d | Date:%s\n",e.id,e.name,e.semester,e.date);n++;}
    fclose(fp);if(!n)puts("No examinations found.");
}
