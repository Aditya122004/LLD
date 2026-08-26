#include<bits/stdc++.h>
using namespace std;

class User
{
    string id;
    string name;

public:

    User(string id,string name)
    {
        this->id=id;
        this->name=name;
    }

    string getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }
};

class BalanceSheet
{
    unordered_map<string,
    unordered_map<string,double>> balance;

public:

    void addBalance(string from,
                    string to,
                    double amount)
    {
        balance[from][to]+=amount;
    }

    void showBalances()
    {
        for(auto &u:balance)
        {
            for(auto &v:u.second)
            {
                if(v.second>0)
                {
                    cout<<u.first
                        <<" owes "
                        <<v.first
                        <<" : "
                        <<v.second<<endl;
                }
            }
        }
    }
};

class Expense
{
protected:

    User* paidBy;

    double amount;

    vector<User*> users;

public:

    Expense(User* paidBy,
            double amount,
            vector<User*> users)
    {
        this->paidBy=paidBy;
        this->amount=amount;
        this->users=users;
    }

    virtual void split(
        BalanceSheet& balance)=0;

    virtual ~Expense(){}
};

class EqualExpense
    : public Expense
{
public:

    EqualExpense(User* paidBy,
                 double amount,
                 vector<User*> users)
        : Expense(paidBy,
                  amount,
                  users){}

    void split(
        BalanceSheet& balance)
        override
    {
        double share=
            amount/users.size();

        for(User* user:users)
        {
            if(user==paidBy)
                continue;

            balance.addBalance(
                user->getId(),
                paidBy->getId(),
                share
            );
        }
    }
};
class ExactExpense
    : public Expense
{
    vector<double> shares;

public:

    ExactExpense(
        User* paidBy,
        double amount,
        vector<User*> users,
        vector<double> shares)
        : Expense(
            paidBy,
            amount,
            users)
    {
        this->shares=shares;
    }

    void split(
        BalanceSheet& balance)
        override
    {
        for(int i=0;i<users.size();i++)
        {
            if(users[i]==paidBy)
                continue;

            balance.addBalance(
                users[i]->getId(),
                paidBy->getId(),
                shares[i]
            );
        }
    }
};
class PercentExpense
    : public Expense
{
    vector<double> percent;

public:

    PercentExpense(
        User* paidBy,
        double amount,
        vector<User*> users,
        vector<double> percent)
        : Expense(
            paidBy,
            amount,
            users)
    {
        this->percent=percent;
    }

    void split(
        BalanceSheet& balance)
        override
    {
        for(int i=0;i<users.size();i++)
        {
            if(users[i]==paidBy)
                continue;

            double share=
                amount*percent[i]/100;

            balance.addBalance(
                users[i]->getId(),
                paidBy->getId(),
                share);
        }
    }
};
class Splitwise
{
    unordered_map<
        string,
        User*> users;

    BalanceSheet balance;

public:

    void addUser(User* user)
    {
        users[user->getId()]=user;
    }

    void addExpense(
        Expense* expense)
    {
        expense->split(balance);
    }

    void showBalances()
    {
        balance.showBalances();
    }
};
int main()
{
    Splitwise app;

    User* alice=
        new User("U1","Alice");

    User* bob=
        new User("U2","Bob");

    User* charlie=
        new User("U3","Charlie");

    app.addUser(alice);
    app.addUser(bob);
    app.addUser(charlie);

    vector<User*> users=
    {
        alice,
        bob,
        charlie
    };

    Expense* expense=
        new EqualExpense(
            alice,
            900,
            users
        );

    app.addExpense(expense);

    app.showBalances();
}