# Detailed Software Design

**Project:** Two-Wheeler Service Bay Job-Card, Billing, and Maintenance Tracker  
**Student:** Bhargav Shaligram (CRN: 25112004)

## 1. Architecture & Modules
A minimal 3-module layered design plus `src/main.c`:

| Module | Files | Key Functions | Error Codes |
|---|---|---|---|
| Controller | `src/main.c` | `main()`, safe `readLine`/`readInt`/`readDouble` helpers | Exit `0`/`1` |
| Job-Card | `include/job_card.h`, `src/job_card.c` | `initStore`, `isValidReg`, `isValidCard`, `addCard`, `findById`, `updateStatus`, `deleteCard`, `statusName`, `errorMsg` | `StatusCode` |
| Billing & Maintenance | `include/billing.h`, `src/billing.c` | `calculateBill`, `getMaintStatus`, `calculateRevenue`, `maintName` | `StatusCode` |
| File Handler | `include/file_handler.h`, `src/file_handler.c` | `saveToFile`, `loadFromFile` | `StatusCode` |

## 2. Data Design
- **Constants:** `MAX_RECORDS (100)`, `MAX_REG (16)`, `MAX_NAME (40)`, `MIN_REG_LEN (6)`, `MAX_REG_LEN (12)`, `MAX_ODO (500000)`, `MAX_PARTS_COST (100000.0)`, `MAX_LABOR_COST (50000.0)`, `GST_RATE (0.18)`, `SERVICE_INTERVAL_KM (3000)`, `DUE_SOON_KM (500)`, `DATA_FILE ("data/sample_data.txt")`, `MAX_LINE_LEN (256)`.
- **Enums:** `StatusCode`, `JobStatus` (`JOB_OPEN..JOB_DELIVERED`), `MaintStatus` (`MAINT_OK`, `MAINT_DUE_SOON`, `MAINT_OVERDUE`).
- **Structs:** `JobCard` (id, reg, customer, odoKm, lastOdoKm, partsCost, laborCost, status, isPaid) stored inside `JobStore` (`list[MAX_RECORDS]`, `count`, `nextId`).

## 3. Validation, File Handling & Error Strategy
- All CLI inputs are read via `fgets()` and validated via `strtol()`/`strtod()` with range and trailing-character checks.
- Pipe-delimited text storage (`id|reg|customer|odoKm|lastOdoKm|parts|labor|status|paid`) ignores blank/`#` lines, checks `fopen`/`fprintf`/`ferror`/`fclose`, and validates every loaded line through `addCard()`.
- All functions check `NULL` pointers first and return consistent `StatusCode` values.

## 4. Application Flow
`Start -> initStore -> loadFromFile -> Menu Loop (1..6) -> Call Module & Print Result/Error -> (0) saveToFile -> Exit`

## 5. Unit-Test Plan (Google Test)
- `test_job_card.cpp`: reg length/char boundaries, add/find/uppercase, duplicate/odometer errors, full store limit, update/delete/NULL.
- `test_billing.cpp`: GST bill + zero boundary, invalid/NULL rejection, `OK`/`DUE SOON`/`OVERDUE` thresholds, paid/unpaid revenue totals.
- `test_file_handler.cpp`: round-trip save/load, empty-store boundary, missing/malformed/NULL errors.
