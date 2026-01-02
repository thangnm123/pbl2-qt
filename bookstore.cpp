#include "bookstore.h"

#define COST_PERSENT 0.1
#include <QDebug>

// BookStore::BookStore(const string &file_customer_input ,
//                      const string &file_employee_input ,
//                      const string &file_book_input,
//                      const stack<Transaction> &init_transaction):transaction(init_transaction){
//     read_customer_from_file(file_customer_input);
//     read_employee_from_file(file_employee_input);
//     read_book_from_file(file_book_input);
// }

BookStore::BookStore(){
    transaction = stack<Transaction>();
    read_customer_from_file(FILE_CUSTOMER_INPUT);
    read_employee_from_file(FILE_EMPLOYEE_INPUT);
    read_book_from_file(FILE_BOOK_INPUT);
    read_borrow_from_file(FILE_BORROW_INPUT);
    read_transaction_from_file(FILE_TRANSACTION_INPUT);
}
BookStore::~BookStore(){
    save_to_file(FILE_CUSTOMER_OUTPUT,FILE_EMPLOYEE_OUTPUT,FILE_BOOK_OUTPUT,FILE_BORROW_OUTPUT,FILE_TRANSACTION_OUTPUT);
}
void BookStore::save_to_file(const string &file_customer_output,
                             const string &file_employee_output,
                             const string &file_book_output,
                             const string &file_borrow_output,
                             const string &file_transaction_output){

    write_customer_to_file(file_customer_output,file_borrow_output);
    write_emplyee_to_file(file_employee_output);
    write_book_to_file(file_book_output);
    write_transaction_to_file(file_transaction_output);

}
void BookStore::save_to_file_2(){
    qDebug() << "### START: save_to_file() is called by aboutToQuit ###"; // Dòng này sẽ cho biết hàm có được gọi không
    write_customer_to_file("customers.txt","borrows.txt");
    write_emplyee_to_file("employees.txt");
    write_book_to_file("books.txt");
    write_transaction_to_file("transactions.txt");
}


