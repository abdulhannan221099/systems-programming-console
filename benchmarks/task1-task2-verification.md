# Task 1 and Task 2 verification

The project was designed in a separate fresh repository from the supplied requirements only. This record describes local tests, not grading or publication. Builds ran on Linux x86_64 using GCC 14.2.0. Windows/Visual Studio was not tested.

Each Task 1 snapshot and both Task 2 tags was exported into its own empty directory via `git archive` and compiled with `g++ -std=c++11 -O2 -Wall -Wextra -Werror -pedantic *.cpp -o grade_app`.

| Snapshot | Evidence |
| --- | --- |
| 7e1278e | Three manually entered homework marks: average final 7.60; fractional exam rejected. |
| c1152a3 | Average 6.80; odd median 6.40; even median 7.20; empty homework 4.80; invalid homework/exam rejected; random generated ranges and final independently recalculated. |
| 4263fba | Both grades and ordering checked for four sample rows, including a surname tie; alternate/missing files and malformed/empty input checked. |
| v0.2 (ba058b8) | Optimized vector run on 1,000 generated rows. Independent calculation checked names, sorted order, partition membership and both final grades. |
| v0.25 (967384f) | Vector, list and deque produced byte-identical phase outputs on the same fixtures, including grades exactly equal to 5; manual-mode regression passed. See the accompanying timing CSV for the larger batch. |

The focused Person test checked copy construction, copy assignment, self-assignment, independence after replacing the original, failed extraction with unchanged destination, and insertion's two-decimal formatting without altering the caller's precision.

Benchmark details: GCC C++11 with `-O2`, wall-clock seconds from `steady_clock`. Each size was run once, in vector/list/deque order, on the same machine and the same generated input. Read, sort, split, and write are timed separately; generation is recorded separately in `generation.log`. Filesystem cache and load were not controlled; the results do not establish a universal container ranking. The generated inputs and split grade files were kept out of the source tree.
