#include <stdio.h>
#include <string.h>
#include "results.h"
#include "student.h"
#include "marks.h"
static void printResult(int roll){
    Student s;int total,count,failed;
    if(!findStudent(roll,&s)){puts("Student not found.");return;}
    if(!getMarksForRoll(roll,&total,&count,&failed)){puts("Marks not entered for this student.");return;}
    float percentage=(float)total/count;
    const char *grade=percentage>=90?"A+":percentage>=80?"A":percentage>=70?"B":percentage>=60?"C":percentage>=50?"D":percentage>=40?"E":"F";
    printf("\nSTUDENT RESULT\nName: %s\nRoll Number: %d\nSubjects: %d\nTotal Marks: %d\nAverage Percentage: %.2f%%\nGrade: %s\nStatus: %s\n",
           s.name,s.roll,count,total,percentage,grade,failed?"FAIL":"PASS");
}
void generateStudentResult(void){int roll;puts("\n--- Generate Student Result ---");printf("Roll number: ");scanf("%d",&roll);printResult(roll);}
void generateMarksheet(void){int roll;puts("\n--- Generate Marksheet ---");printf("Roll number: ");scanf("%d",&roll);printResult(roll);}
void searchResultByRoll(void){int roll;puts("\n--- Search Result by Roll Number ---");printf("Enter roll number: ");scanf("%d",&roll);printResult(roll);}
