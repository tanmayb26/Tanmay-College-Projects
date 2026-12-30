#include <stdio.h>
#include "examination.h"
#define FILE_NAME "data/courses.dat"
void addCourse(void){
    Course c; FILE *fp;
    puts("\n--- Add Course ---");
    printf("Course ID: ");scanf("%d",&c.id);
    printf("Course name: ");scanf(" %59[^\n]",c.name);
    printf("Department: ");scanf(" %49[^\n]",c.department);
    fp=fopen(FILE_NAME,"ab");if(!fp){puts("Cannot open courses file.");return;}
    fwrite(&c,sizeof c,1,fp);fclose(fp);puts("Course added successfully.");
}
void viewCourses(void){
    Course c;FILE *fp=fopen(FILE_NAME,"rb");int n=0;
    puts("\n--- View Courses ---");if(!fp){puts("No courses found.");return;}
    while(fread(&c,sizeof c,1,fp)==1){printf("ID:%d | Course:%s | Department:%s\n",c.id,c.name,c.department);n++;}
    fclose(fp);if(!n)puts("No courses found.");
}
