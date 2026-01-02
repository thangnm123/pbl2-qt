#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <iostream>
#include "person.h"

using namespace std;

class Employee : public Person{
private:
    string employee_id;
    string shift;

    //qt
    string position;
    string username;
    string password;
public:
    Employee(string name = "Nguyen Van A",
             int age = 18,
             Date birth_day = Date(),
             string gender = "Nam",
             Address address = Address(),
             string phone_number = "0987654321",
             string employee_id = "EMP0000000",
             string shift = "00:00:00 - 05:00:00",
             //qt//
             string username = "EMP000",
             string password = "1"
             );
    ~Employee();
    string get_id() const;
    string get_shift() const;
    void display() override;
    void set_employee_id(string employee_id);
    void set_shift(string shift);
    ///qt///
    // string get_position() const;
    string get_username() const;
    string get_password() const;
    // void set_position(string position);
    void set_username(string username);
    void set_password(string password);

};

#endif
