/*
 * Phase: 6 - Orders and Transactions
 *
 * Transaction Manager Contract
 * Responsibilities:
 * - Record sales and restocking transactions.
 * - Validate stock availability before sales.
 * - Reduce/increase stock only after successful validation.
 * - Push completed transactions onto the Stack as newest-first history.
 * - Search history without permanently changing Stack order.
 */

#pragma once
#include "../entities/Transaction.h"

class TransactionManager {
private:
    bool applyTransaction(const Transaction& transaction) {
        // TODO Check the stock rules, reduce stock for a sale or increase it for a
        // restock, and push successful transactions onto the history stack.
        // Return whether the transaction was applied.
    }

public:
    bool recordTransaction(const Transaction& transaction) {
        if (!transaction.isValid()) {
            return false;
        }

        return applyTransaction(transaction);
    }

    const Transaction* searchTransaction(int transactionId) const {
        // TODO Find the transaction by ID and preserve the order of the history stack.
        // Return nullptr if the ID is missing.
    }
};
