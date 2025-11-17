#include <iostream>
using namespace std;

class ATM {
private:
    int pin;
    double balance;

public:
    // Constructor
    ATM(int userPin, double initialBalance) {
        pin = userPin;
        balance = initialBalance;
    }

    // PIN Verification
    bool verifyPin(int enteredPin) {
        return enteredPin == pin;
    }

    // Balance Inquiry
    void checkBalance() {
        cout << "\nYour current balance is: ₹" << balance << endl;
    }

    // Deposit Money
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\n₹" << amount << " deposited successfully!" << endl;
        } else {
            cout << "\nInvalid deposit amount!" << endl;
        }
    }

    // Withdraw Money (PIN asked again)
    void withdraw(double amount, int enteredPin) {
        if (!verifyPin(enteredPin)) {
            cout << "\nIncorrect PIN! Withdrawal denied." << endl;
            return;
        }

        if (amount <= 0) {
            cout << "\nInvalid withdrawal amount!" << endl;
        } 
        else if (amount > balance) {
            cout << "\nInsufficient balance!" << endl;
        } 
        else {
            balance -= amount;
            cout << "\n₹" << amount << " withdrawn successfully!" << endl;
        }
    }
};

int main() {
    ATM userATM(1234, 15000.0);  // PIN = 1234, Initial Balance = 15000
    int enteredPin, choice;
    double amount;

    cout << "===== ATM MACHINE =====\n";

    // Login PIN
    cout << "Enter your PIN to login: ";
    cin >> enteredPin;

    if (!userATM.verifyPin(enteredPin)) {
        cout << "\nIncorrect PIN! Access Denied.\n";
        return 0;
    }

    do {
        cout << "\n===== MENU =====";
        cout << "\n1. Balance Inquiry";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            userATM.checkBalance();
            break;

        case 2:
            cout << "\nEnter amount to deposit: ";
            cin >> amount;
            userATM.deposit(amount);
            break;

        case 3:
            cout << "\nEnter amount to withdraw: ";
            cin >> amount;

            // Ask PIN again during withdrawal
            cout << "Re-enter PIN for withdrawal: ";
            cin >> enteredPin;

            userATM.withdraw(amount, enteredPin);
            break;

        case 4:
            cout << "\nThank you for using our ATM!\n";
            break;

        default:
            cout << "\nInvalid choice, try again!";
        }

    } while (choice != 4);

    return 0;
}