void BookStore::read_book_from_file(const string &file_book_input){
    // fstream file("data/" + file_book_input);
    // if(!file.is_open()){
    //     return;
    // }
    fstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_book_input);
    if(!file.is_open()) return;

    string line;
    string fields[7];
    int count = 0;
    while(getline(file,line)){
        stringstream ss(line);
        while(getline(ss,fields[count],'|') && count < 7){
            count++;
        }
        if(count != 7){
            continue;
        }
        string id = fields[0];
        string title = fields[1];
        string author_name = fields[2];
        string NXB = fields[3];
        int price = stoi(fields[4]);
        int so_luong = stoi(fields[5]);
        string nam_XB = fields[6];
        Book book(id,title,author_name,NXB,price,so_luong,parse_date(nam_XB));
        count = 0;
        // books.insert(id,book);
        books.insert(book);

    }
    file.close();
}
void BookStore::read_employee_from_file(const string &file_employee_input){
    // fstream file("data/" + file_employee_input);
    // if(!file.is_open()){
    //     return;
    // }

    fstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_employee_input);
    if(!file.is_open()) return;
    string line;
    string fields[11];
    int count = 0;
    while(getline(file,line)){
        stringstream ss(line);
        while(getline(ss,fields[count],'|') && count < 10){
            count++;
        }
        if(count != 10){
            continue;
        }
        string id = fields[0];
        string name = fields[1];
        int age = stoi(fields[2]);
        string birth_day = fields[3];
        string gender = fields[4];
        string address = fields[5];
        string phone_number = fields[6];
        string shift_start = fields[7];
        string shift_end = fields[8];
        //qt//
        string username = fields[9];
        string password = fields[10];
        //qt//
        string shift = shift_start + "-" + shift_end;
        Employee employee(name,age,parse_date(birth_day),gender,parse_address(address),phone_number,id,shift,username,password);
        count = 0;
        // employees.insert(id,employee);
        employees.insert(employee);

    }
    file.close();
}
void BookStore::read_customer_from_file(const string &file_customer_input){
    // fstream file("data/" + file_customer_input);
    // if(!file.is_open()){
    //     return;
    // }
    fstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_customer_input);
    if(!file.is_open()) return;

    string line;
    string fields[7];
    int count = 0;
    while(getline(file,line)){
        stringstream ss(line);
        while(getline(ss,fields[count],'|') && count < 7){
            count++;
        }
        if(count != 7){
            continue;
        }
        string id = fields[0];
        string name = fields[1];
        int age = stoi(fields[2]);
        string birth_day = fields[3];
        string gender = fields[4];
        string address = fields[5];
        string phone_number = fields[6];
        Customer customer(name,age,parse_date(birth_day),gender,parse_address(address),phone_number,id);
        count = 0;
        // customers.insert(id,customer);
        customers.insert(customer);

    }
    file.close();
}
void BookStore::read_borrow_from_file(const string &file_borrow_input){
    fstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_borrow_input);
    if(!file.is_open()) return;
    string line;
    string fields[8];
    int count = 0;
    while(getline(file,line)){
        stringstream ss(line);
        while(getline(ss,fields[count],'|') && count < 8){
            count++;
        }
        if(count != 8) continue;
        string id = fields[0];
        string customer_id = fields[1];
        string book_id = fields[2];
        int book_price = stoi(fields[3]);
        int book_quantity = stoi(fields[4]);
        int status = stoi(fields[5]);
        Time time = parse_time(fields[7]);
        Date date = parse_date(fields[6]);
        Transaction borrow(id,customer_id,book_id,book_price,book_quantity,status,time,date);
        Customer *find_customer = search_by_id_customer(customer_id);
        if(find_customer){
            find_customer->add_borrow(borrow);
        }
        count = 0;
    }
    file.close();
}
void BookStore::read_transaction_from_file(const string &file_transaction_input){
    fstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_transaction_input);
    if(!file.is_open()) return;
    string line;
    string fields[8];
    int count = 0;
    while(getline(file,line)){
        stringstream ss(line);
        while(getline(ss,fields[count],'|') && count < 8){
            count++;
        }
        if(count != 8) continue;
        string id = fields[0];
        string customer_id = fields[1];
        string book_id = fields[2];
        int book_price = stoi(fields[3]);
        int book_quantity = stoi(fields[4]);
        int status = stoi(fields[5]);
        Time time = parse_time(fields[7]);
        Date date = parse_date(fields[6]);
        Transaction transaction_temp(id,customer_id,book_id,book_price,book_quantity,status,time,date);
        Customer *find_customer = search_by_id_customer(customer_id);
        if(find_customer){
            find_customer->add_history(transaction_temp);
            this->transaction.push(transaction_temp);
        }
        count = 0;
    }
    file.close();
}

