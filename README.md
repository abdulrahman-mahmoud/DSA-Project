# University IT Support Management System

Zewail City - University of Science and Technology  
CSAI 201 - Data Structures and Algorithms - Fall 2026  
Team Project

## Project Overview

This C++ program simulates a centralized university IT support unit. Users submit support tickets for IT problems such as software setup, network settings, account access, hardware inspection, and laboratory equipment issues. The system schedules tickets, manages technicians, processes cancellations, tracks service times, and generates statistics.

## Table of Contents

- [Project Overview](#project-overview)
- [Team Members and Modules](#team-members-and-modules)
- [Repository Structure](#repository-structure)
- [Application Workflow](#application-workflow)
  - [Step-by-step startup flow](#step-by-step-startup-flow)
- [How the Input File Is Structured](#how-the-input-file-is-structured)
  - [Problem table rows (`K` rows)](#problem-table-rows-k-rows)
  - [Request rows (`R` rows)](#request-rows-r-rows)
  - [Cancellation rows (`C` rows)](#cancellation-rows-c-rows)
  - [Annotated official sample](#annotated-official-sample)
- [How `loadInputFile` Reads the File](#how-loadinputfile-reads-the-file)
  - [Important loader details](#important-loader-details)
- [How the Simulation Uses the Loaded Data](#how-the-simulation-uses-the-loaded-data)
  - [Assignment rules](#assignment-rules)
  - [Current implementation status](#current-implementation-status)
- [How Contributors' Modules Interact with the Input File](#how-contributors-modules-interact-with-the-input-file)
  - [Interaction summary](#interaction-summary)
- [Modes](#modes)
- [Data Structures Used and Why](#data-structures-used-and-why)
- [Build and Run](#build-and-run)

## Team Members and Modules

| Member | Main Modules | Responsibility |
|---|---|---|
| Abdelwahab Sabry Abulnasr | `include/ds/queue.hpp`, `include/model/request.hpp`, `src/system/organizer.cpp` | `Queue<T>` base, `Request` model, simulation loop, statistics and output logic |
| Mohamed Sherif Saleh | `include/ds/PriQueue.hpp`, `include/lists/WaitingUR.hpp`, `include/system/UI.hpp`, `src/system/UI.cpp`, `tests/` | Priority queue base, urgent-ticket ordering, console prompts/screens, test inputs |
| Abdel Rahman Atia Abdel Shafi | `include/model/Technician.hpp`, `include/lists/WaitingNR.hpp`, `include/lists/FreeTechnicianList.hpp`, `include/system/ITUnit.hpp`, `src/system/ITUnit.cpp` | Technician model, waiting NR cancellation, free technician lists, `ITUnit` assignment/cancellation logic |
| Hassan Nezar Hemida | `include/ds/stack.hpp`, `include/lists/WorkingTechs.hpp`, `include/model/locations.hpp`, `Organizer::loadInputFile`, integration | `Locations`, working-technician ordering, file loader, build/integration |

## Repository Structure

```text
Project/
│
├── main.cpp
│
├── include/
│   ├── ds/
│   │   ├── node.hpp
│   │   ├── queue.hpp
│   │   ├── PriQueue.hpp
│   │   └── stack.hpp
│   │
│   ├── model/
│   │   ├── request.hpp
│   │   ├── Technician.hpp
│   │   └── locations.hpp
│   │
│   ├── lists/
│   │   ├── WaitingNR.hpp
│   │   ├── WaitingSR.hpp
│   │   ├── WaitingUR.hpp
│   │   ├── FreeTechnicianList.hpp
│   │   └── WorkingTechs.hpp
│   │
│   └── system/
│       ├── ITUnit.hpp
│       ├── organizer.hpp
│       └── UI.hpp
│
├── src/
│   ├── model/
│   │   ├── Technician.cpp
│   │   └── locations.cpp
│   │
│   ├── lists/
│   │   ├── WaitingNR.cpp
│   │   └── FreeTechnicianList.cpp
│   │
│   └── system/
│       ├── ITUnit.cpp
│       ├── organizer.cpp
│       └── UI.cpp
│
└── tests/
    ├── 01_official.txt
    ├── 02_ur_ties.txt
    ├── 03_roles.txt
    ├── 04_nr_cancel.txt
    ├── 05_ignored_cancels.txt
    ├── 06_zero_req.txt
    └── input1.txt
```

## Application Workflow

`main.cpp` is the entry point. It asks the user for the mode and file names through `UI`, loads the selected input file through `Organizer::loadInputFile`, and then starts the simulation through `Organizer::simulate`.

```mermaid
flowchart TD
    Start([Start main.cpp]) --> ReadMode["UI::readMode()<br/>choose Interactive or Silent"]
    ReadMode --> ReadNames["UI::readFileNames()<br/>read input file and output file names"]
    ReadNames --> Load["Organizer::loadInputFile(inputFile)"]
    Load --> Loaded{File opened successfully?}
    Loaded -- No --> Error["Print failure message<br/>wait for Enter"]
    Error --> ExitOne([Exit with code 1])
    Loaded -- Yes --> SilentStart{Silent mode?}
    SilentStart -- Yes --> PrintSilentStart["UI::printSilentStart()<br/>print Silent Mode and Simulation Starts..."]
    SilentStart -- No --> Simulate["Organizer::simulate(interactive)"]
    PrintSilentStart --> Simulate
    Simulate --> SilentEnd{Silent mode?}
    SilentEnd -- Yes --> PrintSilentEnd["UI::printSilentEnd()"]
    SilentEnd -- No --> PrintEnd["Print Simulation ends"]
    PrintSilentEnd --> PrintEnd
    PrintEnd --> WaitClose["Press Enter to close"]
    WaitClose --> ExitZero([Exit with code 0])
```

### Step-by-step startup flow

1. `main.cpp` creates a `UI` object and calls `UI::readMode()`.
2. `UI::readFileNames()` reads the input file name and output file name.
3. `main.cpp` constructs an `Organizer` and calls `loadInputFile(inputFile)`.
4. If the file cannot be opened, the program prints an error and exits with code `1`.
5. In Silent mode, `UI::printSilentStart()` prints the startup messages before the simulation.
6. `Organizer::simulate(interactive)` runs the simulation.
7. In Silent mode, `UI::printSilentEnd()` prints the ending message after the simulation.
8. The program prints `Simulation ends.` and waits for Enter before exiting.

## How the Input File Is Structured

The input file is plain whitespace-separated text. It has no comments and no labels. Blocks must appear in the fixed order below. The loader reads tokens with `ifstream >>`, so values may be placed on separate lines or on the same line; the row structure below is the conventional readable layout.

| Block | Format | Example (`tests/01_official.txt`) | Meaning |
|---|---|---|---|
| Location count | `L` | `3` | Number of locations |
| Location names | `L` tokens | `CSAI LAB1 ADMIN` | Location names indexed `1..L` |
| Problem count | `K` | `3` | Number of problem-code rows |
| Problem table | `K` rows of `category duration` | `B 3`, `B 4`, `H 5` | Configures each problem code `PC = 1..K` |
| Technician counts | `ST_count GT_count` | `1 2` | Number of Specialist Technicians and General Technicians |
| Request count | `R` | `4` | Number of ticket/request rows |
| Request rows | `type QT RID LID PC [PR]` | see below | Creates each ticket and places it in a waiting list by type |
| Cancellation count | `C` | `1` | Number of cancellation rows |
| Cancellation rows | `CT RID` | `3 4` | Requests cancelling ticket `RID` at minute `CT` |

### Problem table rows (`K` rows)

Each row represents one problem code. The row number, starting from `1`, is the `PC` value used by requests.

| Column | Values | Meaning |
|---|---|---|
| `category` | `B` or `H` | `B` = basic problem for NR/UR tickets; `H` = hardware problem for SR tickets |
| `duration` | Positive integer | Fixed service duration in minutes for this problem code |

### Request rows (`R` rows)

Each request row describes one ticket. NR and SR rows have 5 columns; UR rows have 6 columns.

| Column | Field | Applies to | Meaning |
|---|---|---|---|
| 1 | `type` | All | `NR` = normal request, `SR` = specialist request, `UR` = urgent request |
| 2 | `QT` | All | Queue/arrival minute of the ticket |
| 3 | `RID` | All | Unique request ID |
| 4 | `LID` | All | Location ID, `1..L` |
| 5 | `PC` | All | Problem code, row index `1..K` in the problem table |
| 6 | `PR` | UR only | Urgency priority; higher value means higher priority |

Request row forms:

```text
NR QT RID LID PC
SR QT RID LID PC
UR QT RID LID PC PR
```

### Cancellation rows (`C` rows)

| Column | Field | Meaning |
|---|---|---|
| 1 | `CT` | Cancellation time in minutes |
| 2 | `RID` | ID of the request to cancel |

Only NR tickets may be cancelled. Valid cancellations are waiting or in-service NR tickets; cancellations for SR/UR, unknown IDs, completed requests, or already-cancelled requests are ignored.

### Annotated official sample

`tests/01_official.txt` contains:

```text
3
CSAI LAB1 ADMIN
3
B 3
B 4
H 5
1 2
4
NR 1 1 1 1
SR 1 2 2 3
UR 1 3 3 1 9
NR 2 4 2 1
1
3 4
```

Line-by-line meaning:

| Line | Content | Meaning |
|---|---|---|
| 1 | `3` | `L = 3` locations |
| 2 | `CSAI LAB1 ADMIN` | Location 1 = `CSAI`, location 2 = `LAB1`, location 3 = `ADMIN` |
| 3 | `3` | `K = 3` problem codes |
| 4 | `B 3` | `PC 1`: category B, duration 3 minutes |
| 5 | `B 4` | `PC 2`: category B, duration 4 minutes |
| 6 | `H 5` | `PC 3`: category H, duration 5 minutes |
| 7 | `1 2` | `ST_count = 1`, `GT_count = 2` |
| 8 | `4` | `R = 4` requests |
| 9 | `NR 1 1 1 1` | NR ticket, QT 1, RID 1, LID 1, PC 1 |
| 10 | `SR 1 2 2 3` | SR ticket, QT 1, RID 2, LID 2, PC 3 |
| 11 | `UR 1 3 3 1 9` | UR ticket, QT 1, RID 3, LID 3, PC 1, PR 9 |
| 12 | `NR 2 4 2 1` | NR ticket, QT 2, RID 4, LID 2, PC 1 |
| 13 | `1` | `C = 1` cancellation record |
| 14 | `3 4` | At minute `CT = 3`, cancel request `RID = 4` |

## How `loadInputFile` Reads the File

`Organizer::loadInputFile` opens the file with `ifstream` and reads each block in sequence. Request objects are allocated once and stored as pointers in the waiting lists.

```mermaid
sequenceDiagram
    autonumber
    actor User
    participant UI as UI
    participant Main as main.cpp
    participant Org as Organizer
    participant Loc as Locations
    participant IT as ITUnit
    participant Req as Request model
    participant Lists as Waiting / cancellation queues

    User->>UI: choose mode and enter file names
    UI-->>Main: interactive flag, input file, output file
    Main->>Org: loadInputFile(inputFile)
    Org->>Org: open ifstream on input file
    Org->>Org: read L
    Org->>Loc: new Locations(L)
    loop L location names
        Org->>Loc: setLocation(i, name)
    end
    Org->>Org: read K
    loop K problem rows
        Org->>Org: read category and duration
        Org->>Org: store serviceDuration[PC] = duration
    end
    Org->>Org: read ST_count and GT_count
    Org->>IT: new ITUnit(ST_count, GT_count)
    IT->>IT: create Technician objects and fill freeST/freeGT
    Org->>Org: read R
    loop R request rows
        Org->>Req: allocate Request with parsed fields
        Org->>Lists: enqueue pointer by type (NR / SR / UR)
    end
    Org->>Org: read C
    loop C cancellation rows
        Org->>Org: read CT and RID
        Org->>Lists: enqueue CT and RID into cancellation queues
    end
    Org-->>Main: true if file opened successfully
    Main->>Org: simulate(interactive)
```

### Important loader details

- **Locations** are stored in a 1-based indexed array (`1..L`), with index `0` unused.
- **Problem codes** are stored in `serviceDuration[1..K]`. The row number in the input file becomes the `PC` value used by requests.
- **Technician IDs** are assigned in increasing order:
  - Specialists get IDs `1 .. ST_count`.
  - General technicians get IDs `ST_count + 1 .. ST_count + GT_count`.
  - The `ITUnit` constructor places them into `freeST` and `freeGT`.
- **Requests** are created as `Request*` objects with fields `type`, `QT`, `RID`, `LID`, `PC`, and `PR` (for UR only). `totalTickets` is incremented for each request.
- **Cancellations** are stored in two parallel queues: `cancelRecordCT` and `cancelRecordRID`.
- The loader returns `false` only when the file cannot be opened; it does not throw or validate every cross-reference itself.

## How the Simulation Uses the Loaded Data

The simulated ticket lifecycle is:

```mermaid
stateDiagram-v2
    [*] --> WAITING: Request row creates ticket
    WAITING --> IN_SERVICE: assignment sets AT and ST
    IN_SERVICE --> COMPLETED: FT = ST + service duration
    WAITING --> CANCELLED: valid NR cancellation while waiting
    IN_SERVICE --> CANCELLED: valid NR cancellation while in service
    COMPLETED --> [*]
    CANCELLED --> [*]
```

The intended Phase 2 per-minute loop follows the required event order:

```mermaid
flowchart TD
    MinuteStart([Start minute t = 1]) --> Complete["1. Complete services with FT == t<br/>free their technicians"]
    Complete --> Arrivals["2. Insert requests with QT == t<br/>in input order"]
    Arrivals --> Cancellations["3. Process cancellations with CT == t<br/>in input order"]
    Cancellations --> Assignment["4. Assign waiting tickets<br/>UR first, then SR, then NR"]
    Assignment --> Display["5. Display state in Interactive mode<br/>or continue in Silent mode"]
    Display --> Finished{All input records consumed,<br/>waiting lists empty,<br/>all technicians free?}
    Finished -- No --> NextMinute["t = t + 1"]
    NextMinute --> Complete
    Finished -- Yes --> Output["Compute statistics<br/>write output file"]
    Output --> End([Simulation ends])
```

### Assignment rules

- A **free technician list** gives the smallest available eligible technician ID.
- **NR** tickets use a **GT** only, in FCFS order.
- **SR** tickets use an **ST** only, in FCFS order.
- **UR** tickets are ordered by:
  1. Higher `PR` first,
  2. Earlier `QT` next,
  3. Smaller `RID` last.
- UR assignment tries a **GT** first, then an **ST**.
- A ticket in service is never preempted.
- Service timing: `AT = ST`, `FT = ST + duration`, waiting time `WT = ST - QT`, resolution time `RT = FT - QT`.

### Current implementation status

The Phase 2 workflow shown above is implemented:

- `loadInputFile` parses all input blocks. Requests are kept in a pending queue (`allRequests`) and cancellation records are stored in `cancelRecordCT` / `cancelRecordRID`.
- `Organizer::simulate` is a deterministic loop that starts at minute 1. Each minute it runs completions, arrivals (requests are released to the `ITUnit` waiting lists at their `QT`), cancellations, `ITUnit` assignment, the UI display (interactive mode only), and then advances time.
- The simulation ends when all requests and cancellation records are consumed, all waiting lists are empty and every technician is free. The final minute is the simulation time `T`.
- `Organizer::writeOutputFile` writes the completed-ticket table (`FT RID QT WT ST AT TID LID`) and the statistics (totals by type, cancellations, average waiting / resolution / busy time, utilisation, per-technician busy times and per-location ticket counts). Both modes write identical files.
- The waiting lists live only in `ITUnit`. `Organizer` owns the pending, completed and cancelled queues and the working technicians.
- `UI::printScreen` is the only per-minute display (the old `Organizer::printState` was removed).
- Expected outputs for the test inputs are in `Outputs/`.

## How Contributors' Modules Interact with the Input File

```mermaid
flowchart LR
    Input["Input file<br/>locations, problems, technicians,<br/>requests, cancellations"]

    subgraph Hassan["Hassan: loader, locations, integration"]
        Loader["Organizer::loadInputFile<br/>src/system/organizer.cpp"]
        Locations["Locations<br/>model/locations.*"]
        Working["WorkingTechs<br/>lists/WorkingTechs.hpp"]
    end

    subgraph Abdelwahab["Abdelwahab: queues, request model, simulation"]
        Queue["Queue template<br/>ds/queue.hpp"]
        Request["Request<br/>model/request.hpp"]
        Simulate["Organizer::simulate<br/>system/organizer.*"]
    end

    subgraph Mohamed["Mohamed: priority queue, urgent list, UI"]
        UI["UI<br/>system/UI.*"]
        PriQueue["PriQueue template<br/>ds/PriQueue.hpp"]
        WaitUR["WaitingUR<br/>lists/WaitingUR.hpp"]
    end

    subgraph AbdelRahman["Abdel Rahman: technicians and waiting lists"]
        ITUnit["ITUnit<br/>system/ITUnit.*"]
        Technician["Technician<br/>model/Technician.*"]
        WaitNR["WaitingNR<br/>lists/WaitingNR.*"]
        FreeList["FreeTechnicianList<br/>lists/FreeTechnicianList.hpp"]
    end

    UI -->|"mode, input file, output file"| Loader
    Input --> Loader

    Loader -->|"L and location names"| Locations
    Loader -->|"K problem rows: category + duration"| Simulate
    Loader -->|"ST_count, GT_count"| ITUnit
    Loader -->|"R request rows"| Request
    Loader -->|"requests by type"| Queue
    Loader -->|"C cancellation rows: CT + RID"| Simulate

    ITUnit --> Technician
    ITUnit --> FreeList
    ITUnit --> WaitNR
    ITUnit --> WaitUR

    FreeList --> PriQueue
    WaitUR --> PriQueue
    Request --> Queue
    Simulate --> ITUnit
    Simulate --> Working
    Simulate --> UI
```

### Interaction summary

1. **`UI` (Mohamed)** asks for the mode and file names. It supplies the input file path to `Organizer::loadInputFile` and later prints the simulation screen / silent-mode messages.
2. **`Organizer::loadInputFile` (Hassan)** reads the input file block by block:
   - location names become `Locations` entries (Hassan),
   - problem rows become service durations indexed by `PC` (stored in `Organizer`),
   - technician counts create an `ITUnit` with `Technician` objects (Abdel Rahman),
   - request rows allocate `Request` objects (Abdelwahab) that wait in a pending queue until their `QT`,
   - cancellation rows are stored as `CT` / `RID` pairs for the simulation loop.
3. **`ITUnit` (Abdel Rahman)** owns the waiting lists and free technician lists. It receives technician counts from the input file's `ST_count GT_count` row and later performs technician selection and cancellation handling.
4. **`WaitingUR` (Mohamed)** uses `PriQueue` ordering to keep urgent requests sorted by `PR`, `QT`, and `RID`, directly matching the `PR` column in UR request rows.
5. **`Organizer::simulate` (Abdelwahab with integration by Hassan)** consumes the loaded locations, durations, requests, cancellations, technicians, and working-tech list to run each simulation minute and produce the result.

## Modes

- **Interactive Mode:** displays system state each minute and waits for Enter before advancing.
- **Silent Mode:** runs without minute-by-minute pauses and creates the output file.
- Both modes are required to produce identical output files.

## Data Structures Used and Why

Every list below is a `Stack`, `Queue`, `PriQueue`, or a class **derived** from them. For each derived class we state (1) that it is derived, (2) its base class, and (3) the additional functions it adds or overrides.

- `WaitingNR`: **derived** from `Queue<Request*>` (FIFO). NR tickets are served FCFS, and cancellation needs removal by ID mid-queue. **Adds:** `cancelByRID` (O(n) unlink).
- `WaitingSR`: **derived** from `Queue<Request*>` (FIFO). SR tickets are served FCFS by specialist technicians. **Adds:** nothing (plain FIFO is sufficient; SR tickets cannot be cancelled).
- `WaitingUR`: **derived** from `PriQueue<Request*>`. Urgent tickets need highest `PR` first, then earlier `QT`, then smaller `RID`. **Overrides:** `isHigher` to enforce that ordering.
- `FreeST` / `FreeGT` (`FreeTechnicianList`): **derived** from `PriQueue<Technician*>`, min-ID ordering, so the smallest eligible free technician is always at the front. **Overrides:** `isHigher`. **Adds:** `insert`, `remove`, `print`, `getTotalBusyTime`, `getBusyTimeByID`. The same class also backs the all-technicians list used for busy-time statistics.
- `WorkingTechs`: **derived** from `PriQueue<Technician*>`, ordered by finish time then `RID`, so services completing this minute are at the front and technicians are released in completion order. **Overrides:** `isHigher`. **Adds:** `cancelWorkingNR` (O(n) unlink by ticket RID) and `print`.
- `PendingArrivals` / `CompletedTickets` / `CancelledTickets`: plain `Queue<Request*>` (FIFO). Preserves chronological arrival, completion, and accepted-cancellation order.
- `Problem configuration` (`serviceDuration`, `problemCategory`): plain `Queue<int>` / `Queue<char>` (FIFO), read in row order; row index = PC.
- `Locations`: indexed dynamic array (the one permitted exception), O(1) access by location ID; also tracks per-location ticket counts.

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
