# CPU Scheduling Simulator

A C++ implementation of classic CPU scheduling algorithms, built as part of an Operating Systems course lab.

## Algorithms Implemented

- **FCFS** – First Come First Served
- **RR** – Round Robin (configurable quantum)
- **SPN** – Shortest Process Next
- **SRT** – Shortest Remaining Time
- **HRRN** – Highest Response Ratio Next
- **FB-1** – Feedback with quantum = 1
- **FB-2i** – Feedback with quantum = 2^i
- **Aging** – Priority aging to prevent starvation

## Output Modes

Each algorithm supports two output modes:
- **trace** – Gantt-style timeline showing which process runs at each time unit
- **stats** – Table of turnaround time and normalized turnaround time per process, with averages

## Input Format
<mode>           # trace or stats

<algorithm>      # 1=FCFS, 2=RR, 3=SPN, 4=SRT, 5=HRRN, 6=FB-1, 7=FB-2i, 8=Aging

<total_time>     # simulation duration

<num_processes>

<Name>,<ArrivalTime>,<BurstTime>

...
Example:
trace

1

20

5

A,0,3

B,2,6

C,4,4

D,6,5

E,8,2
## Build & Run

**With Make:**
```bash
make
./lab6 < input.txt
```

**With Docker:**
```bash
docker build -t cpu-scheduler .
docker run -i cpu-scheduler < input.txt
```

## Testing

The project includes 12 test cases with multiple variants each, along with their expected outputs.

```bash
python3 test
```

The test script runs all input files, compares the output against expected results, and reports PASS/FAIL for each case.

## Project Structure
ab6/

├── lab6.cpp          # Main source file

├── Makefile          # Build configuration

├── Dockerfile        # Docker build for Ubuntu 20.04

├── test              # Python test runner

├── *-input.txt       # Test input files

└── *-output.txt      # Expected output files
## Technologies

- C++11
- Make
- Docker (Ubuntu 20.04)
