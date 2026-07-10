/*
----------------------------------------
Project : Bank Management System
File    : BankAccount.cpp
Author  : Atul Pandey
Purpose : Contains all banking operations
          like Deposit, Withdraw,
          Balance Inquiry and Fund Transfer.
----------------------------------------
*/

#include "Transactions.h"
#include "BankAccount.h"
#include<iostream>
#include<fstream>
#include<sstream>
#include<limits>
#include <cctype>
using namespace std;


// initial object value
BankAccount::BankAccount() {   
    balance = 0.0;
    name = "";
    accountNumber = "";
    bankName = "AAP BANK";
    ifsc = "AAPB000111";
}

// Generate unique account number every time
string BankAccount::generateAccountNumber() {

    ifstream file("AccountDetails.csv");

    if(!file) {           // file open check
        cout << "Unable to open AccountDetails.csv";
        return "100001";
    }

    string line;
    string lastLine;

    getline(file, line);  // Header line skip

    while(getline(file, line))       // Read file line by line
    {
        lastLine = line;
    }

    file.close();

    if(lastLine.empty())
    {
        return "100001";
    }

    stringstream ss(lastLine);

    string accountNumber;

    getline(ss, accountNumber, ',');

    int newaccountNumber = stoi(accountNumber);     // type casting from string to int

    newaccountNumber++;

    return to_string(newaccountNumber);
}


// Creates a new bank account and stores user details in CSV file
void BankAccount::createAccount() {

string name;
bool valid;

do   // repeat until user enter a alphabetical name
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Your Name : ";
    getline(cin, name);

    valid = true;

    // Empty string check
    if (name.empty())
    {
        valid = false;
    }

    // Check every character
    for (char ch : name)
    {
        if (!isalpha(ch) && ch != ' ')
        {
            valid = false;
            break;
        }
    }

    if (!valid)
    {
        cout << "Please enter alphabets only.\n";
    }

} while (!valid);

    while(true) {
    cout << "Enter Amount (more than 5000): ";
    cin >> balance;

    if(balance >= 5000)
        break;

    cout << "Minimum balance should be 5000.\n";
    }

    accountNumber = generateAccountNumber();

    ofstream file("AccountDetails.csv" , ios::app);

         if(!file) {
             cout << "Unable to open AccountDetails.csv" << endl;
             return;
         }

    file<<accountNumber<<","
        <<name<<","
        <<balance<<endl;

    file.close();

    Transactions transaction;

    transaction.saveTransaction(       // record transaction history
        accountNumber,
        "CREATE",
        balance,
        balance
    );

    cout<<"Account Created successfully"<<endl;
    cout<<"Your Account Number : "<<accountNumber<<endl;

}

// Deposits money into an existing account
void BankAccount::deposit() {
    
    ifstream file("AccountDetails.csv");  // opening a file in read mode
    ofstream temp("temp.csv");           // opening a file in write mode

    string line;
    getline(file, line);
    temp << line << endl;


    string searchAccount;
    double amount;
    bool found = false;

    double updatedBalance = 0;


    cout << "Enter Account Number : ";
    cin >> searchAccount;

    do {
        cout << "Enter deposit amount : ";
        cin >> amount;
        if (cin.fail()) {
            cout << "Please enter numbers only." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            amount = 0;   // taaki loop continue rahe
        }

        if(amount <= 0) {
            cout << "Please enter a valid amount" << endl;
        }

    } while(amount <= 0);


    while(getline(file, line)) {
        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss, accountNumber, ',');
        getline(ss, name, ',');
        getline(ss, balanceStr, ',');

        double newBalance = stod(balanceStr);

        if(accountNumber == searchAccount) {
            found = true;
            newBalance += amount;

            updatedBalance = newBalance;

            cout<<"Deposit Successful"<<endl;
            cout<<"Current Balance : "<<newBalance<<endl;
        }

        temp
        << accountNumber << ","
        << name << ","
        << newBalance << endl;
    }

    if(found == false) {
        cout<<"Account Not Found"<<endl;
    }

    file.close();

    temp.close();

    remove("AccountDetails.csv");
    rename("temp.csv",
       "AccountDetails.csv");

    if(found) {
        Transactions transaction;

        transaction.saveTransaction(
            searchAccount,
            "DEPOSIT",
            amount,
            updatedBalance
        );
    }
}


// Withdraws money after checking available account balance
void BankAccount::withdraw() {
    ifstream file("AccountDetails.csv");
    ofstream temp("temp.csv");

    string line;
    getline(file , line);
    temp<<line<<endl;

    string searchAccount;
    double amount;
    bool found = false;

    double updatedBalance = 0;
    bool withdrawalSuccess = false;
    
    
    cout<<"Enter Account Number : ";
    cin>>searchAccount;
    
    do {
        cout << "Enter withdrawal amount : ";
        cin >> amount;

        if (cin.fail()) {
            cout << "Please enter numbers only." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            amount = 0;   // taaki loop continue rahe
        }

        if(amount <= 0) {
            cout << "Please enter a valid amount" << endl;
        }

    } while(amount <= 0);

    while(getline(file, line)) {


        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss, accountNumber, ',');
        getline(ss, name, ',');
        getline(ss, balanceStr, ',');

        double newBalance = stod(balanceStr);

        if(accountNumber == searchAccount) {

            found = true;

            if(amount <= newBalance) {
                newBalance -= amount;

                updatedBalance = newBalance;
                withdrawalSuccess = true;

                cout<<"Withdrawal Successful"<<endl;
                cout<<"Current Balance : "<<newBalance<<endl;

            }

            else {
                cout<<"Insufficient Balance"<<endl;
            }
        }

        temp
        << accountNumber << ","
        << name << ","
        << newBalance << endl;
    }

    if(found == false) {
        cout<<"Incorrect Account Number"<<endl;
    }

    file.close();

    temp.close();

    remove("AccountDetails.csv");
    rename("temp.csv",
       "AccountDetails.csv");

    if(withdrawalSuccess) {
        Transactions transaction;

        transaction.saveTransaction(
            searchAccount,
            "WITHDRAW",
            amount,
            updatedBalance
        );
    }
}

