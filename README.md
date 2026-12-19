# University IT Support Management System

Zewail City - University of Science and Technology  
CSAI 201 - Data Structures and Algorithms - Fall 2026  
Team Project

## Project Overview

This C++ program simulates a centralized university IT support unit. Users submit support tickets for IT problems such as software setup, network settings, account access, hardware inspection, and laboratory equipment issues. The system schedules tickets, manages technicians, processes cancellations, tracks service times, and generates statistics.

## Team Members

| Name |
|---|
| Abdelwahab Sabry Abulnasr |
| Mohamed Sherif Saleh |
| Abdel Rahman Atia Abdel Shafi |
| Hassan Nezar Hemida |

## Main Classes

- `Organizer`: manages loading, simulation, lists, statistics, and output.
- `ITUnit`: manages waiting ticket lists and free technician lists.
- `Request` / `Ticket`: stores ticket data and timing/status.
- `Technician`: stores technician data and current request pointer.
- `UI`: reads mode/file names and prints console state.

## Data Structures Used and Why

- WaitingNR: derived `Queue<Request*>`. NR tickets are served FCFS, and cancellation needs traversal/removal by RID.
- WaitingSR: `Queue<Request*>`. SR tickets are served FCFS by specialist technicians.
- WaitingUR: priority queue. Urgent tickets need highest PR first, then earlier QT, then smaller RID.
- FreeST / FreeGT: priority queue by technician ID. Selects the smallest available eligible technician.
- WorkingTechs: derived priority queue by finish time, then RID. Releases technicians in completion order.
- CompletedTickets / CancelledTickets: `Queue<Request*>`. Preserves chronological completion/cancellation order.
- Locations / technicians: indexed arrays for O(1) access by ID.

- WaitingNR: derived `Queue<Request*>`, with `cancelByRID`.
- WaitingSR: `Queue<Request*>`.
- WaitingUR: priority queue ordered by PR, QT, then RID.
- FreeST / FreeGT: priority queue ordered by technician ID.
- WorkingTechs: derived priority queue ordered by finish time, then RID.
- CompletedTickets / CancelledTickets: `Queue<Request*>`.
- Locations / technicians: indexed arrays.

## Input Format

```
L
L location names
K
K problem rows: category duration
ST_count GT_count
R
R request records
C
C cancellation records: CT RID
```

Request records:

- `NR QT RID LID PC`
- `SR QT RID LID PC`
- `UR QT RID LID PC PR`

## Modes

- Interactive Mode: displays system state each minute and waits for Enter.
- Silent Mode: runs without minute-by-minute pauses and creates the output file.

Both modes must produce identical output files.

## Build and Run

Compile `main.cpp` and all `.cpp` files in `src/` with include path `include/`.

Example using g++:

```bash
g++ -std=c++17 main.cpp $(find src -name '*.cpp') -I include -o it_support
./it_support
```

On Windows:

```powershell
g++ -std=c++17 main.cpp (Get-ChildItem -Recurse src -Filter *.cpp | ForEach-Object { $_.FullName }) -I include -o it_support.exe
.\it_support.exe
```

## Phase 1 Notes

- No actual ticket-technician assignment is required in Phase 1.
- Phase 1 uses random events only to test list operations.
- No output file is produced in Phase 1.
- Simulation ends when all tickets are Finished or Cancelled.
