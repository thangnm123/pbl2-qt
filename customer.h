#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <stack>
#include "person.h"
#include "book.h"
#include "transaction.h"

using namespace std;

class Customer : public Person{// thieu mua,muon
private:
    string id;//vd: CUS001
    stack<Transaction> history;
    stack<Transaction> borrow;
    stack<Transaction> cart;

public:
    /*Ham Constructor va Destructor*/
    Customer(string name = "Nguyen Van A",
             int age = 18,
             Date birth_day = Date(),
             string gender = "Nam",
             Address address = Address(), // Address() ham khoi tao
             string phone_number = "0987654321",
             string customer_id = "0000000",
             const stack<Transaction> &init_history = stack<Transaction>(),
             const stack<Transaction> &init_borrow = stack<Transaction>(),
             const stack<Transaction> &init_cart = stack<Transaction>());
    ~Customer();
    /*Ghi de*/
    void display() override;
    /*Ham Get*/
    string get_id()const;
    /*Ham Set*/
    void set_customer_id(const string &customer_id);
    /*Ham Khac*/
    stack<Transaction> get_history()const;
    stack<Transaction> get_borrow()const;
    stack<Transaction> get_cart()const;
    void add_cart(const Transaction &new_item);
    void add_borrow(const Transaction &new_item);
    void add_history(const Transaction &new_item);
    int return_book(const string &id,int quantity);

    void clear_cart();
};


#endif
