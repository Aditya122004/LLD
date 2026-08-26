#include <bits/stdc++.h>
using namespace std;
enum class TransactionType {
    WITHDRAW,
    DEPOSIT,
    BALANCE_INQUIRY
};
class Card {
private:
    string cardNumber;
    string pin;
    BankAccount* account;

public:
    Card(string cardNumber, string pin)
        : cardNumber(cardNumber), pin(pin), account(nullptr) {}

    void setBankAccount(BankAccount* acc) {
        account = acc;
    }

    BankAccount* getBankAccount() {
        return account;
    }

    bool validatePin(const string& enteredPin) {
        return pin == enteredPin;
    }

    string getCardNumber() const {
        return cardNumber;
    }
};
class BankAccount {
private:
    string accountNumber;
    double balance;
public:
    BankAccount(string accountNumber, double balance)
        : accountNumber(accountNumber), balance(balance) {}

    bool withdraw(double amount) {

        if (balance < amount)
            return false;

        balance -= amount;
        return true;
    }

    void deposit(double amount) {
        balance += amount;
    }

    double getBalance() const {
        return balance;
    }

    string getAccountNumber() const {
        return accountNumber;
    }
};
class Customer {
private:
    string name;
    Card* card;
public:
    Customer(string name, Card* card)
        : name(name), card(card) {}

    Card* getCard() {
        return card;
    }

    string getName() const {
        return name;
    }
};
class Screen {
public:
    void displayMessage(const string& message) {
        cout << message << endl;
    }

    void displayBalance(double balance) {
        cout << "Available Balance : Rs. " << balance << endl;
    }
};
class Keypad {
public:
    string getPin() {

        string pin;
        cout << "Enter PIN : ";
        cin >> pin;

        return pin;
    }
    int getChoice() {

        int choice;
        cout << "Enter Choice : ";
        cin >> choice;

        return choice;
    }
    double getAmount() {

        double amount;
        cout << "Enter Amount : ";
        cin >> amount;

        return amount;
    }
};
class CardReader {
public:
    Card* readCard(Card* card) {
        cout << "Card Inserted Successfully\n";
        return card;
    }
    void ejectCard() {
        cout << "Please Collect Your Card\n";
    }
};
class ReceiptPrinter {
public:
    void printReceipt(const string& text) {
        cout << "\n========== RECEIPT ==========\n";
        cout << text << endl;
        cout << "=============================\n";
    }
};
class CashDispenser {
protected:
    CashDispenser* next;
public:
    CashDispenser() : next(nullptr) {}
    virtual ~CashDispenser() {}
    void setNext(CashDispenser* dispenser) {
        next = dispenser;
    }
    virtual bool dispense(int amount) = 0;
};
class Rs2000Dispenser : public CashDispenser {
public:
    bool dispense(int amount) override {
        int notes = amount / 2000;
        int remaining = amount % 2000;
        if(notes > 0)
            cout << "Dispensing "
                 << notes
                 << " x Rs.2000 notes\n";
        if(remaining == 0)
            return true;
        if(next)
            return next->dispense(remaining);
        return false;
    }
};
class Rs500Dispenser : public CashDispenser {
public:
    bool dispense(int amount) override {
        int notes = amount / 500;
        int remaining = amount % 500;
        if(notes > 0)
            cout << "Dispensing "
                 << notes
                 << " x Rs.500 notes\n";
        if(remaining == 0)
            return true;
        if(next)
            return next->dispense(remaining);
        return false;
    }
};
class Rs200Dispenser : public CashDispenser {
public:
    bool dispense(int amount) override {
        int notes = amount / 200;
        int remaining = amount % 200;
        if(notes > 0)
            cout << "Dispensing "
                 << notes
                 << " x Rs.200 notes\n";
        if(remaining == 0)
            return true;
        if(next)
            return next->dispense(remaining);
        return false;
    }
};
class Rs100Dispenser : public CashDispenser {
public:
    bool dispense(int amount) override {
        int notes = amount / 100;
        int remaining = amount % 100;
        if(notes > 0)
            cout << "Dispensing "
                 << notes
                 << " x Rs.100 notes\n";
        if(remaining == 0)
            return true;
        if(next)
            return next->dispense(remaining);
        return false;
    }
};
class ATMState {
public:
    virtual ~ATMState() {}
    virtual void insertCard(ATM* atm, Card* card) {
        cout << "Operation Not Allowed\n";
    }
    virtual void enterPin(ATM* atm, const string& pin) {
        cout << "Operation Not Allowed\n";
    }
    virtual void withdraw(ATM* atm, int amount) {
        cout << "Operation Not Allowed\n";
    }
    virtual void balanceInquiry(ATM* atm) {
        cout << "Operation Not Allowed\n";
    }
    virtual void ejectCard(ATM* atm) {
        cout << "Operation Not Allowed\n";
    }
};
class HasCardState : public ATMState {
public:
    void enterPin(ATM* atm, const string& pin) override;
    void ejectCard(ATM* atm) override;
};
class IdleState : public ATMState {
public:
    void insertCard(ATM* atm, Card* card) override;
};
class AuthenticatedState : public ATMState {
public:
    void withdraw(ATM* atm, int amount) override;
    void balanceInquiry(ATM* atm) override;
    void ejectCard(ATM* atm) override;
};
class DispensingState : public ATMState {
public:
    void ejectCard(ATM* atm) override;
};
class ATM {
private:
    ATMState* currentState;
    Card* currentCard;
    Screen screen;
    Keypad keypad;
    CardReader cardReader;
    ReceiptPrinter printer;
    CashDispenser* cashDispenser;
    IdleState idleState;
    HasCardState hasCardState;
    AuthenticatedState authenticatedState;
    DispensingState dispensingState;
public:
    ATM() {
        currentCard = nullptr;
        currentState = &idleState;
        CashDispenser* d2000 = new Rs2000Dispenser();
        CashDispenser* d500 = new Rs500Dispenser();
        CashDispenser* d200 = new Rs200Dispenser();
        CashDispenser* d100 = new Rs100Dispenser();
        d2000->setNext(d500);
        d500->setNext(d200);
        d200->setNext(d100);
        cashDispenser = d2000;
    }
    void setState(ATMState* state) {
        currentState = state;
    }
    ATMState* getIdleState() {
        return &idleState;
    }
    ATMState* getHasCardState() {
        return &hasCardState;
    }
    ATMState* getAuthenticatedState() {
        return &authenticatedState;
    }
    ATMState* getDispensingState() {
        return &dispensingState;
    }
    void setCurrentCard(Card* card) {
        currentCard = card;
    }
    Card* getCurrentCard() {
        return currentCard;
    }
    void removeCurrentCard() {
        currentCard = nullptr;
    }
    Screen& getScreen() {
        return screen;
    }
    CardReader& getCardReader() {
        return cardReader;
    }
    ReceiptPrinter& getPrinter() {
        return printer;
    }
    CashDispenser* getCashDispenser() {
        return cashDispenser;
    }
    void insertCard(Card* card) {
        currentState->insertCard(this, card);
    }
    void enterPin(const string& pin) {
        currentState->enterPin(this, pin);
    }
    void withdraw(int amount) {
        currentState->withdraw(this, amount);
    }
    void balanceInquiry() {
        currentState->balanceInquiry(this);
    }
    void ejectCard() {
        currentState->ejectCard(this);
    }
};
void IdleState::insertCard(ATM* atm, Card* card) {
    atm->getCardReader().readCard(card);
    atm->setCurrentCard(card);
    atm->getScreen().displayMessage(
        "Card Accepted"
    );
    atm->setState(
        atm->getHasCardState()
    );
}
void HasCardState::enterPin(
    ATM* atm,
    const string& pin
) {
    Card* card = atm->getCurrentCard();
    if(card->validatePin(pin)) {
        atm->getScreen().displayMessage(
            "PIN Verified"
        );
        atm->setState(
            atm->getAuthenticatedState()
        );
    }
    else {
        atm->getScreen().displayMessage(
            "Incorrect PIN"
        );
        ejectCard(atm);
    }
}
void HasCardState::ejectCard(
    ATM* atm
) {
    atm->getCardReader().ejectCard();
    atm->removeCurrentCard();
    atm->setState(
        atm->getIdleState()
    );
}


