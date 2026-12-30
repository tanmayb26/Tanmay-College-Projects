#include <stdio.h>
void calculateGrades(void){
    int marks;puts("\n--- Calculate Grade ---");
    printf("Enter percentage (0-100): ");if(scanf("%d",&marks)!=1)return;
    if(marks<0||marks>100){puts("Enter percentage between 0 and 100.");return;}
    if(marks>=90)puts("Grade: A+");else if(marks>=80)puts("Grade: A");
    else if(marks>=70)puts("Grade: B");else if(marks>=60)puts("Grade: C");
    else if(marks>=50)puts("Grade: D");else if(marks>=40)puts("Grade: E");else puts("Grade: F");
}
