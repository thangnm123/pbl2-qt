#include <iomanip>
#include <string>
#include "employee.h"

using namespace std;

Employee::Employee(string name,
                   int age,
                   Date birth_day,
                   string gender,
                   Address address,
                   string phone_number,
                   string employee_id,
                   string shift,
                   //qt//
                   string username,
                   string password):Person(name,age,birth_day,gender,address,phone_number),employee_id(employee_id),shift(shift)
                    //qt
                   ,username(username),password(password)

{}
Employee::~Employee(){

}
void Employee::display(){
    cout << "|" << setw(10) << "EMP" + get_id()
    << "|" << left << setw(15) << get_name()
    << "|" << setw(5) << get_age()
    << "|" << setw(12) << get_birth_day().tostring()
    << "|" << setw(8) << get_gender()
    << "|" << setw(15) << get_address().tostring()
    << "|" << setw(12) << get_phone_number()
    << "|" << setw(10) << get_shift()<<endl;
}
string Employee::get_id() const{
    return employee_id;
}
string Employee::get_shift() const{
    return shift;
}
void Employee::set_employee_id(string employee_id){
    this->employee_id = employee_id;
}
void Employee::set_shift(string shift){
    this->shift = shift;
}
//qt//
// string Employee::get_position() const{
//     return position;
// }
string Employee::get_username() const{
    return username;
}
string Employee::get_password() const{
    return password;
}
// void Employee::set_position(string position) {
//     this->position = position;
// }
void Employee::set_username(string username) {
    this->username = username;
}
void Employee::set_password(string password) {
    this->password = password;
}
