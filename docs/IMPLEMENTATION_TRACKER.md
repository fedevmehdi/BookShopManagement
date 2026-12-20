# Implementation Phase Tracker

**CURRENT_PHASE** 8 — Testing and submission

**Progress reviewed** 20 December 2026

| Phase | Status | Verification |
| --- | --- | --- |
| 1. Project setup | Complete | The console application builds from `src/main.cpp` with C++17. |
| 2. Data structures | Implemented and tested | Linked list, BST, hash table, stack, queue, sorting, and searching tests run. BST, hash table, and queue include output-based smoke checks. |
| 3. Entity classes | Implemented and tested | `testEntities.cpp` covers CSV round trips and malformed fields for all six entities, including dates with the wrong format. |
| 4. Book management | Implemented and tested | `testBookManager.cpp` covers book updates, duplicates, invalid supplier references, pending-order deletion protection, and missing IDs. The console test covers sorting by title and price. |
| 5. Customer, supplier, and employee management | Implemented and tested | `testCrudManagers.cpp` checks add, update, search, duplicate rejection, and soft deletion for all three managers. |
| 6. Orders and transactions | Implemented and tested | `testOrdersTransactions.cpp` verifies FIFO blocking, cancellation, fulfillment, stock updates, and history. The console test also verifies direct sales and restocks. |
| 7. CSV persistence | Implemented and tested | `testPersistence.cpp` verifies save after a menu change, fresh and restored state, FIFO and history order, stock across two restarts, and malformed rows. |
| 8. Reports and submission | Application verified | `testReports.cpp` covers menu input, date format errors, reports, and transaction searches. The final report includes a class diagram, flowcharts, and console output from a demo run. |

## Verification commands

Run from the repository root in PowerShell. Twelve standalone test programs
compiled with GCC 15.2.0 and ran successfully in the 20 December review.
Keep assertions enabled when running the tests.

```powershell
$testOutput = Join-Path ([IO.Path]::GetTempPath()) ("bookshop-tests-" + [guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Path $testOutput | Out-Null
Get-ChildItem tests -Filter "*.cpp" | ForEach-Object {
    $testExe = Join-Path $testOutput ($_.BaseName + ".exe")
    g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -Iinclude/data_structures $_.FullName -o $testExe
    if ($LASTEXITCODE -ne 0) { throw "Build failed for $($_.Name)" }
    & $testExe
    if ($LASTEXITCODE -ne 0) { throw "Test failed for $($_.Name)" }
}
```

## Open review items

- The BST counts levels in nodes. The older project plan uses the convention
  based on edges. The BST smoke test reflects the current implementation.
- Queue nodes are released by the destructor. BST and stack still allow a
  shallow copy, although the application uses them by reference or on the stack.
- Employee phone validation currently requires a non-empty value. A specific
  format remains a team decision.
- Review the report and cover details, and rehearse the live demonstration.
  Confirm how the instructor counts the brief's output screens and treats
  cancellation as the order deletion operation.
