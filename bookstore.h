#ifndef BOOKSTORE_H
#define BOOKSTORE_H

#define COST_PERSENT 0.1


#define FILE_CUSTOMER_INPUT "customers.txt"
#define FILE_EMPLOYEE_INPUT "employees.txt"
#define FILE_BOOK_INPUT "books.txt"
#define FILE_BORROW_INPUT "borrows.txt"
#define FILE_TRANSACTION_INPUT "transactions.txt"

#define FILE_CUSTOMER_OUTPUT "customers.txt"
#define FILE_EMPLOYEE_OUTPUT "employees.txt"
#define FILE_BOOK_OUTPUT "books.txt"
#define FILE_BORROW_OUTPUT "borrows.txt"
#define FILE_TRANSACTION_OUTPUT "transactions.txt"

#include <iostream>
#include <string>
#include <fstream>
#include <thread>
#include <chrono>
#include <filesystem>//
#include "utilities.h"
#include "employee.h"
#include "customer.h"
#include "book.h"
#include "dsa.h"

#include <QObject>
using namespace std;

class BookStore:public QObject {
private:
    HashTableBST<Customer> customers;
    HashTableBST<Employee> employees;
    HashTableBST<Book> books;
    stack<Transaction> transaction;

    template <class T>
    bool add_helper(const T &new_item, HashTableBST<T> &table);
    template <class T>
    bool remove_helper(const string &id, HashTableBST<T> &table);
    template <class T>
    T *search_by_id_helper(const string &id, HashTableBST<T> &table);
    template <class T>
    T *search_by_phone_number_helper(const string &phone_number,HashTableBST<T> &table);
    template <class T>
    stack<T*> search_by_name_helper(const string &keyword, HashTableBST<T> &table);
    // template <class T>
    // void sort_by_id_helper(Node<T> *node, BST<T> &res);

    // void find_customer_borrowed_helper(Node<Customer> *root, stack<Customer*> &customer_borrowed);
    void list_book_low_quantity_helper(Node<Book> *root,stack<Book> &res);
    void write_customer_to_file_helper(Node<Customer> *root,ofstream &file_customer_output,ofstream &file_borrow_output);
    void write_employee_to_file_helper(Node<Employee> *root,ofstream &file_employee_output);
    void write_book_to_file_helper(Node<Book> *root,ofstream &file_book_output);

    Q_OBJECT // <--- BẮT BUỘC PHẢI CÓ
public:

    friend class book_dialog;
    friend class employee_dialog;
    friend class customer_dialog;
    friend class buy_dialog;


    // BookStore(const string &file_customer_input = "",
    //           const string &file_employee_input = "",
    //           const string &file_book_input = "",
    //           const stack<Transaction> &init_transaction = stack<Transaction>());
    // //~BookStore();
    BookStore();
    ~BookStore();

    void add_transaction(const Transaction &new_item);

    void read_customer_from_file(const string &file_customer_input);
    void read_employee_from_file(const string &file_employee_input);
    void read_book_from_file(const string &file_book_input);

    void read_borrow_from_file(const string &file_borrow_input);
    void read_transaction_from_file(const string &file_transaction_input);

    void write_customer_to_file(const string &file_customer_output,const string &file_borrow_output);
    void write_emplyee_to_file(const string &file_employee_output);
    void write_book_to_file(const string &file_book_output);
    void write_transaction_to_file(const string &file_transaction_output);

    void save_to_file(const string &file_customer_output,
                      const string &file_employee_output,
                      const string &file_book_output,
                      const string &file_borrow_output,
                      const string &file_transaction_output);
    void save_to_file_2();

    // stack<Customer*> customer_borrowed();

    const HashTableBST<Book> &get_books_table()const;
    const HashTableBST<Customer> &get_customers_table()const;
    const HashTableBST<Employee> &get_employees_table()const;

    bool add_book(const Book &new_book);
    bool add_customer(const Customer &new_customer);
    bool add_employee(const Employee &new_employee);

    bool remove_book(const string &id);
    bool remove_customer(const string &id);
    bool remove_employee(const string &id);

    Book *search_by_id_book(const string &id);
    Customer *search_by_id_customer(const string &id);
    Employee *search_by_id_employee(const string &id);

    Customer *search_by_phone_number_customer(const string &phone_number);
    Employee *search_by_phone_number_employee(const string &id);

    stack<Book*> search_by_name_book(const string &keyword);
    stack<Customer*> search_by_name_customer(const string &keyword);
    stack<Employee*> search_by_name_employee(const string &keyword);

    BST<Book> sort_by_id_book();
    BST<Customer> sort_by_id_customer();
    BST<Employee> sort_by_id_employee();
    // BST<Book> sort_by_id_book(bool ASC = true);
    // BST<Customer> sort_by_id_customer(bool ASC = true);
    // BST<Employee> sort_by_id_employee(bool ASC = true);

    // BST<Book> sort_by_name_book(bool ASC = true);
    // BST<Customer> sort_by_name_customer(bool ASC = true);
    // BST<Employee> sort_by_name_employee(bool ASC = true);
    BST<Book> sort_by_name_book();
    BST<Customer> sort_by_name_customer();
    BST<Employee> sort_by_name_employee();

    bool buy_book(string id,const string &customer_id, const string &book_id, int quantity);
    bool borrow_book(string id,const string &customer_id, const string &book_id, int quantity);
    // bool return_book(string id,const string &customer_id,const string &book_id,int quantity);
    int return_book(string id,const string &customer_id,const string &book_id,int quantity);


    int calculate_total(const string &customer_id);
    // bool show_transaction_customer(const string &customer_id);
    bool show_history_customer(const string &customer_id);
    bool show_borrow_customer(const string &customer_id);
    bool show_transaction_all();

    stack<Transaction> search_transaction_by_id(const string &id);
    stack<Transaction> search_transaction_by_name(const string &name);
    stack<Transaction> get_transaction(){
        return this->transaction;
    }

    stack<Book> list_book_low_quantity();
    void top_selling_books(stack<Book*> &res ,stack<int> &quantity);
    void top_customers(stack<Customer*> &res ,stack<int> &revenue);
    void show_borrow_statistics(int &total_borrow, int &total_return) const;//khoi tao total = 0 truoc khi goi ham
    int total_transaction_by_date(int day, int month, int year);
    int calculate_total_revenue();
    int calculate_revenue_by_month(int month, int year);
    int calculate_revenue_by_day(int day, int month, int year);
    int calculate_revenue_by_year(int year);

    void display(){
        books.display();
        cout << books.get_size();
        customers.display();
        cout << customers.get_size();
        employees.display();
        cout << employees.get_size();
    }

    // stack<Transaction> search_transaction(const string &id);

};

#endif
