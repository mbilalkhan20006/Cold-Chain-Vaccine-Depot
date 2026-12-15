# Cold Chain Vaccine Depot Management System (ColdNet v2.3)

**Fall 2026 — Fundamentals of Computer Programming (FOCP) Semester Project**  
**Institution:** National University of Sciences & Technology (NUST), Balochistan Campus, Quetta (BS Computer Science)  
**Team:** Muhammad Bilal & Hassan Mengal

---

## Overview
A modular C++ console application that models a vaccine cold-chain depot (Quetta) serving five Basic Health Units (Pishin, Kuchlak, Mastung, Ziarat, Chaman). It integrates 12 modules covering authentication, batch validation, dynamic inventory management, fridge temperature monitoring, stock quarantine, BHU demand prioritization, reserve-protected allocation, recursive cold-box packing, recursive route planning, audit logging with undo, and monthly reporting.

## Modules
1. **User Login & Access Control** — Caesar-shift (+3) password encoding, 3-attempt account lock, Admin/Storekeeper/Viewer roles (`users.txt`)
2. **Batch Code Decoder & Validator** — `decodeBatchQ()` with 17-character validation, mod-26 check letter, and pointer output parameters
3. **Inventory Registry** — Exact-sized dynamic parallel arrays (`new[]` / `delete[]`), duplicate merging, `rejected.txt` logging
4. **Smart Search** — Recursive wildcard pattern matching (`wildcardMatchQ()` supporting `*` and `?`)
5. **Fridge Temperature Monitoring** — 6×12 2D array (`temp_log.txt`), `-99` sensor glitch interpolation, `OK`/`WARNING`/`COMPROMISED`/`SENSOR-FAIL`
6. **Expiry & Stock Health** — Quarantine priority (`EXPIRED` → `COMPROMISED` → `SENSOR-FAIL` → `EMPTY`)
7. **BHU Demand & Priority** — 5×5 demand matrix (`bhus.txt`, `requests.txt`) and priority scoring (`pop/1000 + 2*days`)
8. **Allocation Engine** — 10% reserve protection, priority-ordered `FULL`/`PARTIAL`/`DEFERRED`/`STOCK-OUT` planning
9. **Cold Box Packing** — Recursive optimization (`packFrostQ()`) over 50/30/5-vial boxes
10. **Trip & Route Planner** — Recursive TSP permutation search (`routePermutationQ()`) over the 6×6 `distances.txt` matrix
11. **Audit Trail & Undo** — Persistent sequential logging (`audit_log.txt`) and 5-step before-image undo stack
12. **Monthly Reports & Rankings** — Non-destructive index-array sorting with `Report sealed: QCS-7`

## How to Run
1. Compile `Cold_Chain_Vaccine_Depot.cpp` with any standard C++11+ compiler:
   ```bash
   g++ -std=c++11 Cold_Chain_Vaccine_Depot.cpp -o Cold_Chain_Vaccine_Depot
   ```
2. Keep all 6 input files (`users.txt`, `inventory.txt`, `temp_log.txt`, `bhus.txt`, `requests.txt`, `distances.txt`) in the same folder as the executable.
3. Open `Cold_Chain_Presentation.html` in any modern browser to view the interactive 18-slide presentation!
