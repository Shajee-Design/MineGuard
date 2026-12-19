# MineGuard

**MineGuard** is a modular C++ console application for **underground mine safety, worker management, methane gas monitoring, escape route planning, and automated crew assignment**, built by **Shajee**.

---

## Features & Modules

### Module 1 (`main.cpp`) — User Authentication & Role-Based Menus
- Reads and saves user accounts in `users.txt` with encoded passwords (reversed string, swapped case, `9 - digit` substitution).
- Enforces password complexity rules (10–16 characters, starts with a letter, at least 2 digits, at least 1 special character from `!*&?`, no spaces, no triple-repeated characters, and cannot contain the username).
- Account lockout after 4 failed attempts (6 session failure limit) and forced password reset on non-compliant passwords.
- Supports three roles:
  - **Safety Officer (`O`)**: Full access including user creation, account unlocking, user listing, worker management, audit logs, and all safety/planning modules.
  - **Supervisor (`S`)**: Worker management, undo, search, fitness checks, gas monitoring, section priority, escape planning, and crew assignment.
  - **Guest (`G`)**: Read-only worker listing and search.

### Module 2 (`module2.h`) — Miner Tag Decoder & Validator
- Normalizes and validates 13-character miner tags in the format `MMM-EEEE-SK-C` (3-letter mine code, 4-digit employee number `1000–8999`, shift `A`/`B`/`C`, skill level `1–5`, and mod-11 check character `0–9` or `X`).
- Maps skill levels `1–5` to `Helper`, `Loader`, `Driller`, `Blaster`, and `Foreman`.

### Module 3 (`module3.h`) — Dynamic Worker Registry
- Loads and saves worker records from `workers.txt` using dynamically allocated parallel arrays (`tags`, `names`, `mines`, `empNos`, `shifts`, `skills`, `hours`, `medDates`).
- Logs invalid or duplicate tag entries to `rejected.txt`.
- Supports adding, updating (name, hours worked, medical date), deleting, and displaying workers.

### Module 4 (`module4.h`) — Worker Search
- Search workers by partial name (case-insensitive, spaces/underscores normalized).
- Recursive wildcard tag pattern matching (`#` = digit, `?` = any character, `*` = any sequence).
- Search by skill name or fitness status.

### Module 5 (`module5.h`) — Methane Gas Monitor
- Loads 5×8 methane sensor readings across 5 mine sections (`North_Gallery`, `East_Drift`, `Deep_Seam`, `West_Panel`, `Old_Works`) from `gas_log.txt`.
- Repairs failed sensor slots (`-1.0`) and classifies section status as `OPEN`, `RESTRICTED`, `CLOSED`, or `SENSOR-FAIL`.
- Generates 8-character visual gas profiles (`.`, `o`, `X`, `#`, `f`) and identifies the highest-risk reading and timestamp.

### Module 6 (`module6.h`) — Worker Fitness Check
- Evaluates worker eligibility for the active shift based on days since last medical exam (`<= 150` FIT, `151–180` MEDICAL-SOON, `> 180` MEDICAL-DUE) and weekly hours (`>= 48` REST).
- Displays a per-skill eligibility summary for the current shift.

### Module 7 (`module7.h`) — Section Registry & Crew Demand
- Loads section metadata (`sections.txt`) and crew requests (`crew_requests.txt`).
- Computes section priority scores from depth and pending tonnes and sorts sections by priority.
- Displays the 2D crew demand matrix across sections and skills.

### Module 8 (`module8.h`) — Crew Assignment Engine
- Selects one Rescue Standby worker per skill level (eligible, highest hours).
- Staffs sections in priority order while skipping `CLOSED`, `SENSOR-FAIL`, `NO-ESCAPE`, `LONG-ESCAPE`, or `NO-FOREMAN` sections, and enforces a 4-worker cap on `RESTRICTED` sections.
- Saves the generated shift assignment plan to `crew_<DDMM>_<Shift>.txt`.

### Module 10 (`module10.h`) — Escape Route Planner
- Loads the 6-junction tunnel adjacency matrix from `tunnels.txt`.
- Uses recursive DFS pathfinding to find the fastest safe escape route to `EXIT` (junction `0`), avoiding `CLOSED` and `SENSOR-FAIL` sections and factoring in walking speed (`40 m/min`) and junction delays (`2 min`).
- Flags routes exceeding `30` minutes as `LONG-ESCAPE` and saves reports to `escape_<DDMM>.txt`.

### Module 11 (`module11.h`) — Audit Logging & Undo Stack
- Appends serial-numbered audit entries to `mine_log.txt` and displays the 10 most recent entries.
- Maintains a persistent 3-level undo stack (`ADD`, `EDIT`, `DELETE`) scoped to the user who performed the change.

---

## Project Structure

```text
MineGuard/
├── main.cpp      # Entry point, Module 1 (auth & menus), session loop
├── module2.h     # Miner tag cleaning & mod-11 validation
├── module3.h     # Dynamic worker registry & file persistence
├── module4.h     # Worker search & recursive wildcard matching
├── module5.h     # Methane gas log repair & section status
├── module6.h     # Medical & hours fitness check
├── module7.h     # Section priority scoring & crew demand table
├── module8.h     # Automated shift crew assignment engine
├── module10.h    # Recursive tunnel escape route planner
├── module11.h    # Shift audit log & undo stack
└── README.md
```

---

## Build & Run

Compile with any C++11 (or newer) compiler:

```bash
g++ -std=c++11 main.cpp -o mineguard
./mineguard
```

Ensure the required data files (`users.txt`, `workers.txt`, `gas_log.txt`, `sections.txt`, `crew_requests.txt`, `tunnels.txt`) are present in the working directory before running.
