#include "Transactions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

// this function generate transaction ID for every transactions
string Transactions::generateTransactionID() {
    ifstream file("transactionDetails.csv");

    if(!file) {
        cout << "Unable to open transactionDetails.csv"<<endl;
        return "2030401";
    }

    string line;
    string lastline;

    getline(file, line);  // Header line skip

    while(getline(file, line))
    {
        lastline = line;
    }

    file.close();

    if(lastline.empty())
    {
        return "2030401";
    }

    stringstream ss(lastline);

    string TransactionID;

    getline(ss, TransactionID, ',');

    int newTransactionID = stoi(TransactionID);

    newTransactionID++;

    return to_string(newTransactionID);

}

// this function saves every transaction in CSV file with date and time also
void Transactions::saveTransaction (
    std::string accountNumber,
    std::string transactionType,
    double amount,
    double balanceAfterTransaction
    ) {
        ofstream file("transactionDetails.csv", ios::app);

        if(!file) {
            cout<<"Unable to open Transactions.csv"<<endl;
            return;
        }

        string transactionID = generateTransactionID();

        time_t now = time(nullptr);

        tm *localTime = localtime(&now);

        stringstream date;
        date << put_time(localTime, "%d-%m-%Y");

        stringstream currentTime;
        currentTime << put_time(localTime, "%H:%M:%S");

        date.str();
        currentTime.str();

        file
        << transactionID << ','
        << date.str() << ','
        << currentTime.str() << ','
        << accountNumber << ','
        << transactionType << ','
        << amount << ','
        << balanceAfterTransaction
        << endl;
}

// Displays transaction history of the selected account
void Transactions::displayTransactionHistory() {
    ifstream file("transactionDetails.csv");

    string line;
    getline(file,line);

    string searchAccount;
    bool found = false;

    cout<<"Enter Account Number : ";
    cin>>searchAccount;

    while(getline(file,line)) {
        stringstream ss(line);

        string transactionID;
        string date;
        string time;
        string accountNumber;
        string transactionType;
        string amount;
        string balance;

        getline(ss, transactionID, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');
        getline(ss, accountNumber, ',');
        getline(ss, transactionType, ',');
        getline(ss, amount, ',');
        getline(ss, balance, ',');

        if(accountNumber == searchAccount) {
            found = true;

            cout<<"----------TRANSACTION DETAIL----------"<<endl;
            cout<<"Transaction ID : "<<transactionID<<endl;
            cout<<"Date : "<<date<<endl;
            cout<<"Time : "<<time<<endl;
            cout<<"Account Number : "<<accountNumber<<endl;
            cout<<"Transaction Type : "<<transactionType<<endl;
            cout<<"Amount : "<<amount<<endl;
            cout<<"Current Balance : "<<balance<<endl;
            cout<<endl;
            cout<<"-------------------------------------------------"<<endl;
        }
    }

    if(found == false) {
        cout<<"No Transaction history exist"<<endl;
        return;
    }

    file.close();
}