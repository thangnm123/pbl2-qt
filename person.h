#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include "utilities.h"

using namespace std;

class Person{
private:
    string name;
    int age;
    Date birth_day;
    string gender;
    Address address;
    string phone_number;
public:
    /*Ham Constructaor va Destructor*/
    Person(string name,
           int age,
           Date birth_day,
           string gender,
           Address address,
           string phone_number);
    ~Person();
    /*Phuong thuc ao thuan tuy*/
    virtual void display() = 0;
    /*Ham Get*/
    string get_name()const;
    int get_age()const;
    Date get_birth_day()const;
    string get_gender()const;
    Address get_address()const;
    string get_phone_number()const;
    /*Ham Set*/ //sua lai co tham so
    void set_name(const string &fullname);
    void set_age(const int &age);
    void set_birth_day(const Date &date);
    void set_gender(const string &gender);
    void set_address(const Address &address);
    void set_phone_number(const string &phone_number);
};

#endif
