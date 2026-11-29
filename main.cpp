// Banking_System
// Customer, Account and Transaction classes with deposit, withdraw, transfer and history.
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string time;
    string note;
    Transaction(string t, double a, string n = "") : type(t), amount(a), note(n) {
        time_t now = ::time(nullptr);
        char buf[30];
        strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", localtime(&now));
        time = buf;
    }
};

class Account {
    int accNo;
    double balance;
    vector<Transaction> history;
public:
    Account(int no, double initial = 0) : accNo(no), balance(initial) {
        if (initial > 0) history.push_back(Transaction("OPENING", initial));
    }
    int getAccNo() const { return accNo; }
    double getBalance() const { return balance; }

    bool deposit(double amt, const string& note = "") {
        if (amt <= 0) return false;
        balance += amt;
        history.push_back(Transaction("DEPOSIT", amt, note));
        return true;
    }
    bool withdraw(double amt, const string& note = "") {
        if (amt <= 0 || amt > balance) return false;
        balance -= amt;
        history.push_back(Transaction("WITHDRAW", amt, note));
        return true;
    }
    void showHistory(int last = 10) const {
        cout << "\nRecent transactions (Acc " << accNo << "):\n";
        if (history.empty()) { cout << "  No transactions yet.\n"; return; }
        int start = history.size() > (size_t)last ? history.size() - last : 0;
        for (size_t i = start; i < history.size(); i++)
            cout << "  " << history[i].time << " | " << left << setw(9)
                 << history[i].type << " | " << fixed << setprecision(2)
                 << history[i].amount << " " << history[i].note << "\n";
    }
};

class Customer {
    int id;
    string name, phone;
    vector<Account> accounts;
public:
    Customer(int i, string n, string p) : id(i), name(n), phone(p) {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    Account& addAccount(int accNo, double initial) {
        accounts.emplace_back(accNo, initial);
        return accounts.back();
    }
    vector<Account>& getAccounts() { return accounts; }
};

class Bank {
    vector<Customer> customers;
    int nextCustId = 1, nextAccNo = 1001;

    Account* findAccount(int accNo) {
        for (auto& c : customers)
            for (auto& a : c.getAccounts())
                if (a.getAccNo() == accNo) return &a;
        return nullptr;
    }
public:
    void createCustomer() {
        string name, phone;
        double initial;
        cout << "Customer name: ";
        cin >> ws; getline(cin, name);
        cout << "Phone: ";
        cin >> phone;
        cout << "Initial deposit: ";
        cin >> initial;
        if (initial < 0) { cout << "Invalid amount.\n"; return; }
        customers.emplace_back(nextCustId, name, phone);
        Account& a = customers.back().addAccount(nextAccNo, initial);
        cout << "Created! Customer ID: " << nextCustId
             << ", Account No: " << a.getAccNo() << "\n";
        nextCustId++; nextAccNo++;
    }
    void deposit() {
        int no; double amt;
        cout << "Account no: "; cin >> no;
        Account* a = findAccount(no);
        if (!a) { cout << "Account not found.\n"; return; }
        cout << "Amount: "; cin >> amt;
        cout << (a->deposit(amt) ? "Deposit successful.\n" : "Invalid amount.\n");
    }
    void withdraw() {
        int no; double amt;
        cout << "Account no: "; cin >> no;
        Account* a = findAccount(no);
        if (!a) { cout << "Account not found.\n"; return; }
        cout << "Amount: "; cin >> amt;
        cout << (a->withdraw(amt) ? "Withdrawal successful.\n"
                                  : "Invalid amount or insufficient balance.\n");
    }
    void transfer() {
        int from, to; double amt;
        cout << "From account: "; cin >> from;
        cout << "To account: "; cin >> to;
        Account* a = findAccount(from);
        Account* b = findAccount(to);
        if (!a || !b || from == to) { cout << "Invalid accounts.\n"; return; }
        cout << "Amount: "; cin >> amt;
        if (a->withdraw(amt, "-> Acc " + to_string(to))) {
            b->deposit(amt, "<- Acc " + to_string(from));
            cout << "Transfer successful.\n";
        } else cout << "Invalid amount or insufficient balance.\n";
    }
    void showInfo() {
        int no;
        cout << "Account no: "; cin >> no;
        for (auto& c : customers)
            for (auto& a : c.getAccounts())
                if (a.getAccNo() == no) {
                    cout << "\nCustomer ID : " << c.getId()
                         << "\nName        : " << c.getName()
                         << "\nPhone       : " << c.getPhone()
                         << "\nAccount No  : " << a.getAccNo()
                         << "\nBalance     : " << fixed << setprecision(2)
                         << a.getBalance() << "\n";
                    a.showHistory();
                    return;
                }
        cout << "Account not found.\n";
    }
};

int main() {
    Bank bank;
    int ch;
    do {
        cout << "\n=== BANKING SYSTEM ===\n"
             << "1. Create customer & account\n2. Deposit\n3. Withdraw\n"
             << "4. Transfer funds\n5. Account info & history\n6. Exit\nChoice: ";
        if (!(cin >> ch)) { cin.clear(); cin.ignore(1000, '\n'); ch = 0; }
        switch (ch) {
            case 1: bank.createCustomer(); break;
            case 2: bank.deposit(); break;
            case 3: bank.withdraw(); break;
            case 4: bank.transfer(); break;
            case 5: bank.showInfo(); break;
            case 6: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 6);
    return 0;
}
