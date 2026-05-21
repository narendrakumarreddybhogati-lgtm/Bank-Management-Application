#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount {
public:
    int accNumber;
    char name[50];
    double balance;

    void createAccount() {
        cout << "Enter Account Number: "; cin >> accNumber;
        cout << "Enter Account Holder Name: "; cin.ignore(); cin.getline(name, 50);
        cout << "Enter Initial Deposit: "; cin >> balance;
    }

    void displayAccount() {
        cout << "\nAcc No: " << accNumber << " | Name: " << name << " | Balance: $" << balance;
    }
};

void saveToFile() {
    BankAccount acc;
    acc.createAccount();
    ofstream outFile("bank_data.dat", ios::binary | ios::app);
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(BankAccount));
    outFile.close();
    cout << "\nAccount successfully created and saved!";
}

void showAllAccounts() {
    BankAccount acc;
    ifstream inFile("bank_data.dat", ios::binary);
    if (!inFile) {
        cout << "No records found!";
        return;
    }
    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(BankAccount))) {
        acc.displayAccount();
    }
    inFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n\n--- BANK MANAGEMENT SYSTEM ---";
        cout << "\n1. Create Account\n2. View All Accounts\n3. Exit\nChoice: ";
        cin >> choice;
        switch(choice) {
            case 1: saveToFile(); break;
            case 2: showAllAccounts(); break;
        }
    } while (choice != 3);
    return 0;
}
