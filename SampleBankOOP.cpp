#include <iostream>

using namespace std;

class Account {
protected:
    string name;
    double balance;

public:
    Account(string name, double balance)
      : name(name), balance((balance > 0) ? balance : 0){}

    virtual string getAccountType() const = 0;

    virtual void deposit(double amount) {
        cout << "Depositing " << amount
             << " to " << getAccountType() << endl;

        if (amount <= 0) {
            cout << "You cannot deposit amount less than 1." << endl;
            return;
        }

        balance += amount;
        display();
    }

    virtual void withdraw(double amount) = 0;

    double getBalance() const {
        return balance;
    }

    virtual void display() const {
        cout << "Account Holder: " << name << endl;
        cout << "Balance: " << balance << "\n\n";
    }

    virtual ~Account() {}
};

class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(string name, double balance, double interestRate)
      : Account(name, balance), interestRate((interestRate > 0) ? interestRate : 0){}

    string getAccountType() const override {
        return "Savings Account";
    }

    void withdraw(double amount) override {
        cout << "Withdrawing " << amount
             << " from " << getAccountType() << endl;

        if (amount <= 0) {
            cout << "You cannot withdraw amount less than 1." << endl;
            return;
        }

        double tempBalance = balance - amount;

        if (tempBalance < 500) {
            cout << "Withdrawal Denied: minimum balance required." << endl;
            return;
        }

        balance -= amount;
        display();
    }

    void applyInterest() {
        cout << "Applying " << interestRate << "% interest rate to "
             << getAccountType() << endl;

        double interest = balance * (interestRate / 100);
        balance += interest;
        display();
    }
};

class CheckingAccount : public Account {
private:
    double overdraftLimit;

public:
    CheckingAccount(string name, double balance, double overdraftLimit)
        : Account(name, balance), overdraftLimit((overdraftLimit > 0) ? overdraftLimit : 0){}

    string getAccountType() const override {
        return "Checking Account";
    }

    void withdraw(double amount) override {
        cout << "Withdrawing " << amount
             << " from " << getAccountType() << endl;

        if (balance - amount >= -overdraftLimit) {
            double overdraftUsed = 0;

            if (balance - amount < 0) {
                overdraftUsed = -(balance - amount);
            }

            balance -= amount;
            display();

            cout << "Overdraft used: " << overdraftUsed << endl;
            cout << "Remaining overdraft: "
                 << overdraftLimit - overdraftUsed << "\n\n";
        } else {
            cout << "Withdrawal denied. Overdraft limit exceeded.\n\n";
        }
    }
};

int main() {
    SavingsAccount account1("Jane Doe", 5000.00, 2.5);
    CheckingAccount account2("John Doe", 3000.00, 500);
    
    account1.withdraw(500);
    account1.applyInterest();
    account1.deposit(2000);
    account1.withdraw(6112);
    
    account2.withdraw(500);
    account2.deposit(2000);
    account2.withdraw(5000);
    
    return 0;
}
