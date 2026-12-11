# Student grade calculator

A C++11 console program that calculates a student's final grade.

**Final grade = 0.4 × homework average + 0.6 × exam mark.**

## Build and run

In the project directory, with GCC or MinGW installed:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Person.cpp -o grade_app
./grade_app
```

On Windows PowerShell, use `-o grade_app.exe` and run `.\grade_app.exe`.
Enter a first name, surname, three homework marks and the exam mark, for example
`Mila North 4 7 10 8`. All marks must be integers from 1 to 10.
The final is 7.60.
