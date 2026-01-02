#include "dsa.h"

using namespace std;

template <class T>
// Node<T>::Node(const string &key,const T &data): key(key), value(data){
Node<T>::Node(const T &data): value(data){
    left = nullptr;
    right = nullptr;
}

template <class T>
BST<T>::BST(): root(nullptr) {
}
template <class T>
BST<T>::~BST(){
    clear(root);
    root = nullptr;
}

template <class T>
Node<T> *BST<T>::insert(Node<T> *node, const T &data,bool by_name){
    if(!node) return new Node<T>(data);
    if(by_name){
        string current_name = node->value.get_name();
        string node_name = data.get_name();
        if(find_last_name(current_name) > find_last_name(node_name)){
            node->left = insert(node->left,data,by_name);
        }
        else if(find_last_name(current_name) < find_last_name(node_name)){
            node->right = insert(node->right,data,by_name);
        }
        else {
            if(current_name > node_name){
                node->left = insert(node->left,data,by_name);
            }
            else{
                node->right = insert(node->right,data,by_name);
            }
        }
    }
    else{
        if(data.get_id() < node->value.get_id()){
            node->left = insert(node->left, data, by_name);
        }
        else if(data.get_id() > node->value.get_id()){
            node->right = insert(node->right,data, by_name);
        }
    }
    return node;
}
template <class T>
void BST<T>::insert_id(const T &data){
    root = insert(root, data,false);
}
template <class T>
void BST<T>::insert_name(const T &data){
    root = insert(root,data,true);
}
// template <class T>
// // Node<T> *BST<T>::search_by_id(Node<T> *node, const string &id){
// //     if(!node || node->key == id ) return node;
// //     if(id < node->key) return search_by_id(node->left, id);
// //     return search_by_id(node->right, id);
// // }
// Node<T> *BST<T>::search_by_id(Node<T> *node, const string &id){
//     if(!node || node->value.get_id() == id ) return node;
//     if(id < node->value.get_id()) return search_by_id(node->left, id);
//     return search_by_id(node->right, id);
// }

template <class T>
T *BST<T>::search_by_id(const string &id){
    int current_id = stoi(id);
    Node<T> *node = root;
    while(node){
        int node_id = stoi(node->value.get_id());
        if(current_id < node_id){
            node = node->left;
        }
        else if(current_id > node_id){
            node = node->right;
        }
        else{
            return &node->value;
        }
    }
    return nullptr;
}
template <>
Customer *BST<Customer>::search_by_phone_number(const string &phone_number){

    stack<Node<Customer>*> current;
    Node<Customer> *node = root;

    while(node || !current.empty()){

        while(node){
            current.push(node);
            node = node->left;
        }

        node = current.top();
        current.pop();
        if(node->value.get_phone_number() == phone_number){
            return &node->value;
        }

        node = node->right;
    }
    return nullptr;
}

template <>
Employee *BST<Employee>::search_by_phone_number(const string &phone_number){

    stack<Node<Employee>*> current;
    Node<Employee> *node = root;

    while(node || !current.empty()){

        while(node){
            current.push(node);
            node = node->left;
        }

        node = current.top();
        current.pop();
        if(node->value.get_phone_number() == phone_number){
            return &node->value;
        }

        node = node->right;
    }
    return nullptr;
}
template <class T>
stack<T*> BST<T>::search_by_name(const string &keyword){

    stack<T*> res;
    stack<Node<T>*> current;
    Node<T> *node = root;

    while(node || !current.empty()){

        while(node){
            current.push(node);
            node = node->left;
        }

        node = current.top();
        current.pop();

        if(node->value.get_name().find(keyword) != string::npos || node->value.get_name().find(fixcharacter(keyword)) != string::npos){
            res.push(&node->value);
        }

        node = node->right;
    }
    return res;
}

