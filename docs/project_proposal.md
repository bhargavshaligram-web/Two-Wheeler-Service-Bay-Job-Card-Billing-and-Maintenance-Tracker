# Project Proposal

## 5.1 Project Title
**Authorized Two-Wheeler Service Bay Job-Card, Billing, and Periodic Maintenance Tracker**

## 5.2 Student Information
- **Student Name:** Bhargav Shaligram
- **Roll Number (CRN):** 25112004
- **Division / Batch:** Entc S.Y.B.tech
- **Project Title:** Authorized Two-Wheeler Service Bay Job-Card, Billing, and Periodic Maintenance Tracker
- **GitHub Repository Link:** https://github.com/bhargavshaligram-web/Two-Wheeler-Service-Bay-Job-Card-Billing-and-Maintenance-Tracker

## 5.3 Engineering Scenario
- **Selected Domain:** Embedded Automotive
- **Real-World Situation:** Authorized two-wheeler service centers handle dozens of motorcycles and scooters every day for general servicing, periodic maintenance, breakdown repairs, and warranty checks. Each vehicle entering the bay requires a numbered job card, an itemized record of parts and labor, an accurate GST bill, and a reliable tracker for the next periodic service.
- **Where the Problem Occurs:** At the service advisor desk and billing counter of an authorized two-wheeler service bay.
- **Who Faces the Problem:** Service advisors, mechanics, billing clerks, bay supervisors, and two-wheeler owners who depend on accurate job records, bills, and maintenance reminders.
- **Why a Software Solution Is Useful:** Replacing manual paper job cards and hand-calculated bills with a modular C console application improves accuracy, prevents duplicate job IDs, standardizes GST billing, tracks service dues objectively, and preserves service history in persistent files.

## 5.4 Problem Statement
- **Existing Problem:** Many small or student-run authorized service bays rely on handwritten job cards, calculators, and paper registers to manage customer vehicles, parts used, bills, and periodic maintenance schedules.
- **Limitations of the Current Approach:**
  - Risk of duplicate or missing job-card numbers.
  - Arithmetic errors in parts subtotals, discounts, and GST billing.
  - Difficulty searching past service records by job ID or vehicle registration number.
  - Missed periodic service reminders because odometer and date thresholds are checked manually.
  - Poor record durability and inability to generate quick summary reports.
- **Information That Needs to Be Managed:** Job-card ID, vehicle registration number, customer name and phone number, vehicle model, current and last-service odometer readings, service date, service type, job status, itemized spare parts (description, quantity, unit price), labor charge, discount percentage, payment status, and technician notes.
- **Expected Result from the Proposed Solution:** A reliable, warning-free, menu-driven modular C application that validates all input, persists records to a structured text file, calculates accurate GST bills, identifies vehicles that are up to date, due soon, or overdue for periodic maintenance, and exports readable invoices and reports.

## 5.5 Proposed Solution
- **What the Application Will Do:** Provide a simple command-line interface (CLI) to manage the complete lifecycle of a two-wheeler service bay visit—from opening a job card and adding service items to generating an itemized bill and checking periodic maintenance status.
- **How It Will Help the User:** Eliminates manual calculation mistakes, blocks invalid or duplicate entries before saving, speeds up record lookup, and highlights vehicles needing timely maintenance.
- **Major Operations Supported:**
  - Create, search, list, filter, sort, update, and delete job cards.
  - Add itemized spare parts/services and compute GST-inclusive bills.
  - Mark bills as paid/unpaid and export text invoices.
  - Compute next periodic service due odometer and due date and classify status (`UP_TO_DATE`, `DUE_SOON`, `OVERDUE`).
  - Load and save all records reliably using plain-text file handling.
- **Outputs / Reports Generated:** Formatted job-card list/details, itemized service invoice (on-screen and optional `.txt` export), periodic maintenance status report, and overall service bay summary report.

