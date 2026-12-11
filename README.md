# Student grade calculator

A C++11 console program that calculates a student's final grade.

**Final grade = 0.4 × homework average or median + 0.6 × exam mark.**

For an even number of homework marks, the median is the mean of the two
middle sorted marks. With no homework, the homework component is zero.

## Build and run

In the project directory, with GCC or MinGW installed:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Person.cpp -o grade_app
./grade_app
```

On Windows PowerShell, use `-o grade_app.exe` and run `.\grade_app.exe`.

- Choose `1` for manual entry, then `A` for average or `M` for median.
  Enter the first name, surname, homework marks, `0` to end homework, and the
  exam mark. Example: `Mila North 1 4 10 0 8` gives 6.80 by average and 6.40 by median.
- Choose `2` for random marks, then choose a calculation. Enter the first
  name, surname and homework count (1–100). The program displays the generated
  homework and exam marks so you can check the result.

Marks must be integers from 1 to 10. Names are entered as single words.
