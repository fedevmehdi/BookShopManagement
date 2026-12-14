# Implementation Phase Tracker

**Purpose:** This file tracks the team's current implementation phase and prevents
work from skipping ahead.

## Instructions

- Update `CURRENT_PHASE` before starting work.
- Mark a phase complete only after its definition-of-done evidence exists.
- Do not begin the next phase while unchecked required work remains.
- Keep phase labels in header and test file comments in sync with this tracker.
- Record test commands or test evidence in the evidence column.

## Current status

**CURRENT_PHASE:** 8 - Console Menu and Reports

**Progress reviewed:** 9 December 2026

**Team completion target:** Sunday, 13 December 2026

**Current action:** The menu-driven application and reports are implemented and verified with the in-memory managers.

**Next milestone:** Implement CSV save/load and verify that records survive a restart.

| Phase | Title | Status | Required output | Evidence |
|---|---|---|---|---|
| 1 | Project Setup | Complete | Structure, documentation, build convention, skeleton | Repository skeleton created |
| 2 | Data Structures | Implemented, cleanup and coverage open | Linked List, Stack, Queue, BST, Hash Table, sorting and searching | Linked List and sorting assertions passed. BST, Hash Table, and Queue smoke programs ran. Focused checks verified Stack LIFO and Queue FIFO. |
| 3 | Entity Classes | Implemented, validation and coverage open | Book, Customer, Supplier, Employee, Order, Transaction | `testEntities.cpp` passed Customer and Employee CSV smoke cases. Four other entities still need independent coverage. |
| 4 | Book Management | Complete for in-memory use | Book CRUD, index consistency, supplier and deletion checks, sorted display | `testCrudManagers.cpp` passed. A focused check verified sorted display by title and price. |
| 5 | Other CRUD Managers | Core CRUD verified, coverage open | Customer, Supplier, and Employee CRUD and soft deletion | Focused checks passed for normal CRUD, duplicate and missing IDs, and active-only display. |
| 6 | Orders and Transactions | Complete for in-memory use | FIFO fulfillment, cancellation, sales, restocking, history and search | `testOrdersTransactions.cpp` passed FIFO blocking, stock updates, rejected order edits, and history lookup. |
| 7 | Persistence and Integration | Design documented, implementation pending | CSV save/load, startup, index rebuild, queue and history restoration | The CSV schemas and save timing are documented in [FileManager.h](../include/services/FileManager.h). |
| 8 | Reports, Testing, and Submission | Console menu and reports verified | Console menu, reports, full tests, documentation, screenshots | `testReports.cpp` passed scripted menu sessions. The compiled app also passed launch and end-of-input checks. |

## Phase 1 — Project Setup

- [x] Create project folders.
- [x] Create commented skeleton files.
- [x] Add project context and phase tracker.
- [x] Confirm build command and team naming conventions.
- [x] Commit the initial skeleton.

## Phase 2 — Data Structures

Recommended implementation order:

1. Linked List
2. Stack
3. Queue
4. BST
5. Hash Table
6. Sorting and Searching

Completion checklist:

- [x] Linked List implemented and tested.
- [x] Stack implemented and checked for LIFO order, peek, and empty pop.
- [x] Queue implemented and checked for FIFO order and empty state after the last dequeue.
- [x] BST insertion, search, traversal, and deletion checked in the smoke program.
- [x] Hash Table collisions, duplicate rejection, lookup, and removal checked in the smoke program.
- [x] Sorting and Searching implemented and verified with assertions.
- [x] Required data structures and algorithms use manual implementations.
- [ ] Complete the standalone Stack test and expand the Queue smoke test.
- [ ] Resolve the BST height convention. The project context specifies `-1` for an empty tree and the current implementation returns `0`.
- [ ] Free remaining Queue nodes on destruction and verify that owning structures cannot be shallow-copied.

## Phase 3 — Entity Classes

- [x] Implement `Book` fields, constructor/validation, getters/setters, stock methods, and display contract.
- [x] Implement `Customer` fields and lifecycle contract.
- [x] Implement `Supplier` fields and lifecycle contract.
- [x] Implement `Employee` fields and lifecycle contract.
- [x] Implement `Order` fields and status contract.
- [x] Implement `Transaction` fields and history contract.
- [x] Run the Customer and Employee CSV smoke cases in `testEntities.cpp`.
- [ ] Add independent tests for Book, Supplier, Order, and Transaction, including malformed CSV input.
- [ ] Apply the team-approved employee phone format. The current check requires a non-empty value.

