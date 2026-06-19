# cpu-scheduling-simulator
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
