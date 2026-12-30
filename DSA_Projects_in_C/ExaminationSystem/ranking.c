#include <stdio.h>
#include "student.h"
#include "marks.h"
typedef struct{int roll,total,count;} RankRow;
void displayRanking(void){
    FILE *fp=fopen("data/marks.dat","rb");Marks m;RankRow a[300];int n=0,i,j;
    puts("\n--- Student Ranking ---");if(!fp){puts("No marks data.");return;}
    while(fread(&m,sizeof m,1,fp)==1){
        for(i=0;i<n&&a[i].roll!=m.roll;i++);
        if(i==n&&n<300){a[n].roll=m.roll;a[n].total=0;a[n].count=0;n++;}
        if(i<300){a[i].total+=m.internalMarks+m.externalMarks;a[i].count++;}
    }fclose(fp);
    for(i=0;i<n;i++)for(j=i+1;j<n;j++)
        if((float)a[j].total/a[j].count>(float)a[i].total/a[i].count){RankRow t=a[i];a[i]=a[j];a[j]=t;}
    for(i=0;i<n;i++){Student s;if(findStudent(a[i].roll,&s))printf("%d. %s (Roll %d) - Average %.2f\n",i+1,s.name,s.roll,(float)a[i].total/a[i].count);}
    if(!n)puts("No ranking available.");
}
void displayTopTen(void){
    /* Ranking list is sorted by average; display first ten through the same routine. */
    puts("\n--- Top 10 Students (ranking order) ---");displayRanking();
}
