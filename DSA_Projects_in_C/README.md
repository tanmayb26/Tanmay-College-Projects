

# Tanmay College Projects

This repository contains my Engineering College Projects and C Programming Assignments.

## Projects

### 1. Emergency_system
Emergency Management System developed using C programming.

**Compile Command:**
```bash
gcc main.c emergency.c resources.c processing.c report.c -o EmergencySystem.exe
```

**Run Command:**
```powershell
.\EmergencySystem.exe
```

### 2. Billing_system
Billing Management System developed using C and MySQL.

**Compile Command:**
```bash
gcc billing.c -o billing.exe -I"C:\Program Files\MySQL\MySQL Server 8.0\include" -L"C:\Program Files\MySQL\MySQL Server 8.0\lib" -lmysql
```

**Run Command:**
```powershell
.\billing.exe
```

### 3. Course_Management
Course Management Portal developed using C programming.

**Compile Command:**
```bash
gcc *.c -o portal.exe
```

**Run Command:**
```powershell
.\portal.exe
```

### 4. Stock_Management
Stock Management System developed using C and MySQL.

**Compile Command:**
```bash
gcc Stock_Mang.c -o Stock_Mang.exe -I"C:\Program Files\MySQL\MySQL Server 8.0\include" -L"C:\Program Files\MySQL\MySQL Server 8.0\lib" -lmysql
```

**Run Command:**
```powershell
.\Stock_Mang.exe
```

### 5. ExaminationSystem
Examination Management System developed using C programming.

**Compile Command:**
```bash
gcc main.c student.c course.c subject.c examination.c marks.c grading.c results.c ranking.c reports.c -o ExaminationSystem.exe
```

**Run Command:**
```powershell
.\ExaminationSystem.exe
```

### 6. Assignment
Contains C programming practical assignments.

**Example Compile Command:**
```bash
gcc assignment1401.c -o assignment1401.exe
```

**Example Run Command:**
```powershell
.\assignment1401.exe
```

## Technologies Used

- C Programming
- MySQL
- GCC Compiler
- Visual Studio Code

## How to Compile and Run

1. Open the required project folder in Visual Studio Code.
2. Open the terminal.
3. Make sure the terminal is inside the project folder containing the source files.
4. Enter the respective GCC compile command.
5. After successful compilation, execute the generated `.exe` file using the Run Command.

## Troubleshooting

### Error: No such file or directory

If this error appears:

1. Check whether the terminal is opened in the correct project folder.
2. Verify that the source file names are correct.
3. Make sure all required `.c` files are present.
4. Check the GCC command for spelling mistakes.
5. Compile the program again.

**Example:**
```powershell
.\ExaminationSystem.exe
```

If the executable is not found, first compile the program successfully.

## MySQL Requirements

- MySQL Server must be installed and running.
- MySQL Connector/C is required.
- Configure database credentials locally.
- Update MySQL include and library paths according to your installation.

## Author

**Tanmay Bhitale**

Engineering College Projects