// display the current balance to user
void BankAccount::checkBalance() {

    ifstream file("AccountDetails.csv");

    string line;
    getline(file, line);

    string searchAccount;
    bool found = false;

    cout<<"Enter Account Number : ";
    cin>>searchAccount;

    while(getline(file, line)) {

        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss, accountNumber, ',');
        getline(ss, name, ',');
        getline(ss, balanceStr, ',');

        if(accountNumber == searchAccount) {
            found = true;
            cout<<"Current Balance : "<<balanceStr<<endl;
            break;
        }
    }

    if(found == false) {
        cout<<"Account Not Found"<<endl;
    }

    file.close();
}

// display full Account details to user after verifying account number
void BankAccount::displayAccountDetails() {
    ifstream file("AccountDetails.csv");

    string line;
    getline(file,line);

    string searchAccount;
    bool found = false;

    cout<<"Enter Account Number : ";
    cin>>searchAccount;

    while(getline(file, line)) {

        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss,accountNumber,',');
        getline(ss,name,',');
        getline(ss,balanceStr,',');

        if(accountNumber == searchAccount) {
            found = true;

            cout<<"Account Number : "<<accountNumber<<endl;
            cout<<"Account Holder : "<<name<<endl;
            cout<<"Current Balance : "<<balanceStr<<endl;
            cout<<"Bank Name : "<<bankName<<endl;
            cout<<"IFSC CODE : "<<ifsc<<endl;
            break;
        }
    }

    if(found == false) {
        cout<<"Account Not Found"<<endl;
    }

    file.close();

}

// Transfers money from one account to another account
void BankAccount::fundTransfer() {
    ifstream file("AccountDetails.csv");     // Part 1 of code( fund transfer ) - Validation

    string line;

    getline(file, line);

    string senderAccount;
    string receiverAccount;
    double transferAmount;

    bool senderFound = false;
    bool receiverFound = false;
    bool sufficientBalance = false;

    double senderUpdatedBalance = 0;
    double receiverUpdatedBalance = 0;

    cout<<"Enter Sender Account : ";
    cin>>senderAccount;

    cout<<"Enter Receiver Account : ";
    cin>>receiverAccount;

    if (senderAccount == receiverAccount) {
        cout << "Sender and Receiver cannot be same.";
    return;
    }

    do {
        cout << "Enter Amount for Transfer : ";
        cin >> transferAmount;

        if (cin.fail()) {
            cout << "Please enter numbers only." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            transferAmount = 0;
        }

        if(transferAmount <= 0) {
            cout << "Please enter a valid amount." << endl;
        }

    } while(transferAmount <= 0);


    while(getline(file, line)) {

        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss,accountNumber,',');
        getline(ss,name,',');
        getline(ss,balanceStr,',');

        double currentBalance = stod(balanceStr);

        if(accountNumber == senderAccount) {
            senderFound = true;
            if(currentBalance >= transferAmount) {
                sufficientBalance = true;
            }
        }

        if(accountNumber == receiverAccount) {
            receiverFound = true;
        }

    }

    if(senderFound == false){
    cout<<"Sender Account Not Found";
    return;
    }

    if(receiverFound == false){
    cout<<"Receiver Account Not Found";
    return;
    }

    if(sufficientBalance == false){
    cout<<"Insufficient Balance";
    return;
    }


    file.close();

    ifstream file2("AccountDetails.csv");      // Part 2 of code( fund transfer ) - Updation
    ofstream temp("temp.csv");

    getline(file2, line);
    temp<<line<<endl;

    while(getline(file2, line)) {

        stringstream ss(line);

        string accountNumber;
        string name;
        string balanceStr;

        getline(ss,accountNumber,',');      // splitting CSV file
        getline(ss,name,',');
        getline(ss,balanceStr,',');

        double currentBalance = stod(balanceStr);  
        
        if(accountNumber == senderAccount) {

            // Update sender balance
            currentBalance -= transferAmount;
            senderUpdatedBalance = currentBalance;
        }
        
        if(accountNumber == receiverAccount) {

            // Update receiver balance
            currentBalance += transferAmount;
            receiverUpdatedBalance = currentBalance;
        }
        temp
            <<accountNumber<<","
            <<name<<","
            <<currentBalance<<endl;

    }

    file2.close();
    temp.close();

    remove("AccountDetails.csv");
    rename("temp.csv",
       "AccountDetails.csv");

    Transactions transaction;

    transaction.saveTransaction(   // record sender's transaction history
        senderAccount,
        "TRANSFER_OUT",
        transferAmount,
        senderUpdatedBalance
    );

    transaction.saveTransaction(    // record receiver transaction history
        receiverAccount,
        "TRANSFER_IN",
        transferAmount,
        receiverUpdatedBalance
    );

    cout<<"Transfer Successful"<<endl;
    cout<<"Thankyou for choosing us"<<endl;
}