## Phase 4 — Book Management

- [x] Implement book add/update/delete/search/display.
- [x] Keep Linked List, BST, and Hash Table indexes consistent, including rollback if insertion fails.
- [x] Validate stock fields and supplier references. Block deletion while a pending order references the book.
- [x] Verify title and price sorting through the utility module.
- [x] Test normal, missing-key, duplicate, supplier-validation, and update/remove cases in `testCrudManagers.cpp`.

## Phase 5 — Customer, Supplier, and Employee Management

- [x] Implement Customer, Supplier, and Employee CRUD, including soft deletion, counts, and active-only display.
- [x] Smoke-test normal CRUD, duplicate and missing IDs, and active-only display for all three managers.
- [ ] Add dedicated Customer, Supplier, and Employee manager cases to the repository tests. The current `testCrudManagers.cpp` focuses on books.

## Phase 6 — Orders and Transactions

- [x] Maintain order records in queue order and create orders for active customers.
- [x] Validate sales against available stock, reduce stock, and record successful sales.
- [x] Implement restocking and transaction recording.
- [x] Process pending orders in FIFO order and leave later orders waiting when the first pending order is blocked.
- [x] Keep customer IDs and statuses fixed during ordinary order edits. Cancel or fulfill orders through their respective workflows.
- [x] Store transaction history newest first and support lookup by ID and display by date.
- [x] Test FIFO, cancellation, insufficient stock, and history lookup in `testOrdersTransactions.cpp`.

## Phase 7 — Persistence and Integration

- [x] Document the shared [date format](PROJECT_CONTEXT.md#date-strings).
- [x] Document the approved CSV schemas in [FileManager.h](../include/services/FileManager.h).
- [x] Expose read-only book records for saving through `BookManager::getBooks()`.
- [ ] Expose the remaining manager records and implement File Manager load/save operations.
- [ ] Wire the managers into the system and load data at startup. Load suppliers before validating book references and customers before loading orders.
- [ ] Save after successful changes and on clean exit.
- [ ] Rebuild BST and Hash Table indexes after loading.
- [ ] Restore pending order sequence and rebuild transaction history without changing stock a second time.
- [ ] Test missing and malformed files, persistence, and restart behavior.

## Phase 8 — Reports, Testing, and Submission

- [x] Add `main()` and build the menu-driven interface.
- [x] Implement the system summary, low-stock, pending-order, and transaction history reports.
- [x] Handle invalid console input, empty results, and end of input.
- [ ] Run complete system tests.
- [ ] Update README and documentation.
- [ ] Prepare screenshots, diagrams, conclusion, and viva notes.

## Verification commands

On 9 December 2026, eight repository test programs built with `g++ -std=c++11` and exited successfully. They cover Linked List, Queue, BST, Hash Table, sorting/searching, the Customer and Employee entities, BookManager CRUD, and the order/transaction workflow. Queue, BST, and Hash Table include output-based smoke checks. The remaining gaps are listed above.

The console work re-ran those eight tests and added a passing `testReports.cpp`
run. It covers input validation, CRUD, FIFO blocking and fulfillment, sales,
restocking, history search, and reports.

Run from the repository root in PowerShell. Substitute the matching test filename to run another test.

```powershell
g++ -std=c++11 -Iinclude -Iinclude/data_structures tests/testCrudManagers.cpp -o testCrudManagers.exe
.\testCrudManagers.exe
```

## Module-to-phase map

| Module area | Phase |
|---|---|
| `include/data_structures/*`, data structure tests | 2 |
| `include/entities/*`, `tests/testEntities.cpp` | 3 |
| `include/managers/BookManager.h`, `tests/testCrudManagers.cpp` | 4 |
| Customer/Supplier/Employee manager files | 5 |
| Order/Transaction managers, `tests/testOrdersTransactions.cpp` | 6 |
| `include/services/FileManager.h`, `include/services/System.h`, persistence data and tests | 7 |
| `src/main.cpp`, menu, reports, and submission files | 8 |

