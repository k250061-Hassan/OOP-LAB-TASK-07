#include <iostream>

using namespace std;

class Account {
    
protected:
    int accountNumber;
    double balance;
    string accountHolderName;
    string accountType;

public:
    Account(int accNo, string name, double bal, string type)
    {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
        accountType = type;
    }

    void deposit(double amount)
    {
        balance += amount;
        cout << "Deposited: " << amount << endl;
    }

    virtual void withdraw(double amount)
    {
        if(amount > balance)
            cout << "Insufficient Balance!" << endl;
        else{
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        }
    }

    virtual void calculateInterest()
    {
        cout << "Base account has no fixed interest rule." << endl;
    }

    virtual void printStatement()
    {
        cout << "\nAccount Statement\n";
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
        cout << "Account Type: " << accountType << endl;
    }

    void getAccountInfo()
    {
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Account Number: " << accountNumber << endl;
    }
};

class SavingsAccount : public Account {

private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(int accNo, string name, double bal, double rate, double minBal)
        : Account(accNo, name, bal, "Savings")
    {
        interestRate = rate;
        minimumBalance = minBal;
    }

    void calculateInterest() override
    {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "Savings Interest Added: " << interest << endl;
    }

    void withdraw(double amount) override
    {
        if(balance - amount < minimumBalance)
            cout << "Cannot withdraw. Minimum balance required!" << endl;
        else{
            balance -= amount;
            cout << "Withdrawn from Savings: " << amount << endl;
        }
    }

    void printStatement() override
    {
        Account::printStatement();
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Minimum Balance: " << minimumBalance << endl;
    }
};

class CheckingAccount : public Account {

public:
    CheckingAccount(int accNo, string name, double bal)
        : Account(accNo, name, bal, "Checking") {}

    void calculateInterest() override
    {
        cout << "Checking accounts typically do not earn interest." << endl;
    }

    void printStatement() override
    {
        Account::printStatement();
        cout << "Account Type: Checking Account" << endl;
    }
};

class FixedDepositAccount : public Account {

private:
    string maturityDate;
    double fixedInterestRate;

public:
    FixedDepositAccount(int accNo, string name, double bal, string date, double rate)
        : Account(accNo, name, bal, "Fixed Deposit")
    {
        maturityDate = date;
        fixedInterestRate = rate;
    }

    void calculateInterest() override
    {
        double interest = balance * fixedInterestRate / 100;
        cout << "Fixed Deposit Interest: " << interest << endl;
    }

    void withdraw(double amount) override
    {
        cout << "Withdrawal not allowed before maturity date!" << endl;
    }

    void printStatement() override
    {
        Account::printStatement();
        cout << "Maturity Date: " << maturityDate << endl;
        cout << "Fixed Interest Rate: " << fixedInterestRate << "%" << endl;
    }
};

int main()
{
    SavingsAccount s1(101, "Hassan", 5000, 5, 1000);
    CheckingAccount c1(102, "Ali", 3000);
    FixedDepositAccount f1(103, "Ahmed", 10000, "01-12-2027", 7);

    cout << "\n--- Savings Account ---\n";
    s1.deposit(1000);
    s1.withdraw(2000);
    s1.calculateInterest();
    s1.printStatement();

    cout << "\n--- Checking Account ---\n";
    c1.deposit(500);
    c1.withdraw(1000);
    c1.calculateInterest();
    c1.printStatement();

    cout << "\n--- Fixed Deposit Account ---\n";
    f1.calculateInterest();
    f1.withdraw(1000);
    f1.printStatement();

    return 0;
}