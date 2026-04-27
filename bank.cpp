#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "Insufficient Balance!\n";
    }
};

// Function to write account to file
void writeAccount() {
    BankAccount acc;
    ofstream outFile("accounts.dat", ios::binary | ios::app);
    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));
    outFile.close();
    cout << "Account Created Successfully!\n";
}

// Function to display all accounts
void displayAll() {
    BankAccount acc;
    ifstream inFile("accounts.dat", ios::binary);

    if (!inFile) {
        cout << "File not found!\n";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        acc.showAccount();
    }
    inFile.close();
}

// Function to deposit/withdraw
void modifyAccount(int accNo, int option) {
    BankAccount acc;
    fstream file("accounts.dat", ios::binary | ios::in | ios::out);
    bool found = false;

    while (!file.eof() && !found) {
        streampos pos = file.tellg();
        file.read(reinterpret_cast<char*>(&acc), sizeof(acc));

        if (acc.getAccountNumber() == accNo) {
            acc.showAccount();

            float amt;
            if (option == 1) {
                cout << "\nEnter amount to deposit: ";
                cin >> amt;
                acc.deposit(amt);
            } else {
                cout << "\nEnter amount to withdraw: ";
                cin >> amt;
                acc.withdraw(amt);
            }

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&acc), sizeof(acc));
            cout << "Transaction Successful!\n";
            found = true;
        }
    }

    if (!found)
        cout << "Account not found!\n";

    file.close();
}

// Function to search account
void searchAccount(int accNo) {
    BankAccount acc;
    ifstream inFile("accounts.dat", ios::binary);
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        if (acc.getAccountNumber() == accNo) {
            acc.showAccount();
            found = true;
        }
    }

    if (!found)
        cout << "Account not found!\n";

    inFile.close();
}

int main() {
    int choice, accNo;

    do {
        cout << "\n\n=== BANK MANAGEMENT SYSTEM ===";
        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Deposit Money";
        cout << "\n4. Withdraw Money";
        cout << "\n5. Search Account";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                writeAccount();
                break;

            case 2:
                displayAll();
                break;

            case 3:
                cout << "Enter Account Number: ";
                cin >> accNo;
                modifyAccount(accNo, 1);
                break;

            case 4:
                cout << "Enter Account Number: ";
                cin >> accNo;
                modifyAccount(accNo, 2);
                break;

            case 5:
                cout << "Enter Account Number: ";
                cin >> accNo;
                searchAccount(accNo);
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
