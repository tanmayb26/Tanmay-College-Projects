#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include "examination.h"
#include "marks.h"
#include "results.h"

static void createDataFiles(void){
    const char *names[]={"data/students.dat","data/subjects.dat","data/examinations.dat","data/marks.dat","data/results.dat","data/courses.dat"};
    int i;for(i=0;i<6;i++){FILE *fp=fopen(names[i],"ab");if(fp)fclose(fp);}
}
static void showMenu(void){
    puts("\n========== EXAMINATION AND RESULTS MANAGEMENT SYSTEM ==========");
    puts(" 1. Add Student");puts(" 2. View Students");puts(" 3. Add Course");puts(" 4. Add Subject");
    puts(" 5. Create Examination");puts(" 6. Enter Student Marks");puts(" 7. View Student Marks");
    puts(" 8. Calculate Grades");puts(" 9. Generate Student Result");puts("10. Generate Marksheet");
    puts("11. Search Result by Roll Number");puts("12. Display Student Ranking");puts("13. Display Subject-wise Report");
    puts("14. Display Class-wise Report");puts("15. Display Failed Students");puts("16. Display Top 10 Students");
    puts("17. Update Marks");puts("18. Revaluation Management");puts("19. Delete Student");puts(" 0. Exit");
    printf("\nEnter your choice: ");
}
int main(void){
    int ch;createDataFiles();
    do{
        showMenu();if(scanf("%d",&ch)!=1){puts("Invalid input.");break;}
        switch(ch){
            case 1:addStudent();break;case 2:viewStudents();break;
            case 3:addCourse();break;case 4:addSubject();break;
            case 5:createExamination();break;case 6:enterStudentMarks();break;
            case 7:viewStudentMarks();break;case 8:calculateGrades();break;
            case 9:generateStudentResult();break;case 10:generateMarksheet();break;
            case 11:searchResultByRoll();break;case 12:displayRanking();break;
            case 13:displaySubjectReport();break;case 14:displayClassReport();break;
            case 15:displayFailedStudents();break;case 16:displayTopTen();break;
            case 17:updateStudentMarks();break;
            case 18:puts("\nRevaluation: verify the student's marks and use option 17 (Update Marks) to enter approved revised marks.");break;
            case 19:deleteStudent();break;case 0:puts("Thank you for using the system.");break;
            default:puts("Invalid choice. Please select 0 to 19.");
        }
    }while(ch!=0);
    return 0;
}
