#ifndef BOOK_H
#define BOOK_H
#include <iostream>
#include <string>
#include"utilities.h"
using namespace std;
class Book
{
private:
    string id;
    string title;
    string author_name;
    string NXB;
    int price;
    int quantity;
    Date nam_XB;
public:
    Book(string id = "",
         string title = "",
         string author_name = "",
         string NXB = "",
         int price = 0,
         int quantity = 0,
         Date nam_XB = Date());
    ~Book();
    void display() const;
    string get_id() const;
    string get_name() const;
    string get_author_name() const;
    string get_NXB() const;
    int get_price() const;
    int get_quantity() const;
    Date get_nam_XB() const;
    void set_book_id(string);
    void set_nam_XB(Date);
    void set_title(string);
    void set_author_name(string);
    void set_NXB(string);
    void set_price(int);
    void set_quantity(int);
};
#endif
