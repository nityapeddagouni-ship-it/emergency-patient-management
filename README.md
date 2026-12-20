# Emergency Patient Management System

Interactive web prototype and C implementation for **Dynamic Memory Allocation in C & Priority-Based Linked List Implementation for Emergency Patient Management** (Advanced Data Structures — `25CS21001`, II Year I Semester, B.Tech CSE Cyber Security, 2026–2027).

**Live Prototype:** https://nityapeddagouni-ship-it.github.io/emergency-patient-management/
Team & Guidance
P.NITYA (25R11A6247)
R.OLIVE (25R11A62651)
Under the Guidance of: Ms. D Subhashini, Sr. Assistant Professor, Cyber Security
## Features
- Priority-sorted singly linked list (`1 = CRITICAL`, `2 = MODERATE`, `3 = LOW`) with stable FIFO ordering within equal priority levels
- All 7 operations: Register (`malloc()`), Search by ID, Display All, Emergency-Wise Priority List, Update (unlink & re-insert), Discharge (`free()`), and Exit (`freeAll()`)
- Interactive heap visualization showing simulated 64-bit node addresses, `next` pointers, allocation/free counts, and array shifts avoided
- Duplicate ID rejection and simulated `malloc() == NULL` failure handling

## Files
- `index.html` — Single-file interactive web app hosted via GitHub Pages
- `emergency_patient_management.c` — Cleaned, warning-free C11 console program
- `ADS_PBL_FINAL.pdf` — Original PBL report (optional upload)

## Compile & Run the C Program
```bash
gcc -Wall -Wextra -std=c11 emergency_patient_management.c -o emergency_app
./emergency_app
