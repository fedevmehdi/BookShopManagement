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
    bool applyTransaction(const Transaction& transaction);

public:
    bool recordTransaction(const Transaction& transaction) {
        if (!transaction.isValid()) {
            return false;
        }

        return applyTransaction(transaction);
    }

    const Transaction* searchTransaction(int transactionId) const;
};
