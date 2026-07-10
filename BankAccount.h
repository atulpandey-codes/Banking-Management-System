#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <string>

// This class stores all information related to a bank account
class BankAccount {

    private:

        // class private data members
        std::string accountNumber;
        std::string name;
        double balance;
        std::string bankName;
        std::string ifsc;

    public:

        BankAccount();    // constructor

        // class member functions
        std::string generateAccountNumber();
        void createAccount();
        void deposit();
        void withdraw();
        void checkBalance();
        void displayAccountDetails();
        void fundTransfer();
};


#endif