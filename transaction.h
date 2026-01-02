#include"utilities.h"
#include "book.h"
#include<iostream>
#include<string.h>
using namespace std;

class Transaction
{
private:
    string id;
    string customer_id;
    string book_id;
    int book_price;
    int book_quantity;
    int status;
    Time time;
    Date date;
public:
    Transaction(string id = "0",string cus_id = "CUS0000000",string book_id = "BOOK0000000",int price = 0,int quantity = 0,int status = 0,Time t = Time(),Date d = Date());
    string get_id() const;
    string get_customer_id() const;
    string get_book_id() const;
    int get_book_price() const;
    int get_book_quantity() const;
    string get_status() const;
    Time get_time() const;
    Date get_date() const;
    void set_id(string id);
    void set_customer_id(string customer_id);
    void set_book_id(string book_id);
    void set_book_price(int book_price);
    void set_status(int status);
    void set_book_quantity(int quantity);
    void set_time(Time time);
    void set_date(Date date);
};