void BookStore::write_transaction_to_file(const string &file_transaction_output){
    ofstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_transaction_output, ios::trunc);
    if(!file.is_open()) return;
    stack<Transaction> temp;

    while(!transaction.empty()){//convert
        temp.push(transaction.top());
        transaction.pop();
    }

    while(!temp.empty()){
        Transaction current = temp.top();
        int status;
        if(current.get_status() == "Mua") status = 0;
        else if(current.get_status() == "Muon") status = 1;
        else status = 2;
        file << current.get_id() << '|'
             << current.get_customer_id() << '|'
             << current.get_book_id() << '|'
             << current.get_book_price() << '|'
             << current.get_book_quantity() << '|'
             << status << '|'
             << current.get_date().tostring() << '|'
             << current.get_time().tostring() << '\n';
        temp.pop();
    }
    file.close();
}
void BookStore::write_customer_to_file_helper(Node<Customer> *root,ofstream &file_customer_output,ofstream &file_borrow_output){
    if(!root) return;
    write_customer_to_file_helper(root->left,file_customer_output,file_borrow_output);
    file_customer_output << root->value.get_id() << '|'
                         << root->value.get_name() << '|'
                         << root->value.get_age() << '|'
                         << root->value.get_birth_day().tostring() << '|'
                         << root->value.get_gender() << '|'
                         << root->value.get_address().tostring() << '|'
                         << root->value.get_phone_number() << '\n';
    stack<Transaction> current = root->value.get_borrow();
    int status = 1;
    while(!current.empty()){
        Transaction temp = current.top();
        file_borrow_output << temp.get_id() << '|'
                           << temp.get_customer_id() << '|'
                           << temp.get_book_id() << '|'
                           << temp.get_book_price() << '|'
                           << temp.get_book_quantity() << '|'
                           << status << '|'
                           << temp.get_date().tostring() << '|'
                           << temp.get_time().tostring() << '\n';
        current.pop();
    }
    write_customer_to_file_helper(root->right,file_customer_output,file_borrow_output);
}
void BookStore::write_customer_to_file(const string &file_customer_output,const string &file_borrow_output){
    ofstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_customer_output, ios::trunc);
    ofstream file_2("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_borrow_output,ios::trunc);
    if(!file.is_open()) return;
    for(int i = 0 ; i < TABLE_SIZE; i++){
        write_customer_to_file_helper(customers[i].get_root(),file,file_2);
    }
    file.close();
}
void BookStore::write_employee_to_file_helper(Node<Employee> *root,ofstream &file_employee_output){
    if(!root) return;
    write_employee_to_file_helper(root->left,file_employee_output);
    stringstream ss(root->value.get_shift());
    string start_shift;
    string end_shift;
    getline(ss,start_shift,'-');
    getline(ss,end_shift);
    file_employee_output << root->value.get_id() << '|'
                         << root->value.get_name() << '|'
                         << root->value.get_age() << '|'
                         << root->value.get_birth_day().tostring() << '|'
                         << root->value.get_gender() << '|'
                         << root->value.get_address().tostring() << '|'
                         << root->value.get_phone_number() << '|'
                         << start_shift << '|'
                         << end_shift << '|'
                         //qt//
                         << root->value.get_username() << '|'
                         << root->value.get_password() << '\n';
                         //qt//
    write_employee_to_file_helper(root->right,file_employee_output);
}
void BookStore::write_emplyee_to_file(const string &file_employee_output){
    ofstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_employee_output, ios::trunc);
    if(!file.is_open()) return;
    for(int i = 0 ; i < TABLE_SIZE; i++){
        write_employee_to_file_helper(employees[i].get_root(),file);
    }
    file.close();
}
void BookStore::write_book_to_file_helper(Node<Book> *root,ofstream &file_book_output){
    if(!root) return;
    write_book_to_file_helper(root->left,file_book_output);
    file_book_output << root->value.get_id() << '|'
                     << root->value.get_name() << '|'
                     << root->value.get_author_name() << '|'
                     << root->value.get_NXB() << '|'
                     << root->value.get_price() << '|'
                     << root->value.get_quantity() << '|'
                     << root->value.get_nam_XB().tostring() << '\n';
    write_book_to_file_helper(root->right,file_book_output);
}
void BookStore::write_book_to_file(const string &file_book_output){
    ofstream file("/Users/nguyenthitrucquynh/PBL2_1/data/" + file_book_output, ios::trunc);
    if(!file.is_open()) return;
    for(int i = 0 ; i < TABLE_SIZE; i++){
        write_book_to_file_helper(books[i].get_root(),file);
    }
    file.close();
}

void BookStore::add_transaction(const Transaction &new_item){
    transaction.push(new_item);
}

const HashTableBST<Book> &BookStore::get_books_table()const{
    return books;
}
const HashTableBST<Customer> &BookStore::get_customers_table()const{
    return customers;
}
const HashTableBST<Employee> &BookStore::get_employees_table()const{
    return employees;
}
template <class T>
bool BookStore::add_helper(const T &new_item, HashTableBST<T> &table){
    T *check = table.search_by_id(new_item.get_id());
    if(check){
        return false;
    }
    // table.insert(new_item.get_id(), new_item);
    table.insert(new_item);

    return true;
}

