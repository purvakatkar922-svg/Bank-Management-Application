#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    BankAccount(int accNo, string customerName, double amount) {
        accountNumber = accNo;
        name = customerName;
        balance = amount;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    string getName() {
        return name;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance = balance + amount;
            cout << "\nDeposit successful!";
        } else {
            cout << "\nInvalid amount!";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "\nInvalid amount!";
        }
        else if (amount > balance) {
            cout << "\nInsufficient balance!";
        }
        else {
            balance = balance - amount;
            cout << "\nWithdrawal successful!";
        }
    }

    void display() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. "
             << fixed << setprecision(2) << balance;
        cout << "\n";
    }
};

class Bank {
private:
    vector<BankAccount> accounts;

    void loadAccounts() {
        accounts.clear();

        ifstream file("accounts.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string acc, customer, amount;

            if (getline(ss, acc, '|') &&
                getline(ss, customer, '|') &&
                getline(ss, amount)) {

                stringstream a(acc);
                stringstream b(amount);

                int accNo;
                double bal;

                if (a >> accNo && b >> bal) {
                    accounts.push_back(
                        BankAccount(accNo, customer, bal)
                    );
                }
            }
        }

        file.close();
    }

    void saveAccounts() {
        ofstream file("accounts.txt");

        int i;

        for (i = 0; i < (int)accounts.size(); i++) {
            file << accounts[i].getAccountNumber()
                 << "|"
                 << accounts[i].getName()
                 << "|"
                 << accounts[i].getBalance()
                 << endl;
        }

        file.close();
    }

    int findAccount(int accNo) {
        int i;

        for (i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                return i;
            }
        }

        return -1;
    }

public:
    Bank() {
        loadAccounts();
    }

    void createAccount() {
        string customerName;
        double amount;
        int accNo = 1001;
        int i;

        for (i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getAccountNumber() >= accNo) {
                accNo = accounts[i].getAccountNumber() + 1;
            }
        }

        cout << "\nEnter customer name: ";
        getline(cin, customerName);

        cout << "Enter initial deposit: Rs. ";
        if (!(cin >> amount)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        cin.ignore(10000, '\n');

        if (customerName.empty() || amount < 0) {
            cout << "\nInvalid details!";
            return;
        }

        accounts.push_back(
            BankAccount(accNo, customerName, amount)
        );

        saveAccounts();

        cout << "\nAccount created successfully!";
        cout << "\nYour Account Number is: " << accNo;
    }

    void depositMoney() {
        int accNo;
        double amount;

        cout << "\nEnter account number: ";
        if (!(cin >> accNo)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount not found!";
            return;
        }

        cout << "Enter deposit amount: Rs. ";
        if (!(cin >> amount)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        accounts[index].deposit(amount);
        saveAccounts();
    }

    void withdrawMoney() {
        int accNo;
        double amount;

        cout << "\nEnter account number: ";
        if (!(cin >> accNo)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount not found!";
            return;
        }

        cout << "Enter withdrawal amount: Rs. ";
        if (!(cin >> amount)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        accounts[index].withdraw(amount);
        saveAccounts();
    }

    void checkBalance() {
        int accNo;

        cout << "\nEnter account number: ";
        if (!(cin >> accNo)) {
            cout << "\nInvalid input!";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount not found!";
        } else {
            accounts[index].display();
        }
    }

    void displayAllAccounts() {
        int i;

        if (accounts.empty()) {
            cout << "\nNo accounts available!";
            return;
        }

        cout << "\n----- ALL BANK ACCOUNTS -----\n";

        for (i = 0; i < (int)accounts.size(); i++) {
            accounts[i].display();
            cout << "-----------------------------\n";
        }
    }
};

int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n";
        cout << "\n       BANK MANAGEMENT SYSTEM";
        cout << "\n";
        cout << "\n1. Create New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Account Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n================================";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nPlease enter a valid number!";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                bank.createAccount();
                break;

            case 2:
                bank.depositMoney();
                break;

            case 3:
                bank.withdrawMoney();
                break;

            case 4:
                bank.checkBalance();
                break;

            case 5:
                bank.displayAllAccounts();
                break;

            case 6:
                cout << "\nThank you!!";
                break;

            default:
                cout << "\nInvalid choice! Try again.";
        }

    } while (choice != 6);

    return 0;
}
