#include "person.h"

using namespace std;

Person::Person(string name,
               int age,
               Date birth_day,
               string gender,
               Address address,
               string phone_number)
    : name(name), age(age), birth_day(birth_day), gender(gender), address(address), phone_number(phone_number){}
Person::~Person(){
}
string Person::get_name()const{
    return name;
}
int Person::get_age()const{
    return age;
}
Date Person::get_birth_day()const{
    return birth_day;
}
string Person::get_gender()const{
    return gender;
}
Address Person::get_address()const{
    return address;
}
string Person::get_phone_number()const{
    return phone_number;
}

void Person::set_name(const string &fullname){
    this->name = fullname;
}
void Person::set_age(const int &age){
    this->age = age;
}
void Person::set_birth_day(const Date &date){
    this->birth_day = date;
}
void Person::set_gender(const string &gender){
    this->gender = gender;
}
void Person::set_address(const Address &address){
    this->address = address;
}
void Person::set_phone_number(const string &phone_number){
    this->phone_number = phone_number;
}