## 5.6 Target Users
- **Service Advisor:** Opens new job cards, records customer/vehicle complaints and odometer readings, updates job status, and checks maintenance due dates.
- **Billing Clerk:** Adds spare parts and labor charges, applies authorized discounts, calculates GST bills, marks payment status, and exports invoices.
- **Bay Supervisor / Manager:** Reviews pending/completed job cards, filters vehicles by status, sorts records by odometer or job ID, and checks overdue maintenance reports.

## 5.7 Project Scope

### In-Scope Features
- Console-based CRUD operations for two-wheeler service bay job cards.
- Input validation for registration numbers, phone numbers, dates, odometer readings, numeric limits, string lengths, and menu choices.
- Duplicate job-ID prevention and missing-record handling.
- Itemized parts, labor charge, discount, and 18% GST billing calculation.
- Periodic maintenance status classification based on 3,000 km / 180-day intervals.
- Sorting by job ID or odometer reading and filtering by job status.
- Persistent plain-text storage (`data/sample_data.txt`) with checked file operations.
- Exportable text invoice generation.
- Automated Google Test (gTest) unit tests and Makefile build automation.

### Out-of-Scope Features
- Graphical or web user interface (HTML/CSS/desktop GUI).
- External SQL databases or cloud services.
- SMS/email notification gateways.
- Multi-user login, role-based passwords, or network client-server operation.
- Real-time barcode/QR scanning or live inventory supplier ordering.

## 5.8 Functional Requirements
- **FR-01:** The system shall create a new service bay job card with a unique positive job ID and validated vehicle/customer details.
- **FR-02:** The system shall validate vehicle registration numbers, 10-digit phone numbers, calendar dates (`YYYY-MM-DD`), odometer readings, string lengths, and numeric ranges before accepting input.
- **FR-03:** The system shall reject duplicate job-card IDs and report an appropriate error status.
- **FR-04:** The system shall search for job cards by job ID or by vehicle registration number (case-insensitive).
- **FR-05:** The system shall update a job card's status (`OPEN`, `IN_PROGRESS`, `COMPLETED`, `DELIVERED`, `CANCELLED`), odometer reading, labor charge, discount, payment flag, and notes.
- **FR-06:** The system shall delete an existing job card by job ID and shift remaining records without leaving gaps.
- **FR-07:** The system shall allow adding itemized spare-part/service entries (description, quantity, unit price) to a job card up to the configured limit.
- **FR-08:** The system shall calculate parts subtotal, gross total, discount amount, taxable amount, 18% GST, and grand total accurately.
- **FR-09:** The system shall generate a formatted itemized invoice on screen and export it to a text file on request.
- **FR-10:** The system shall calculate the next periodic service due odometer (+3,000 km from last service) and due date (+180 days from service date) and classify maintenance status as `UP_TO_DATE`, `DUE_SOON`, or `OVERDUE`.
- **FR-11:** The system shall filter job cards by job status and sort records by job ID or current odometer reading.
- **FR-12:** The system shall generate a service bay summary report showing total jobs by status, total paid/unpaid revenue, and count of overdue vehicles.
- **FR-13:** The system shall load job cards from a delimited text file at startup and save updates back to disk safely, checking all file operation results.
- **FR-14:** The system shall gracefully handle invalid menu inputs, empty lists, full capacity, null pointers, and malformed file records without crashing.

## 5.9 Non-Functional Requirements
- **Code Readability:** Clear naming conventions, 4-space indentation, consistent braces, meaningful comments explaining purpose and assumptions.
- **Modular Design:** Separate `.c` and `.h` files with focused single responsibilities; `main.c` handles only high-level control flow.
- **Input Validation:** Safe `fgets()` line reading and strict bounds/format validation; no unsafe input functions (`gets()`, unbounded `scanf("%s")`).
- **Error Handling:** Consistent `StatusCode` enumeration returned by module functions; return values are always checked.
- **Warning-Free Compilation:** Must compile cleanly under `-std=c11 -Wall -Wextra -Wpedantic` with zero warnings.
- **Automated Unit Testing:** Google Test (`gTest`) suite testing core logic with positive, negative, and boundary test cases via `make test`.
- **Build Automation:** `Makefile` supporting `make all`, `make run`, `make test`, and `make clean`.
- **Documentation:** Complete proposal, detailed design, architecture diagram, and self-contained `README.md`.
- **Version Control:** Clean project structure with `.gitignore` excluding generated files, ready for progressive Git/GitHub commits.

