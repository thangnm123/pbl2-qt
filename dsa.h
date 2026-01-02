#ifndef DSA_H
#define DSA_H

#include <iostream>
#include <string>
#include <stack>
#include "book.h"
#include "customer.h"
#include "../PBL2_1/employee.h"
// #include <QDir>

// #include "book_dialog.h"

#define TABLE_SIZE 10

using namespace std;

template <class T>
struct Node{
    // string key;
    T value;
    Node *left;
    Node *right;
    Node(const T &data);
}
;
template <class T>
class BST{
private:

    Node<T> *root;
    Node<T> *insert(Node<T> *node, const T &data, bool by_name );
    Node<T> *find_min(Node<T> *node);
    Node<T> *remove(Node<T> *node, const string &id);
    void display(Node<T> *node,bool ASC) const;

    void clear(Node<T> *node);
public:

    friend class book_dialog;
    friend class employee_dialog;
    friend class customer_dialog;
    friend class buy_dialog;

    BST();
    ~BST();
    void insert_id(const T &data);
    void insert_name(const T &data);
    T* search_by_id(const string &id);
    stack<T*> search_by_name(const string &keyword);
    T *search_by_phone_number(const string &phone_number);// chi dung cho Customer va Employee
    void remove(const string &id);
    Node<T> *get_root() const;

    void display(bool ASC = true) const;
    void sort_by_id_helper(Node<T> *node, BST<T> &res);
    void sort_by_name_helper(Node<T> *node,BST<T> &res);
};

template <class T>
class HashTableBST{
private:
    int size;
    BST<T> table[TABLE_SIZE];

    int hash_funcion(const string &key);
public:

    friend class book_dialog;
    friend class employee_dialog;
    friend class customer_dialog;
    friend class buy_dialog;

    void insert(const T &data);

    T *search_by_id(const string &id);
    T *search_by_phone_number(const string &phone_number);    stack<T*> search_by_name(const string &keyword);
    void remove(const string &id);
    void display() const;
    const BST<T> &operator [] (int index) const;
    int get_size() const;

    BST<T> sort_by_id();
    BST<T> sort_by_name();
};



#endif
