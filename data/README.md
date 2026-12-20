# Persistence Data

Run the application from the project root so it can use the `data/` directory.
The application creates the CSV files when it first saves. It writes records
without column headers and replaces the saved files after a successful change
or a clean exit.

| File | Contents |
| --- | --- |
| `books.csv` | Catalog and current stock quantities |
| `customers.csv` | Customer records |
| `suppliers.csv` | Supplier records |
| `employees.csv` | Employee records |
| `orders.csv` | Pending, completed, and cancelled orders |
| `transactions.csv` | Sales and restocks, saved oldest first |
| `pending_queue.csv` | One pending order ID per row in FIFO order |

The active flag uses `0` for inactive and `1` for active. Order and transaction
dates use `YYYY-MM-DD` format. The console rejects commas
in text fields because rows use a comma delimiter.

If startup reports an invalid record, check the file and line named in the
message. A date saved by an earlier version in another format needs to be
corrected to its intended calendar date. Keep a copy of the data before editing
it. For the full column order, see [FileManager.h](../include/services/FileManager.h).