## 5.10 Initial Modules
1. **Application Controller (`main.c`):** Startup, loading, menu loop, user interaction, invoking module functions, saving, and clean exit.
2. **Validation Module (`validation.h` / `validation.c`):** Safe string trimming, integer/double/date/phone/registration validation, and enum range checks.
3. **Job-Card Module (`job_card.h` / `job_card.c`):** Core data types, status codes, CRUD operations, search, filter, and sort.
4. **Billing Module (`billing.h` / `billing.c`):** Parts subtotal, discount, GST, grand total computation, invoice formatting, and revenue summaries.
5. **Periodic Maintenance Module (`maintenance.h` / `maintenance.c`):** Date arithmetic, interval calculations, maintenance status classification, and due reports.
6. **File Storage Module (`file_handler.h` / `file_handler.c`):** Loading/saving job-card records from/to plain-text files and exporting text invoices.

## 5.11 Initial Architecture Diagram
The visual architecture diagram is stored in `docs/architecture.png`.

```text
+-------------------------------------------------------------------+
|                               USER                                |
|          (Service Advisor / Billing Clerk / Supervisor)           |
+---------------------------------+---------------------------------+
                                  |
                                  v
+-------------------------------------------------------------------+
|                 APPLICATION INTERFACE (src/main.c)                |
|             CLI Menu | Safe Input Reading | Workflow              |
+--------+----------------+----------------+---------------+--------+
         |                |                |               |
         v                v                v               v
+----------------+ +--------------+ +-------------+ +--------------+
|   Validation   | |   Job-Card   | |   Billing   | | Maintenance  |
|   Module       | |   Module     | |   Module    | | Tracker      |
+----------------+ +------+-------+ +------+------+ +------+-------+
                          |                |               |
                          +----------------+---------------+
                                           |
                                           v
                  +----------------------------------------+
                  |       File Storage Module              |
                  |     (src/file_handler.c)               |
                  +--------------------+-------------------+
                                       |
                        +--------------+--------------+
                        |                             |
                        v                             v
             +--------------------+        +--------------------+
             | data/sample_data   |        | Reports / Invoices |
             |       .txt         |        |  (Console & .txt)  |
             +--------------------+        +--------------------+
```

## 5.12 High-Level Workflow
1. Application starts and initializes the empty `JobCardStore`.
2. Existing job-card records are loaded from `data/sample_data.txt` (if present).
3. Main menu is displayed with numbered options.
4. User selects an option; input is safely read and validated.
5. `main.c` calls the corresponding module function(s) and inspects the returned `StatusCode`.
6. Success output, formatted table/invoice/report, or clear error message is printed.
7. Modifying operations can be saved immediately or on exit.
8. When Exit is selected, records are saved and the program terminates cleanly with status `0`.

## 5.13 Planned C Concepts
- **Functions & Header Files:** Modular separation, clear prototypes, `extern "C"` linkage for gTest compatibility.
- **Structures & Nested Structures:** `ServiceItem`, `JobCard`, `JobCardStore`, `BillSummary`, `MaintenanceInfo`.
- **Enumerations:** `StatusCode`, `ServiceType`, `JobStatus`, `MaintenanceStatus`.
- **Arrays & Strings:** Fixed-size arrays of structs and bounded C strings to avoid dynamic allocation leaks.
- **Pointers & `const` Correctness:** Passing structs/arrays by pointer for efficiency and output parameters, using `const` for read-only inputs.
- **Named Constants (`#define`):** Replacing all magic numbers (array limits, GST rate, maintenance intervals).
- **File Handling:** `fopen()`, `fclose()`, `fgets()`, `fprintf()`, `fputs()` with explicit error checking.
- **Error / Status Codes:** Consistent `StatusCode` enum across all modules.
