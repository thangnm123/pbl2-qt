#include"transaction.h"
using namespace std;

Transaction::Transaction(string id ,string cus_id ,string book_id ,int price ,int quantity ,int status ,Time t ,Date d ){
    this->id = id;
    this->customer_id = cus_id;
    this->book_id = book_id;
    this->book_price=price;
    this->book_quantity=quantity;
    this->status=status;
    this->time=t;
    this->date=d;
}
string Transaction::get_id()const{
    return this->id;
}
string Transaction::get_customer_id() const{
    return this->customer_id;
}
string Transaction::get_book_id() const{
    return this->book_id;
}
int Transaction::get_book_price() const{
    return this->book_price;
}
int Transaction::get_book_quantity() const{
    return this->book_quantity;
}
string Transaction::get_status() const{
    if(status == 0) return "Mua";
    if(status == 1) return "Muon";
    return "Da Tra";
}
Time Transaction::get_time() const{
    return this->time;
}
Date Transaction::get_date() const{
    return this->date;
}
void Transaction::set_id(string id){
    this->id = id;
}
void Transaction::set_customer_id(string customer_id){
    this->customer_id = customer_id;
}
void Transaction::set_book_id(string book_id){
    this->book_id = book_id;
}
void Transaction::set_book_price(int book_price){
    this->book_price = book_price;
}
void Transaction::set_status(int status){
    this->status = status;
}
void Transaction::set_book_quantity(int quantity){
    this->book_quantity = quantity;
}
void Transaction::set_time(Time time){
    this->time = time;
}
void Transaction::set_date(Date date){
    this->date = date;
}
