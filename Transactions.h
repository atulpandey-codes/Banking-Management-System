/* This file stores the blue print of transactions record file
   this file stores the record of every transactions */


#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include <string>

class Transactions {
    public:
        std::string generateTransactionID();

        void saveTransaction(
            std::string accountNumber,
            std::string transactionType,
            double amount,
            double balanceAfterTransaction
        );

        void displayTransactionHistory();
};

#endif