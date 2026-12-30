# Course Management Portal (C, Linked List / Stack / Queue)
TO VIEW PROPER ENTER :- ctrl + shift + V

## Compile and run

    gcc *.c -o portal
    ./portal        (Windows: portal.exe)

## Folder structure
    COURSE_MANAGEMENT_PORTAL/
    |-- main.c            main menu, Save All Records, main()
    |-- course.c          course module
    |-- student.c         student module
    |-- registration.c    registration module
    |-- waitinglist.c     waiting list (Queue)
    |-- undo.c            undo (Stack)
    |-- history.c         activity history
    |-- reports.c         reports and analytics
    |-- structures.h      all structs + extern global heads
    |-- functions.h       all function prototypes
    `-- Data/             courses.dat, students.dat, registrations.dat

# Course Management System – Team Distribution

| Member | Name | Files | Functions & Responsibilities |
|:---:|---|---|---|
| Member 1 | Harshad Kadam | `main.c`, `course.c`, `structures.h`, `functions.h` | **Course Management:** Add, Display, Search, Update, Deactivate, Sort. <br> **Other:** mainMenu, saveRecords, Project Integration |
| Member 2 | Tanmay Bhitale | `student.c`, `reports.c` | **Student Management:** Add, Display, Search, Update, Delete, Sort, View Registration. <br> **Reports & Analytics:** Summary, Course-wise Reports, Most Popular Courses |
| Member 3 | Tanaya Deshmukh | `registration.c`, `history.c` | **Course Registration:** Register, Display, Search, View Student's Courses, View Course's Students, Cancel, Complete. <br> **Other:** Activity History |
| Member 4 | Amruta Dharade | `waitinglist.c`, `undo.c` | **Waiting List using Queue:** Add, Display, Register Next, Remove. <br> **Undo using Stack:** pushOperation, undoLastOperation |


## Data structures used
- Singly linked list: courses, students, registrations, history
- Queue (FIFO, insert at end / remove from front): waiting list
- Stack (LIFO, push/pop at top): undo
- Bubble/selection style sorting on linked lists: course sort, student sort