void AuthenticatedState::balanceInquiry(
    ATM* atm
) {
    BankAccount* account =
        atm->getCurrentCard()->getBankAccount();
    atm->getScreen().displayBalance(
        account->getBalance()
    );
}

void AuthenticatedState::withdraw(
    ATM* atm,
    int amount
) {
    BankAccount* account =
        atm->getCurrentCard()->getBankAccount();
    if(account->getBalance() < amount) {
        atm->getScreen().displayMessage(
            "Insufficient Balance"
        );
        return;
    }
    if(amount % 100 != 0) {
        atm->getScreen().displayMessage(
            "Invalid Amount"
        );
        return;
    }
    account->withdraw(amount);
    atm->setState(
        atm->getDispensingState()
    );
    atm->getCashDispenser()->dispense(amount);
    atm->getPrinter().printReceipt(
        "Withdrawal Successful"
    );
    atm->setState(
        atm->getAuthenticatedState()
    );
}
void AuthenticatedState::ejectCard(
    ATM* atm
) {
    atm->getCardReader().ejectCard();
    atm->removeCurrentCard();
    atm->setState(
        atm->getIdleState()
    );
}
void DispensingState::ejectCard(
    ATM* atm
) {
    atm->getCardReader().ejectCard();
    atm->removeCurrentCard();
    atm->setState(
        atm->getIdleState()
    );
}
int main() {
    BankAccount* account =
        new BankAccount("SBI12345", 15000);
    Card* card =
        new Card("9876543212345678", "1234");
    card->setBankAccount(account);
    Customer* customer =
        new Customer("Aditya", card);
    ATM atm;
    cout << "========== ATM Simulation ==========\n\n";
    atm.insertCard(customer->getCard());
    string pin;
    cout << "Enter PIN : ";
    cin >> pin;
    atm.enterPin(pin);
    while (true) {
        cout << "\n";
        cout << "1. Balance Inquiry\n";
        cout << "2. Withdraw Cash\n";
        cout << "3. Exit\n";
        int choice;
        cout << "Enter Choice : ";
        cin >> choice;
        if (choice == 1) {
            atm.balanceInquiry();
        }
        else if (choice == 2) {
            int amount;
            cout << "Enter Amount : ";
            cin >> amount;
            atm.withdraw(amount);
        }
        else if (choice == 3) {
            atm.ejectCard();
            break;
        }
        else {
            cout << "Invalid Choice\n";
        }
    }
    delete customer;
    delete card;
    delete account;

    return 0;
}