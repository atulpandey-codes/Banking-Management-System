// Main function file of Bank management system project

#include<iostream>
#include "BankAccount.h"
#include "Transactions.h"

using namespace std;

int main() {

    // creating objects
    BankAccount account;
    Transactions transactionHistory;

    int choice;


    // menu for user
    while(true) {
        cout << "---------------- Welcome to AAP Bank ------------------" << endl;
        cout << "Enter 1 for Create Account" << endl;
        cout << "Enter 2 for Deposit" << endl;
        cout << "Enter 3 for Withdraw" << endl;
        cout << "Enter 4 for Check Balance" << endl;
        cout << "Enter 5 for Display Account Details" << endl;
        cout << "Enter 6 for Fund Transfer" << endl;
        cout << "Enter 7 for Transaction History"<<endl;
        cout << "Enter 8 for Exit" << endl;
        cout<<endl;

        cout << "Enter Choice : ";
        cin >> choice;

        switch(choice) {
            case 1:
                account.createAccount();
                cout<<endl;
                break;

            case 2:
                account.deposit();
                cout<<endl;
                break;

            case 3:
                account.withdraw();
                cout<<endl;
                break;

            case 4:
                account.checkBalance();
                cout<<endl;
                break;

            case 5:
                account.displayAccountDetails();
                cout<<endl;
                break;

            case 6:
                account.fundTransfer();
                cout<<endl;
                break;

            case 7:
                transactionHistory.displayTransactionHistory();
                cout<<endl;
                break;

            case 8:
                cout<<"Thankyou for choosing us"<<endl;
                cout<<"Have a nice day"<<endl;
                return 0;

            default:
                cout<<"-------------------- Invalid Choice -----------------"<<endl;
                cout<<endl;
        }
    }
}