# Student grade calculator

A C++11 console program that calculates a student's final grade.

**Final grade = 0.4 × homework average or median + 0.6 × exam mark.**

For an even number of homework marks, the median is the mean of the two
middle sorted marks. With no homework, the homework component is zero.

## Build and run

In the project directory, with GCC or MinGW installed:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Person.cpp GradeFile.cpp Generation.cpp Benchmark.cpp -o grade_app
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

- Choose `3` to read `Students.txt` from the current directory and print
  both grades to two decimals, sorted by surname and then first name. The
  included names and marks are fictional. To select a different file, run
  `./grade_app "path/to/other.txt"` and choose `3`.

## File format

Columns are whitespace-separated: first name, surname, any homework marks,
then exam. An optional header starts with `FirstName LastName` and ends in
`Exam`; `Name Surname ... Exam` and `Vardas Pavarde ... Egz.` also work. When a header is present, all rows must
have the same number of columns as the header. Otherwise each row may have
a different number of homework marks. Blank lines are ignored. A malformed
record fails the file operation and identifies the line.

Sorting uses C++ string
order rather than language-specific collation.

## Task 2: vector benchmark (v0.2)

Compile with `-O2` for benchmarking. Create a dataset folder and a separate
result folder before running these commands:

```sh
mkdir -p datasets results
./grade_app generate datasets
./grade_app benchmark vector datasets/Students_1000.txt results
```

Generation produces 1,000, 10,000, 100,000, 1,000,000 and 10,000,000 records.
Pass an optional row count to generate only one file. Records are fictional,
with a fixed random seed and five homework marks per student.

The benchmark measures read, sort, split, and write using a steady clock.
The total covers those four phases, including opening and closing files but
excluding cleanup after the run. The split uses the unrounded average-based
final grade: strictly below 5 goes to `below5.txt`, and exactly 5 or higher
goes to `atleast5.txt`. Results are sorted by surname and then first name.
Each output includes both final grades. Rerunning in the same results folder
overwrites these two files; keep input and results in separate folders.

## Task 2: container comparison (v0.25)

`benchmark` also accepts `list` and `deque`. Run each container against the
same input file, with a separate existing results folder for each run. Each
uses the same parser, comparison rule, split criterion, and output format.
Vector and deque use `std::sort`; list uses `std::list::sort`. Each split
stores both groups in the container type being measured. The reported phases
are wall-clock seconds and can vary with hardware, system load and file cache.

## Task 3: two split strategies

Choose option `4` in the interactive menu or run
`./grade_app benchmark list datasets/Students_1000.txt results retain`.
Choose `vector`, `list` or `deque` and one of these strategies:

- `copy` (default): keeps the original sorted container and copies each
  record into one of two new containers.
- `retain`: keeps passing records in the original container and uses only
  one new container for students below 5. For vector and deque the original
  is compacted in order then truncated. For list, a failed record's existing
  node is transferred with `splice`, so no record copy is necessary.

The generated result files should be identical for both strategies. Native
memory measurements use peak resident memory of the full process (not just
the split), measured via Linux `wait4`; C++11 does not offer a portable API for it.

Build with `make`, or with `cmake -S . -B build` then
`cmake --build build --config Release`. A multi-configuration generator
such as Visual Studio places the executable in `build/Release/`.

Use strategy `algorithm` with `list` to compare a `std::find_if` range
transfer with the manual `retain` loop. See the [local benchmark results](benchmarks/README.md)
for raw times, memory, test details, and the measured result. The manual
list strategy was faster in the measured split.

## Release rundown

- Task 1: manual grades, average/median, random marks and file grade table
  arrived in three separate commits.
- `v0.2`: synthetic file generator, vector benchmark, output partitions,
  phase timings and file error handling.
- `v0.25`: adds list and deque benchmarks on identical inputs.
- `v1.0`: adds both split strategies and the benchmark menu, compares the
  list algorithm variant, and includes Make and CMake build definitions.
