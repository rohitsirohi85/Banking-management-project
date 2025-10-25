#include <iostream>
#include <string>
#include <stack>
#include <queue>
using namespace std;

// Transaction struct to store last action
struct Transaction {
    string type; // "Deposit" or "Withdraw"
    double amount;
};

// Account class
class Account {
public:
    int acc_no;
    string name;
    double balance;
    stack<Transaction> history; // stack to store last transactions

    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> acc_no;
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> balance;
        cout << " Account created successfully!\n";
    }


    void deposit() {
        double amount;
        cout << "Enter amount to deposit: ";
        cin >> amount;
        balance += amount;
        // push transaction to stack
        history.push({"Deposit", amount});
        cout << " Deposit successful! New balance: " << balance << endl;
    }

    void withdraw() {
        double amount;
        cout << "Enter amount to withdraw: ";
        cin >> amount;
        if (amount <= balance) {
            balance -= amount;
            // push transaction to stack
            history.push({"Withdraw", amount});
            cout << " Withdrawal successful! New balance: " << balance << endl;
        } else {
            cout << " Insufficient balance!\n";
        }
    }

    void undoLastTransaction() {
        if (!history.empty()) {
            Transaction last = history.top();
            history.pop();
            if (last.type == "Deposit") balance -= last.amount;
            else if (last.type == "Withdraw") balance += last.amount;
            cout << " Last transaction undone. New balance: " << balance << endl;
        } else {
            cout << " No transactions to undo!\n";
        }
    }

    void showDetails() {
        cout << "\n Account Details\n";
        cout << "Account Number: " << acc_no << endl;
        cout << "Account Holder: " << name << endl;
        cout << "Current Balance: " << balance << endl;
    }
};

int main() {
    queue<Account> bankQueue; // queue for customers waiting
    int choice;

    cout << "Welcome to the Bank!\n";

    while (true) {
        cout << "\n====== Banking Menu ======\n";
        cout << "1. Add Customer to Queue\n";
        cout << "2. Serve Next Customer\n";
        cout << "3. Show All Customers in Queue\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            Account acc;
            acc.createAccount();
            bankQueue.push(acc);
            cout << " Customer added to queue.\n";
        }
        else if (choice == 2) {
            if (bankQueue.empty()) {
                cout << " No customers in queue!\n";
            } else {
                Account &current = bankQueue.front();
                int action;
                cout << "\nServing Customer: " << current.name << endl;
                while (true) {
                    cout << "\n--- Customer Menu ---\n";
                    cout << "1. Deposit\n";
                    cout << "2. Withdraw\n";
                    cout << "3. Undo Last Transaction\n";
                    cout << "4. Show Account Details\n";
                    cout << "5. Finish Service\n";
                    cout << "Enter choice: ";
                    cin >> action;

                    if (action == 1) current.deposit();
                    else if (action == 2) current.withdraw();
                    else if (action == 3) current.undoLastTransaction();
                    else if (action == 4) current.showDetails();
                    else if (action == 5) break;
                    else cout << " Invalid choice!\n";
                }
                bankQueue.pop(); // remove served customer
                cout << " Customer service finished.\n";
            }
        }
        else if (choice == 3) {
            if (bankQueue.empty()) cout << " No customers in queue!\n";
            else {
                cout << "\nCustomers in Queue:\n";
                queue<Account> temp = bankQueue; // copy queue to display
                while (!temp.empty()) {
                    cout << "- " << temp.front().name << endl;
                    temp.pop();
                }
            }
        }
        else if (choice == 4) {
            cout << " Thank you for using the bank system!\n";
            break;
        }
        else cout << " Invalid choice!\n";
    }
    return 0;
}

