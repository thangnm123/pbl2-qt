    #include "book.h"
#include"utilities.h"
#include<iostream>
#include<string.h>

using namespace std;
Book::Book(string id,
           string title,
           string author_name,
           string NXB,
           int price,
           int quantity,
           Date nam_XB): id(id),title(title), author_name(author_name),NXB(NXB),price(price),quantity(quantity),nam_XB(nam_XB){}
Book::~Book(){

}
void Book::display() const{
    cout << "|" << get_id()
    << " |" << get_name()
    << " |" << get_author_name()
    << " |" << get_NXB()
    << " |" << get_nam_XB().day << "/"
    << get_nam_XB().month << "/" << get_nam_XB().year
    << " |" << get_price()
    << " |" << get_quantity() << endl;
}
string Book::get_id() const{
    return this->id;
}
Date Book::get_nam_XB() const{
    return this->nam_XB;
}
string Book::get_author_name() const{
    return this->author_name;
}
string Book::get_name() const{
    return this->title;
}
string Book::get_NXB() const{
    return this->NXB;
}

int Book::get_price() const{
    return this->price;
}
int Book::get_quantity() const{
    return this->quantity;
}
void Book::set_nam_XB(Date b){
    // cout<<"Nhap nam xuat ban:"<<endl;
    // NhapDate(this->nam_XB);
    this->nam_XB=b;
}
void Book::set_book_id(string book_id){
    this->id = book_id;
}
void Book::set_title(string b){
    // cout<<"Nhap ten sach:";
    // cin>>this->title;
    this->title=b;
    fixcharacter(this->title);
}
void Book::set_author_name(string b){
    // cout<<"Nhap ten tac gia:";
    // cin>>this->author_name;
    this->author_name=b;
    fixcharacter(this->author_name);
}
void Book::set_NXB(string b){
    // cout<<"Nhap nha xuat ban:";
    // cin>>this->NXB;
    this->NXB=b;
    fixcharacter(this->NXB);
}
void Book::set_price(int b){
    // cout<<"Nhap gia tien:";
    // NhapSo(this->price);
    this->price=b;
}
void Book::set_quantity(int b){
    // cout<<"Nhap so luong:";
    // NhapSo(this->so_luong);
    this->quantity=b;
}