bool BookStore::add_book(const Book &new_book){
    return add_helper(new_book,books);
}
bool BookStore::add_customer(const Customer &new_customer){
    return add_helper(new_customer,customers);
}
bool BookStore::add_employee(const Employee &new_employee){
    return add_helper(new_employee,employees);
}
template <class T>
bool BookStore::remove_helper(const string &id, HashTableBST<T> &table){
    T *check = table.search_by_id(id);
    if(check){
        table.remove(id);
        return true;
    }
    return false;
}

bool BookStore::remove_book(const string &id){
    return remove_helper(id, books);
}
bool BookStore::remove_customer(const string &id){
    return remove_helper(id, customers);
}
bool BookStore::remove_employee(const string &id){
    return remove_helper(id, employees);
}

template <class T>
T *BookStore::search_by_id_helper(const string &id, HashTableBST<T> &table){
    T *find = nullptr;
    find = table.search_by_id(id);
    return find;
}
Book *BookStore::search_by_id_book(const string &id){
    return search_by_id_helper(id, books);
}

Customer *BookStore::search_by_id_customer(const string &id){
    return search_by_id_helper(id, customers);
}
Employee *BookStore::search_by_id_employee(const string &id){
    return search_by_id_helper(id, employees);
}
template <class T>
T *BookStore::search_by_phone_number_helper(const string &phone_number,HashTableBST<T> &table){
    T *find = nullptr;
    find = table.search_by_phone_number(phone_number);
    return find;
}
Customer *BookStore::search_by_phone_number_customer(const string &phone_number){
    return search_by_phone_number_helper(phone_number,customers);
}
Employee *BookStore::search_by_phone_number_employee(const string &phone_number){
    return search_by_phone_number_helper(phone_number,employees);
}
template <class T>
stack<T*> BookStore::search_by_name_helper(const string &keyword, HashTableBST<T> &table){
    stack<T*> find;
    find = table.search_by_name(keyword);
    return find;
}
stack<Book*> BookStore::search_by_name_book(const string &keyword){
    return search_by_name_helper(keyword , books);
}
stack<Customer*> BookStore::search_by_name_customer(const string &keyword){
    return search_by_name_helper(keyword, customers);
}
stack<Employee*> BookStore::search_by_name_employee(const string &keyword){
    return search_by_name_helper(keyword, employees);
}
bool BookStore::buy_book(string id,const string &customer_id, const string &book_id, int quantity){
    Customer *find_cus = search_by_id_customer(customer_id);
    Book *find_book = search_by_id_book(book_id);
    if(!find_cus) return false;
    if(!find_book) return false;
    if(quantity > find_book->get_quantity()) return false;
    find_book->set_quantity(find_book->get_quantity() - quantity);
    Transaction buy;
    buy.set_id(id);
    buy.set_customer_id(customer_id);
    buy.set_book_id(book_id);
    buy.set_status(0);
    buy.set_book_price(find_book->get_price());
    buy.set_time(parse_time(get_current_time()));
    buy.set_date(parse_date(get_current_date()));
    buy.set_book_quantity(quantity);
    find_cus->add_cart(buy);
    return true;
}
bool BookStore::borrow_book(string id,const string &customer_id, const string &book_id, int quantity){
    Customer *find_cus = search_by_id_customer(customer_id);
    Book *find_book = search_by_id_book(book_id);
    if(!find_cus) return false;
    if(!find_book) return false;
    if(quantity > find_book->get_quantity()) return false;
    find_book->set_quantity(find_book->get_quantity() - quantity);
    Transaction borrow;
    borrow.set_id(id);
    borrow.set_customer_id(customer_id);
    borrow.set_book_id(book_id);
    borrow.set_status(1);
    // borrow.set_book_price(find_book->get_price());
    borrow.set_book_price(find_book->get_price()*COST_PERSENT);

    borrow.set_time(parse_time(get_current_time()));
    borrow.set_date(parse_date(get_current_date()));
    borrow.set_book_quantity(quantity);
    // find_cus->add_borrow(borrow);
    // find_cus->add_history(borrow);
    // transaction.push(borrow);
    find_cus->add_cart(borrow);

    return true;
}
int BookStore::calculate_total(const string &customer_id){
    int total = 0;
    Customer *find_customer = search_by_id_customer(customer_id);
    if(!find_customer) return 0;
    stack<Transaction> present_cart = find_customer->get_cart();
    while(!present_cart.empty()){
        total += present_cart.top().get_book_price()*present_cart.top().get_book_quantity();
        find_customer->add_history(present_cart.top());
        if(present_cart.top().get_status() == "Muon"){//
            find_customer->add_borrow(present_cart.top());
        }
        // else if(present_cart.top().get_status()=="Mua"){
        //     find_customer->add_history(present_cart.top());

        // }
        transaction.push(present_cart.top());
        present_cart.pop();
    }
    find_customer->clear_cart();
    return total;
}
int BookStore::return_book(string id,const string &customer_id,const string &book_id,int quantity){
    if(quantity <= 0) return -1;
    int total_money = 0;
    Customer *find_cus = search_by_id_customer(customer_id);
    Book *find_book = search_by_id_book(book_id);
    int total = find_cus->return_book(book_id,quantity);
    if(total != -1){
        Transaction present;
        present.set_id(id);
        present.set_customer_id(customer_id);
        present.set_book_id(book_id);
        present.set_status(3);
        present.set_book_price(find_book->get_price());
        present.set_time(parse_time(get_current_time()));
        present.set_date(parse_date(get_current_date()));
        present.set_book_quantity(quantity);
        transaction.push(present);
        find_cus->add_history(present);
        return total;
    }
    return -1;
}
// bool BookStore::show_transaction_customer(const string &customer_id){
//     Customer *find = search_by_id_customer(customer_id);
//     if(!find) return false;
//     stack<Transaction> temp = find->get_history();
//     while (!temp.empty()){
//         cout << temp.top().get_id() << "|"
//              << search_by_id_customer(temp.top().get_customer_id())->get_name() << "|"
//              << search_by_id_book(temp.top().get_book_id())->get_name() << "|"
//              << temp.top().get_book_quantity() << "|"
//              << temp.top().get_book_price()*temp.top().get_book_quantity() << "|"
//              << temp.top().get_status() << "|"
//              << temp.top().get_date().tostring() << "|"
//              << temp.top().get_time().tostring() << endl;
//         temp.pop();
//     }
//     return true;
// }
bool BookStore::show_history_customer(const string &customer_id){
    Customer *find = search_by_id_customer(customer_id);
    if(!find) return false;
    stack<Transaction> temp = find->get_history();
    while (!temp.empty()){
        cout << temp.top().get_id() << "|"
             << search_by_id_customer(temp.top().get_customer_id())->get_name() << "|"
             << search_by_id_book(temp.top().get_book_id())->get_name() << "|"
             << temp.top().get_book_quantity() << "|"
             << temp.top().get_book_price()*temp.top().get_book_quantity() << "|"
             << temp.top().get_status() << "|"
             << temp.top().get_date().tostring() << "|"
             << temp.top().get_time().tostring() << endl;
        temp.pop();
    }
    return true;
}
bool BookStore::show_borrow_customer(const string &customer_id){
    Customer *find = search_by_id_customer(customer_id);
    if(!find) return false;
    stack<Transaction> temp = find->get_borrow();
    while (!temp.empty()){
        cout << temp.top().get_id() << "|"
             << search_by_id_customer(temp.top().get_customer_id())->get_name() << "|"
             << search_by_id_book(temp.top().get_book_id())->get_name() << "|"
             << temp.top().get_book_quantity() << "|"
             << temp.top().get_book_price()*temp.top().get_book_quantity() << "|"
             << temp.top().get_status() << "|"
             << temp.top().get_date().tostring() << "|"
             << temp.top().get_time().tostring() << "|"
             << add_10day(temp.top().get_date()).tostring() << "|"
             << temp.top().get_time().tostring() << endl;
        temp.pop();
    }
    return true;
}
bool BookStore::show_transaction_all(){
    stack<Transaction> temp = transaction;
    if(temp.empty()) return false;
    while (!temp.empty()){
        cout << temp.top().get_id() << "|"
             << search_by_id_customer(temp.top().get_customer_id())->get_name() << "|"
             << search_by_id_book(temp.top().get_book_id())->get_name() << "|"
             << temp.top().get_book_quantity() << "|"
             << temp.top().get_book_price()*temp.top().get_book_quantity() << "|"
             << temp.top().get_status() << "|"
             << temp.top().get_date().tostring() << "|"
             << temp.top().get_time().tostring() << "|"//
             << add_10day(temp.top().get_date()).tostring() << "|"//
             << temp.top().get_time().tostring() << endl;

        temp.pop();
    }
    return true;
}
BST<Book> BookStore::sort_by_id_book(){
    return books.sort_by_id();
}
BST<Customer> BookStore::sort_by_id_customer(){
    return customers.sort_by_id();
}
BST<Employee> BookStore::sort_by_id_employee(){
    return employees.sort_by_id();
}
BST<Book> BookStore::sort_by_name_book(){
    return books.sort_by_name();
}
BST<Customer> BookStore::sort_by_name_customer(){
    return customers.sort_by_name();
}
BST<Employee> BookStore::sort_by_name_employee(){
    return employees.sort_by_name();
}
// BST<Book> BookStore::sort_by_id_book(bool ASC){
//     return books.sort_by_id(ASC);
// }
// BST<Customer> BookStore::sort_by_id_customer(bool ASC){
//     return customers.sort_by_id(ASC);
// }
// BST<Employee> BookStore::sort_by_id_employee(bool ASC){
//     return employees.sort_by_id(ASC);
// }
// BST<Book> BookStore::sort_by_name_book(bool ASC){
//     return books.sort_by_name(ASC);
// }
// BST<Customer> BookStore::sort_by_name_customer(bool ASC){
//     return customers.sort_by_name(ASC);
// }
// BST<Employee> BookStore::sort_by_name_employee(bool ASC){
//     return employees.sort_by_name(ASC);
// }

