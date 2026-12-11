# Local benchmark results

Linux x86_64, GCC 14.2.0, C++11, optimized with `-O2`. Values are wall-clock
seconds, except peak RSS (MiB), which is the peak resident memory of the
entire child process reported by Linux `wait4`. No Windows build was run.
Data and generated output files are not included; use the seeded generator
described in the project README to regenerate the inputs.

## Task 2

The v0.25 matrix contains 15 runs: vector, list and deque on each of five
identical generated inputs. Both partition files compared byte-for-byte
across containers for every size. At 10 million rows the run produced
4,134,665 below 5 and 5,865,335 at or above 5. Total time in that one run:
vector 31.968 s, list 19.987 s, deque 29.717 s. See `task2-timings.csv`
for every phase and `task2-generation.log` for generation times. The
v0.2 vector tag was independently built and tested on 1,000 records.

## Task 3 baseline

Each strategy/container pair was run three times on each of 1,000, 10,000,
100,000 and 1,000,000 rows. Outputs for each pair matched the Task 2
reference. Here are the medians on 1,000,000 rows:

| Container | Strategy | Split (s) | Total (s) | Peak RSS (MiB) |
| --- | --- | ---: | ---: | ---: |
| vector | copy | 0.285540 | 2.951943 | 327.1 |
| vector | retain | 0.099724 | 2.571032 | 210.4 |
| list | copy | 0.328949 | 2.087644 | 307.0 |
| list | retain | 0.010869 | 1.790855 | 154.4 |
| deque | copy | 0.122367 | 2.626872 | 255.1 |
| deque | retain | 0.073941 | 2.573127 | 180.5 |

List/retain was selected using the fastest median split on the largest
Task 3 dataset. It also had the lowest median total time and memory at
that size. `task3-baseline.csv` contains all 72 raw runs.

## Task 3 algorithm comparison

The manual list loop splices one failed node at a time. The algorithm
variant uses `std::find_if` to locate runs of failed students and splices
each range. Passing/failed order stays the same. Both strategies were run
three times for each size, and both files matched the Task 2 reference.
The run order was reversed on the second repeat of each size.

| Rows | Strategy | Split (s) | Total (s) | Peak RSS (MiB) |
| ---: | --- | ---: | ---: | ---: |
| 1,000 | retain | 0.000010 | 0.001994 | 8.6 |
| 1,000 | algorithm | 0.000013 | 0.002040 | 8.6 |
| 10,000 | retain | 0.000097 | 0.017978 | 9.2 |
| 10,000 | algorithm | 0.000122 | 0.018165 | 9.2 |
| 100,000 | retain | 0.001001 | 0.180421 | 17.0 |
| 100,000 | algorithm | 0.001248 | 0.173930 | 17.0 |
| 1,000,000 | retain | 0.010583 | 1.760238 | 154.4 |
| 1,000,000 | algorithm | 0.012709 | 1.758494 | 154.4 |

The algorithm variant **did not speed up the split** in this test: its
median split at 1 million rows was 0.012709 s versus 0.010583 s for the
manual retain loop. Moving a cross-list range also requires counting its
nodes. The allocation pattern is otherwise similar. Keep `retain` for
this workload; `algorithm` remains available for comparison. File cache,
system load, and input ordering can change these times. See
`task3-algorithm.csv` for the individual runs.
