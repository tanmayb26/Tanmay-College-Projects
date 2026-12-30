# Examination and Results Management System

A modular C programming project using file handling (`.dat` files).

## Project structure

```text
ExaminationSystem/
├── main.c
├── student.c
├── course.c
├── subject.c
├── examination.c
├── marks.c
├── grading.c
├── results.c
├── ranking.c
├── reports.c
├── student.h
├── examination.h
├── marks.h
├── results.h
├── data/
│   ├── students.dat
│   ├── subjects.dat
│   ├── examinations.dat
│   ├── marks.dat
│   └── results.dat
└── README.md
```

## Run using GCC

Open this folder in VS Code. Open Terminal and run:

```bash
gcc main.c student.c course.c subject.c examination.c marks.c grading.c results.c ranking.c reports.c -o examination
```

PowerShell:
```powershell
.\examination.exe
```

## Suggested demonstration order

1. Add Student
2. View Students
3. Add Course
4. Add Subject
5. Create Examination
6. Enter Student Marks
7. View Student Marks
8. Calculate Grades
9. Generate Student Result
10. Generate Marksheet
11. Search Result by Roll Number
12. Display Student Ranking
13. Display Subject-wise Report
14. Display Class-wise Report
15. Display Failed Students
16. Display Top 10 Students
17. Update Marks
18. Revaluation Management (approved revised marks are entered through option 17)
19. Delete Student

The program creates the required data files when it starts. Keep the `data` folder beside the C source files and run the program from the project folder.
