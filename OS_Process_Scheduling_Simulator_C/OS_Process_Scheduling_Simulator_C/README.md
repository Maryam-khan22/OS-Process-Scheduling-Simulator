# OS Process Scheduling Simulator (C Language)

## Overview
A command-line Operating Systems project that simulates CPU scheduling using FCFS, non-preemptive SJF, and Round Robin.

## Requirements
- GCC compiler (MinGW GCC on Windows, or GCC on Linux/macOS)
- No external libraries

## Compile and run
### Windows with GCC
```bash
gcc main.c -o scheduler.exe
scheduler.exe
```

### Linux/macOS
```bash
gcc main.c -o scheduler
./scheduler
```

## Input
Enter 1 to 10 processes. For each process, enter arrival time and CPU burst time. Choose FCFS, SJF, or Round Robin. Round Robin also asks for a positive time quantum.

## Output
The program displays a Gantt-style execution sequence, completion time, waiting time, turnaround time, and average waiting and turnaround times.

## Algorithms
- FCFS: Processes execute in arrival order.
- SJF: The available process with the shortest burst executes next. This implementation is non-preemptive.
- Round Robin: Each ready process receives CPU time up to the selected time quantum.

## Sample test data
P1: arrival 0, burst 5
P2: arrival 1, burst 3
P3: arrival 2, burst 1
Try each algorithm. For Round Robin, use time quantum 2.

## Author
Student Name: Maryam Khan
Course: Operating Systems
