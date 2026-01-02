#include <iomanip>
#include <string>
#include "customer.h"
#include "bookstore.h"

using namespace std;


Customer::Customer(string name,
                   int age,
                   Date birth_day,
                   string gender,
                   Address address,
                   string phone_number,
                   string customer_id,
                   const stack<Transaction> &init_history,
                   const stack<Transaction> &init_borrow,
                   const stack<Transaction> &init_cart)
    :Person(name, age, birth_day, gender, address, phone_number), id(customer_id),history(init_history),borrow(init_borrow), cart(init_cart){
}
Customer::~Customer(){
}
string Customer::get_id()const{
    return id;
}
void Customer::set_customer_id(const string &customer_id){ //CUS0000000 || 1-9999999 ( 7 chu so)
    this->id = customer_id;
}

stack<Transaction> Customer::get_cart()const{
    return cart;
}
stack<Transaction> Customer::get_history()const{
    return history;
}
stack<Transaction> Customer::get_borrow()const{
    return borrow;
}
void Customer::clear_cart(){
    while(!cart.empty()){
        cart.pop();
    }
}
int Customer::return_book(const string &id,int quantity){
    int total = 0;
    stack<Transaction> temp;
    while(!borrow.empty()){
        Transaction current = borrow.top();
        borrow.pop();
        if(current.get_book_id() == id){
            int new_quantity = current.get_book_quantity() - quantity;
            if(new_quantity > 0){
                current.set_book_quantity(new_quantity);

                Date due_borrow = add_10day(current.get_date());
                Date current_time = parse_date(get_current_date());
                tm due_time = {0};
                due_time.tm_year = due_borrow.year - 1900;
                due_time.tm_mon = due_borrow.month - 1;
                due_time.tm_mday = due_borrow.day;
                tm now_time = {0};
                now_time.tm_year = current_time.year - 1900;
                now_time.tm_mon = current_time.month - 1;
                now_time.tm_mday = current_time.day;
                time_t due = mktime(&due_time);
                time_t now = mktime(&now_time);
                int cost = now - due;
                if(cost > 0){
                    total += cost/86400;
                    total *= quantity*1000;
                }
                temp.push(current);
            }
            else if(new_quantity < 0){
                return -1;
            }
        }
        else temp.push(current);
    }
    while(!temp.empty()){
        borrow.push(temp.top());
        temp.pop();
    }
    return total;
}
void Customer::add_cart(const Transaction &new_item){
    cart.push(new_item);
}
void Customer::add_borrow(const Transaction &new_item){
    borrow.push(new_item);
}
void Customer::add_history(const Transaction &new_item){
    history.push(new_item);
}

void Customer::display(){
    cout << "|" << setw(10) << "CUS" + get_id()
    << "|" << left << setw(15) << get_name()
    << "|" << setw(5) << get_age()
    << "|" << setw(12) << get_birth_day().tostring()
    << "|" << setw(8) << get_gender()
    << "|" << setw(15) << get_address().tostring()
    << "|" << setw(12) << get_phone_number()<<endl;
}
