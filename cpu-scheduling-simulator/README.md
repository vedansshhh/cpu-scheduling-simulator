# ⚙️ CPU Scheduling Algorithm Simulator

[![C](https://img.shields.io/badge/C-GCC-blue.svg)](https://gcc.gnu.org/) [![Make](https://img.shields.io/badge/Build-Make-lightgrey.svg)](https://www.gnu.org/software/make/)

A C implementation of five classic CPU scheduling algorithms, simulating how an operating system's scheduler selects the next task to run. Built for **EECS 3221 — Operating System Fundamentals**, York University, Fall 2025 (Project #1).

## 🎯 Algorithms Implemented

| Algorithm | File | Description |
|---|---|---|
| First-Come, First-Served (FCFS) | `schedule_fcfs.c` | Tasks run in the order they arrive |
| Shortest Job First (SJF) | `schedule_sjf.c` | Tasks run in order of shortest CPU burst |
| Round-Robin (RR) | `schedule_rr.c` | Cyclic scheduling with a fixed 10ms time quantum |
| Priority Scheduling | `schedule_priority.c` | Tasks run in order of priority (higher value = higher priority) |
| Priority with Round-Robin | `schedule_priority_rr.c` | Priority-based, with round-robin used to break ties among equal-priority tasks |

Each scheduler computes **average waiting time**, **average turnaround time**, and **average response time** across all tasks. Ties in priority or burst time are broken by input order.

## 📁 Repository Structure

```
cpu-scheduling-simulator/
│
├── README.md
├── CorrectOutput.txt                 # Sample correct outputs for all 5 algorithms (worked example)
└── StarterKit-Code/
    ├── Makefile                      # Builds each scheduler (unmodified, as required)
    ├── driver.c                      # Reads the task schedule, builds the task list, invokes schedule()
    ├── CPU.c / cpu.h                  # Provided "virtual CPU" that simulates running a task for a time slice
    ├── list.c / list.h                # Task list data structure
    ├── task.h                         # Task struct definition
    ├── schedulers.h                   # Shared scheduler declarations
    ├── schedule_fcfs.c                # FCFS implementation
    ├── schedule_sjf.c                 # SJF implementation
    ├── schedule_rr.c                  # Round-Robin implementation
    ├── schedule_priority.c            # Priority implementation
    ├── schedule_priority_rr.c         # Priority + Round-Robin implementation
    └── grader/
        ├── grader_student.sh          # Auto-grader script
        ├── schedule.txt               # Sample input task schedule
        └── correct-*-output.txt       # Expected output for each algorithm, used by the grader
```

> Compiled binaries and `.o` object files are intentionally excluded from this repo (per the assignment's submission rules) — see `.gitignore`.

## 🚀 Building & Running

Each scheduler is built independently via `make`:

```bash
cd StarterKit-Code

make fcfs
./fcfs grader/schedule.txt

make sjf
./sjf grader/schedule.txt

make rr
./rr grader/schedule.txt

make priority
./priority grader/schedule.txt

make priority_rr
./priority_rr grader/schedule.txt
```

Each run prints the sequence of tasks executed, along with the average waiting, turnaround, and response times.

### Verifying correctness

```bash
cd StarterKit-Code/grader
./grader_student.sh
```
This rebuilds all five schedulers, runs them against `schedule.txt`, and diffs the output against the `correct-*-output.txt` files.

## 📄 Input Format

Task schedules are plain text files, one task per line: `name, priority, CPU burst`. All tasks are assumed to arrive at time 0.

```
T1, 4, 20
T2, 2, 25
T3, 3, 25
```

- Priorities range 1–10 (higher = more important)
- The Round-Robin time quantum is fixed at 10ms

## 📚 Assignment Context

This project was completed for **EECS 3221: Operating System Fundamentals** at York University (Fall 2025) — Project #1: Simulating CPU Scheduling Algorithms, adapted from *Operating System Concepts*, 10th Edition (Silberschatz et al.).

## 👨‍💻 Author

**Vedansh Patel**
