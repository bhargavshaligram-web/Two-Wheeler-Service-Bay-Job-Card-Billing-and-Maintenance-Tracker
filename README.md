# Two-Wheeler Service Bay Tracker

## 1. Project Title & Engineering Domain
- **Title:** Two-Wheeler Service Bay Job-Card, Billing, and Maintenance Tracker
- **Domain:** Automotive / Equipment Maintenance

## 2. Problem Statement & Proposed Solution
Small two-wheeler service bays often track job cards, bills, and service reminders on paper, leading to duplicate IDs, GST mistakes, and missed maintenance checks. This compact, modular **C11 CLI application** manages job cards, calculates 18% GST bills, tracks 3,000 km periodic maintenance status, and persists records in a plain-text file.

## 3. Features & Functional Requirements Summary
- **FR-01:** Add validated job cards with auto-incremented unique IDs (`job_card.c`).
- **FR-02:** Validate registration number (6–12 alphanumeric), customer name, odometer bounds, costs, status, and payment flag (`job_card.c`).
- **FR-03:** Search, update status/payment (`Paid`/`Unpaid`), and delete job cards cleanly (`job_card.c`).
- **FR-04:** Calculate `(parts + labor) * 1.18` GST bills and total paid/pending revenue (`billing.c`).
- **FR-05:** Classify maintenance as `OK`, `DUE SOON` (<= 500 km left), or `OVERDUE` (<= 0 km left) using a 3,000 km interval, and filter overdue alerts (`billing.c`).
- **FR-06:** Save and load records safely via pipe-delimited text file handling (`file_handler.c`).
- **FR-07:** Handle invalid inputs, NULL pointers, empty/full stores, and corrupt files without crashing.

## 4. Software Architecture & Modules
| Module | Files | Responsibility |
|---|---|---|
| Controller | `src/main.c` | Startup, load, menu loop, safe input helpers (`fgets`/`strtol`/`strtod`), save on exit |
| Job-Card Management | `include/job_card.h`, `src/job_card.c` | Data model (`JobCard`, `JobStore`, enums), validation, add/find/update/delete, error messages |
| Billing & Maintenance | `include/billing.h`, `src/billing.c` | 18% GST bill calculation, paid/unpaid revenue summary, 3,000 km maintenance status |
| File Storage | `include/file_handler.h`, `src/file_handler.c` | Checked plain-text save/load (`data/sample_data.txt`) |

See [docs/architecture.png](docs/architecture.png), [docs/project_proposal.md](docs/project_proposal.md), and [docs/detailed_design.md](docs/detailed_design.md).

## 5. Folder Structure
```text
two-wheeler-service-tracker/
├── src/          (main.c, job_card.c, billing.c, file_handler.c)
├── include/      (job_card.h, billing.h, file_handler.h)
├── tests/        (test_job_card.cpp, test_billing.cpp, test_file_handler.cpp)
├── data/         (sample_data.txt)
├── docs/         (project_proposal.md, detailed_design.md, architecture.png)
├── Makefile
├── README.md
├── .gitignore
└── LICENSE
```

## 6. C Concepts & Coding Standards
- **Concepts:** Modular `.c`/`.h` files with header guards and `extern "C"`, structs, enums, `#define` constants, arrays, bounded strings, pointers, safe parsing (`fgets`, `strtol`, `strtod`, `sscanf` with `%n`), checked file I/O (`fopen`, `fgets`, `fprintf`, `ferror`, `fclose`), and `StatusCode` error returns.
- **Standards:** 4-space indentation, K&R braces, one statement per line, zero warnings under `-std=c11 -Wall -Wextra -Wpedantic`, no global mutable state, no magic numbers, no unused code.

## 7. Prerequisites, Build, Run & Test
- **Prerequisites:** GCC (C11), G++ (C++17), GNU Make (`make` or `mingw32-make`), and Google Test (`libgtest`) for `make test`.
- **Build:** `make all` (Windows MinGW: `mingw32-make all`)
- **Run:** `make run` (loads/saves `data/sample_data.txt`)
- **Test:** `make test`
- **Clean:** `make clean`

## 8. Sample Input & Output
`data/sample_data.txt`:
```text
# id|reg|customer|odoKm|lastOdoKm|parts|labor|status|paid
1001|MH12AB1234|Rohan Kulkarni|12400|9200|600.00|350.00|2|0
```
Running option `2` (List) and `6` (Summary):
```text
Loaded 6 record(s).
1001  MH12AB1234  Rohan Kulkarni       12400 Completed   No    1121.00 OVERDUE  (-200 km)
...
Jobs: 6 | Paid: Rs. 1770.00 | Pending: Rs. 2607.80 | Overdue: 2
```

## 9. Unit-Testing Summary (Google Test)
14 distinct positive, negative, and boundary test cases across 3 suites:
- `tests/test_job_card.cpp` (6 tests): reg boundaries, add/find/uppercase, duplicate & odometer rejection, full-store boundary, update/delete/NULL checks, payment status validation & toggle.
- `tests/test_billing.cpp` (5 tests): GST & zero boundary, invalid/NULL args, maintenance thresholds (`OK`/`DUE SOON`/`OVERDUE`), paid/unpaid revenue totals, overdue alert filtering.
- `tests/test_file_handler.cpp` (3 tests): save/load round-trip, empty-store boundary, missing/malformed/NULL errors.

*(Verified via `make clean && make test` with Google Test (`libgtest`) and `-std=c++17` with zero compiler warnings: 14/14 tests passing.)*

## 10. Error-Handling Summary
Every module function returns a `StatusCode` (`OK`, `ERR_NULL`, `ERR_INVALID`, `ERR_NOT_FOUND`, `ERR_DUP`, `ERR_FULL`, `ERR_EMPTY`, `ERR_FILE`), or `1`/`0`/`-1` for lookup/validation helpers. `errorMsg()` maps each code to a clear message.

## 11. Student Information & Repository
- **Name:** Bhargav Shaligram
- **Roll Number (CRN):** 25112004
- **Division / Batch:** Entc S.Y.B.tech
- **Engineering Domain / Subject:** Embedded Automotive
- **Submission Date:** 21 December 2026
- **GitHub Repository:** https://github.com/bhargavshaligram-web/Two-Wheeler-Service-Bay-Job-Card-Billing-and-Maintenance-Tracker

## 12. Known Limitations & Future Enhancements
- **Limitations:** Fixed capacity of `100` records, single-user CLI, odometer-based maintenance tracking only (no date scheduling).
- **Future Enhancements:** Dynamic array resizing, date-based service reminders, CSV export, and per-part itemized invoices.

## Reflection
Keeping the project focused on 3 small modules + `main.c` made every line easy to understand, compile warning-free, and unit test cleanly. Handling empty fields and trailing garbage in file parsing was solved cleanly with `sscanf(..., "%n")` followed by `addCard()` validation.