// stack<Transaction> BookStore::search_transaction(const string &id){
stack<Transaction> BookStore::search_transaction_by_id(const string &id){
    stack<Transaction> temp = transaction;
    stack<Transaction> res;
    while(!temp.empty()){
        if(temp.top().get_id() == id){
            res.push(temp.top());
        }
        temp.pop();
    }
    return res;
}
stack<Transaction> BookStore::search_transaction_by_name(const string &name){
       stack<Transaction> temp = transaction;
       stack<Transaction> res;
       while(!temp.empty()){
           Transaction current_transaction = temp.top();
           Customer *customer = search_by_id_customer(current_transaction.get_customer_id());
           if(customer){
               string customer_name = customer->get_name();
               if(customer_name.find(name) != string::npos
                   || customer_name.find(fixcharacter(name)) != string::npos){
                   res.push(current_transaction);
               }
           }
           temp.pop();
       }
       return res;
   }
   void BookStore::list_book_low_quantity_helper(Node<Book> *root,stack<Book> &res){
       if(!root) return;
       list_book_low_quantity_helper(root->left,res);
       if(root->value.get_quantity() <= 10){
           res.push(root->value);
       }
       list_book_low_quantity_helper(root->right,res);
   }
   stack<Book> BookStore::list_book_low_quantity(){
       stack<Book> res;
       for(int i = 0 ; i < TABLE_SIZE; i++){
           list_book_low_quantity_helper(books[i].get_root(),res);
       }
       return res;
   }
   void BookStore::top_selling_books(stack<Book*> &res ,stack<int> &quantity){
       const int size = books.get_size();
       string book_id_list[size];
       int book_quantity_list[size];
       int count = 0;
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           temp.pop();
           if(current.get_status() != "Mua") continue;

           string id = current.get_book_id();
           int qty = current.get_book_quantity();

           bool find = false;
           for(int i = 0 ; i < count ; i++){
               if(book_id_list[i] == id){
                   book_quantity_list[i] += qty;
                   find = true;
                   break;
               }
           }
           if(!find){
               book_id_list[count] = id;
               book_quantity_list[count] = qty;
               count++;
           }
           for(int i = 0 ; i < count - 1; i++){
               int max = i;
               for(int j = i + 1 ; j < count ; j++){
                   if(book_quantity_list[max] < book_quantity_list[j]){
                       max = j;
                   }
               }
               if(max != i){
                   swap(book_id_list[i],book_id_list[max]);
                   swap(book_quantity_list[i],book_quantity_list[max]);
               }
           }
       }
       for(int i = count - 1 ; i >= 0  ; i--){
           res.push(search_by_id_book(book_id_list[i]));
           quantity.push(book_quantity_list[i]);
       }
   }
   void BookStore::top_customers(stack<Customer*> &res ,stack<int> &revenue){
       int size = customers.get_size();
       string customer_id_list[size];
       int customer_revenue_list[size];
       int count = 0;
       stack<Transaction> temp = transaction;

       while(!temp.empty()){
           Transaction current = temp.top();
           temp.pop();
           if(current.get_status() == "Da Tra") continue;
           bool find = false;

           string id = current.get_customer_id();
           int revenue = current.get_book_price() * current.get_book_quantity();

           for(int i = 0 ; i < count ; i++){
               if(customer_id_list[i] == id){
                   customer_revenue_list[i] += revenue;
                   find = true;
                   break;
               }
           }

           if(!find){
               customer_id_list[count] = id;
               customer_revenue_list[count] = revenue;
               count++;
           }

           for(int i = 0 ; i < count - 1 ; i++){
               int max = i;
               for(int j = i + 1; j < count; j++){
                   if(customer_revenue_list[max] < customer_revenue_list[j]){
                       max = j;
                   }
               }
               if(max != i){
                   swap(customer_id_list[i],customer_id_list[max]);
                   swap(customer_revenue_list[i],customer_revenue_list[max]);
               }
           }
       }
       for(int i = count - 1; i >= 0 ; i--){
           res.push(search_by_id_customer(customer_id_list[i]));
           revenue.push(customer_revenue_list[i]);
       }
   }
   void BookStore::show_borrow_statistics(int &total_borrow, int &total_return) const{
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           if(current.get_status() == "Muon"){
               total_borrow += current.get_book_quantity();
           }
           else if(current.get_status() == "Da Tra"){
               total_return += current.get_book_quantity();
           }
           temp.pop();
       }
   }
   int BookStore::total_transaction_by_date(int day, int month, int year){
       stack<Transaction> temp = transaction;
       int total = 0;
       string id = "null";
       while(!temp.empty()){
           Date current (day,month,year);
           Date in_transaction = temp.top().get_date();
           if( in_transaction.day == current.day
               && in_transaction.month == current.month
               && in_transaction.year == current.year){

               if(temp.top().get_id() != id){
                   total+=(temp.top().get_book_price()*temp.top().get_book_quantity());
               }
           }
           else{
               break;
           }
           temp.pop();
       }
       return total;
   }
   int BookStore::calculate_total_revenue(){
       int total = 0;
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           total += current.get_book_price() * current.get_book_quantity();
           temp.pop();
       }
       return total;
   }
   int BookStore::calculate_revenue_by_month(int month, int year){
       int total = 0;
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           if(current.get_date().month == month && current.get_date().year == year){
               total += current.get_book_price() * current.get_book_quantity();
           }
           temp.pop();
       }
       return total;
   }
   int BookStore::calculate_revenue_by_day(int day, int month, int year){
       int total = 0;
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           if(current.get_date().day == day && current.get_date().month == month && current.get_date().year == year){
               total += current.get_book_price() * current.get_book_quantity();
           }
           temp.pop();
       }
       return total;
   }
   int BookStore::calculate_revenue_by_year(int year){
       int total = 0;
       stack<Transaction> temp = transaction;
       while(!temp.empty()){
           Transaction current = temp.top();
           if(current.get_date().year == year){
               total += current.get_book_price() * current.get_book_quantity();
           }
           temp.pop();
       }
       return total;
   }
