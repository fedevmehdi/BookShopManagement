# Persistence Data

Phase: 7 - Persistence and Integration

Data files are introduced only after the CSV format is confirmed.
No runtime data or generated files belong in this folder during earlier phases.

Store order and transaction dates as `YYYY-MM-DD` (for example, `2026-01-05`) in `orders.csv`, `transactions.csv`, and any date fields in `pending_queue.csv`. See the [date rules](../docs/PROJECT_CONTEXT.md#date-strings).

The `active` column in book, customer, supplier, and employee records uses `0` for Inactive and `1` for Active.

Proposed future files:
- `books.csv`
- `customers.csv`
- `suppliers.csv`
- `employees.csv`
- `orders.csv`
- `transactions.csv`
- `pending_queue.csv`
