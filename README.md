# 🎓 AAST University Portal Management System

A console-based University Management System written in **C** that simulates the basic workflow of a university portal.

This project was developed as my **first programming project** while learning the C programming language. The goal was to apply fundamental programming concepts by building a complete system rather than solving isolated problems.

Although the project has many areas that could be improved today, it represents the beginning of my software engineering journey and taught me valuable lessons about program design, file handling, and managing larger codebases.

---

## Features

### 👨‍🎓 Student Portal

* Register as a new student
* Student login using ID and password
* View academic transcript
* Calculate GPA
* Store student records permanently using files

### 👨‍🏫 Instructor Portal

* Secure instructor login
* View assigned courses
* View students enrolled in each course
* Enter and update student grades

### 🎓 Academic Advisor Portal

* Add new instructors
* Assign instructors to courses
* Enroll students in courses
* Withdraw students from courses

### 💾 Data Persistence

The system stores information in text files so data remains available after closing the program.

Stored data includes:

* Students
* Instructors
* Courses
* Grades
* Instructor course assignments

---

## Technologies Used

* C Programming Language
* Structures (`struct`)
* Functions
* Arrays
* File Handling (`fopen`, `fprintf`, `fscanf`)
* Console-based User Interface

---

## Project Structure

```
students.txt
instructors.txt
courses.txt
grades.txt
instructorCourses.txt
studentsGPA.txt

main.c
```

---

## Concepts Practiced

This project helped me learn and practice:

* Procedural programming
* Modular programming using functions
* Structs and custom data types
* File input/output
* User authentication
* Menu-driven applications
* Data persistence
* GPA calculation
* Basic system design
* Working with larger codebases

---

## How to Run

1. Clone the repository.

```
git clone https://github.com/yourusername/AAST-University-Portal.git
```

2. Open the project in Code::Blocks, Dev-C++, or any C compiler.

3. Compile the project.

4. Run the executable.

---

## Sample Workflow

```
Start Program
      │
      ▼
Choose Portal
      │
 ┌────┴────┐
 │         │
Student   Staff
 │         │
 ▼         ▼
Login   Instructor / Advisor
 │         │
 ▼         ▼
Use Portal Features
 │
 ▼
Save Changes to Files
```

---

## Possible Future Improvements

If I were to rebuild this project today, I would:

* Replace text files with SQLite or another database
* Remove global variables
* Refactor very large functions into smaller modules
* Improve input validation
* Improve naming consistency
* Add proper error handling
* Use header files to separate modules
* Organize the project into multiple source files
* Add unit tests
* Build a graphical interface or web version

---

## Lessons Learned

This project taught me that writing code that works is only the first step.

As I continued learning software engineering, I realized the importance of:

* Writing readable code
* Choosing good function names
* Avoiding duplicated logic
* Designing maintainable systems
* Separating responsibilities
* Thinking about scalability

Looking back, I can see many mistakes in this code, but I intentionally keep this project on GitHub because it shows where my programming journey began.

---

## License

This project is intended for educational purposes.

Feel free to use it for learning or inspiration.