template <class T>
Node<T> *BST<T>::find_min(Node<T> *node){
    while(node != nullptr && node->left != nullptr){
        node = node->left;
    }
    return node;
}
template <class T>
// Node<T> *BST<T>::remove(Node<T> *node, const string &id){
//     if(!node) return nullptr;
//     if(id < node->key){
//         node->left = remove(node->left,id);
//     }
//     else if(id > node->key){
//         node->right = remove(node->right,id);
//     }
//     else{
//         if(node->left == nullptr){
//             Node<T> *temp = node->right;
//             delete node;
//             return temp;
//         }
//         else if(node->right ==nullptr){
//             Node<T> *temp = node->left;
//             delete node;
//             return temp;
//         }
//         else{
//             Node<T> *temp = find_min(node->right);
//             node->key = temp->key;
//             node->value = temp->value;
//             node->right = remove(node->right,temp->key);
//         }
//         return node;
//     }
//     return node;
// }
Node<T> *BST<T>::remove(Node<T> *node, const string &id){
    if(!node) return nullptr;
    if(id < node->value.get_id()){
        node->left = remove(node->left,id);
    }
    else if(id > node->value.get_id()){
        node->right = remove(node->right,id);
    }
    else{
        if(node->left == nullptr){
            Node<T> *temp = node->right;
            delete node;
            return temp;
        }
        else if(node->right ==nullptr){
            Node<T> *temp = node->left;
            delete node;
            return temp;
        }
        else{
            Node<T> *temp = find_min(node->right);
            node->value = temp->value;
            node->right = remove(node->right,temp->value.get_id());
        }
        return node;
    }
    return node;
}
template <class T>
void BST<T>::remove(const string &id){
    root = remove(root, id);
}
template <class T>
void BST<T>::display(Node<T> *node, bool ASC) const{
    if(!node) return;
    if(ASC){
        display(node->left,ASC);
        node->value.display();
        display(node->right,ASC);
    }
    else{
        display(node->right,ASC);
        node->value.display();
        display(node->left,ASC);
    }
}
template <class T>
void BST<T>::display(bool ASC) const{
    display(root,ASC);
}
template <class T>
void BST<T>::sort_by_id_helper(Node<T>* node, BST<T>& res) {
    if (!node) return;
    sort_by_id_helper(node->left, res);
    res.insert_id(node->value);
    sort_by_id_helper(node->right, res);
}
template <class T>
void BST<T>::sort_by_name_helper(Node<T> *node,BST<T> &res){
    if(!node) return;
    sort_by_name_helper(node->left,res);
    res.insert_name(node->value);
    sort_by_name_helper(node->right,res);
}
template <class T>
void BST<T>::clear(Node<T> *node){
    if(!node) return;
    // qDebug() << "Deleting node at:" << node << "with key:" << node->key.c_str();
    clear(node->left);
    clear(node->right);
    delete node;
}
template <class T>
Node<T> *BST<T>::get_root()const{ return root; }
template <class T>
void HashTableBST<T>::display() const{
    for(int i = 0 ; i< TABLE_SIZE ; i++){
        table[i].display();
    }
}
template <class T>
int HashTableBST<T>::hash_funcion(const string &key){
    return stoi(key)%TABLE_SIZE;
}
// template <class T>
// void HashTableBST<T>::insert(const string &key, const T &data){
//     int index = hash_funcion(key);
//     table[index].insert(key, data);
//     ++size;
// }
template <class T>
void HashTableBST<T>::insert(const T &data){
    int index = hash_funcion(data.get_id());
    // table[index].insert_id(data,true);
        table[index].insert_id(data);
    ++size;
}
template <class T>
T* HashTableBST<T>::search_by_id(const string &id){
    int index = hash_funcion(id);
    return table[index].search_by_id(id);
}
template <>
Customer *HashTableBST<Customer>::search_by_phone_number(const string &phone_number){
    Customer *res = nullptr;
    for(int i = 0; i < TABLE_SIZE ; i++){
        res = table[i].search_by_phone_number(phone_number);
        if(res){
            return res;
        }
    }
    return nullptr;
}
template <>
Employee *HashTableBST<Employee>::search_by_phone_number(const string &phone_number){
    Employee *res = nullptr;
    for(int i = 0; i < TABLE_SIZE ; i++){
        res = table[i].search_by_phone_number(phone_number);
        if(res){
            return res;
        }
    }
    return nullptr;
}
template <class T>
stack<T*> HashTableBST<T>::search_by_name(const string &keyword){
    stack<T*> res;
    for(int i = 0 ; i < TABLE_SIZE ; i++){
        stack<T*> temp;
        temp = table[i].search_by_name(keyword);
        while(!temp.empty()){
            res.push(temp.top());
            temp.pop();
        }
    }
    return res;
}
template <class T>
void HashTableBST<T>::remove(const string &id){
    int index = hash_funcion(id);
    table[index].remove(id);
    --size;
}


template <class T>
const BST<T> &HashTableBST<T>::operator[] (int index)const{
    return table[index];
}
template <class T>
BST<T> HashTableBST<T>::sort_by_id(){
    BST<T> sorted_tree;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        sorted_tree.sort_by_id_helper(table[i].get_root(), sorted_tree);
    }
    return sorted_tree;
}
template <class T>
BST<T> HashTableBST<T>::sort_by_name(){
    BST<T> sorted_tree;
    for(int i = 0 ; i < TABLE_SIZE; ++i){
        sorted_tree.sort_by_name_helper(table[i].get_root(),sorted_tree);
    }
    return sorted_tree;
}
template <class T>
int HashTableBST<T>::get_size() const{
    return size;
}
////////
// template <class T>
// Node<T>* BST<T>::copyTree(Node<T>* r) {
//     if (!r) return nullptr;
//     Node<T>* newNode = new Node<T>(r->key, r->value);
//     newNode->left  = copyTree(r->left);
//     newNode->right = copyTree(r->right);
//     return newNode;
// }

// template <class T>
// BST<T>& BST<T>::operator=(const BST<T>& other) {
//     if (this == &other) return *this;
//     clear(root);
//     root = copyTree(other.root);
//     return *this;
// }

template class BST<Customer>;
template class BST<Book>;
template class BST<Employee>;
template class HashTableBST<Customer>;
template class HashTableBST<Book>;
template class HashTableBST<Employee>;
