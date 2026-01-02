#include "employee_dialog.h"
#include "ui_employee_dialog.h"

employee_dialog::employee_dialog(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::employee_dialog)
    ,store(store)
{
    ui->setupUi(this);
    // ui->comboBox_search->addItem("Title");
    // ui->comboBox_search->addItem("ID");
    QVBoxLayout *layout = ui->verticalLayout_area_scroll_employee;// ten cua layout cua area scroll de no in ra cai layout no
    display_qt(layout,true);
/*    this->store->remove_employee("001");
    this->store->employees.display()*/;

    // HashTableBST<Customer> temp=this->store->get_customers_table();
    // temp.display();
    // employeebox *box = new employeebox();
    // // box->setBookInfo(bucket->value);
    // ui->verticalLayout_area_scroll_employee->addWidget(box);
}

employee_dialog::~employee_dialog()
{
    delete ui;
}
void employee_dialog::bst_display_qt(Node<Employee> *bucket, QVBoxLayout *layout,bool ASC) {

    if (bucket == nullptr) return;
    // qDebug() << "Displaying node:" << QString::fromStdString(bucket->key);
    // duyệt trái
    if(ASC){
    bst_display_qt(bucket->left, layout,ASC);

    // tạo widget mới và thêm vào layout
    employeebox *box = new employeebox(this->store,bucket->value,this);
    // box->setBookInfo(bucket->value);
    layout->addWidget(box);
    connect(box, &employeebox::employee_remove, this, [=](/*QString Book_ID*/) {

        // this->reset_bookList( layout, Book_ID);
        layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
        box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
        // delete box;
        box->deleteLater();
    });
    connect(box, &employeebox::employee_show_changed, this, [=](){
        // this->updateBookInBST( layout, id, b);
        clearScrollArea();
        display_qt(layout,ASC);
    });
    // connect(box, &bookbox::book_remove, this, &book_dialog::clearScrollArea);




    // duyệt phải
    bst_display_qt(bucket->right, layout,ASC);
    }
    else {
    bst_display_qt(bucket->right, layout,ASC);
        employeebox *box = new employeebox(this->store,bucket->value,this);
        // box->setBookInfo(bucket->value);
        layout->addWidget(box);
        connect(box, &employeebox::employee_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            // delete box;
            box->deleteLater();
        });
        connect(box, &employeebox::employee_show_changed, this, [=](){
            // this->updateBookInBST( layout, id, b);
            clearScrollArea();
            display_qt(layout,ASC);
        });
    bst_display_qt(bucket->left, layout,ASC);
    }
}


void employee_dialog::display_qt(/*HashTableBST<Book> &h,*/QVBoxLayout *layout,bool ASC){
    for(int i = 0 ; i < TABLE_SIZE; i++){
        if(/*this->book_list.*/this->store->employees.table[i].root == nullptr) cout << "empty" << endl;
        else{
            bst_display_qt(/*this->book_list.*/this->store->employees.table[i].root,layout,ASC);
        }
    }
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}
void employee_dialog::clearScrollArea()
{
    // Lấy layout chứa các bookbox
    QVBoxLayout *layout = ui->verticalLayout_area_scroll_employee;

    // Xoá từng phần tử trong layout
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();  // Xoá widget (bookbox)
        }
        delete child; // Xoá item khỏi layout
    }

    // Điều chỉnh lại kích thước cho gọn
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}




void employee_dialog::on_pushButton_clicked()
{
    if(ui->lineEdit_search->text()==""){
        clearScrollArea();
        display_qt(ui->verticalLayout_area_scroll_employee,true);
        return;
    }

    // clearScrollArea();
    this->search_employee(ui->lineEdit_search->text().toStdString(),ui->verticalLayout_area_scroll_employee);
}
void employee_dialog::search_employee(string a,QVBoxLayout *layout){
    clearScrollArea();
    QString selected = ui->comboBox_search->currentText();
    QString text = ui->lineEdit_search->text();

    if(selected=="Name"){
        stack temp=/*this->book_list.*/this->store->search_by_name_employee(text.toStdString());
        while(!temp.empty()){
            Employee temp_employee=*temp.top();
            employeebox *box = new employeebox(this->store,temp_employee,this);
            // box->setBookInfo(temp_book);
            layout->addWidget(box);
            connect(box, &employeebox::employee_remove, this, [=](/*QString Book_ID*/) {

                // this->reset_bookList( layout, Book_ID);
                layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
                box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
                delete box;
            });
            connect(box, &employeebox::employee_show_changed, this,
                    [=](){
                        // this->updateBookInBST( layout, id, b);
                        clearScrollArea();
                        display_qt(layout,true);
                    });
            temp.pop();
        }
    }
    else if(selected=="ID"){
        int len = text.toStdString().length();
        for(int i = 0 ; i < len ; i++){
            if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') return ;
        }
        Employee *temp_employee=/*this->book_list.*/this->store->search_by_id_employee(text.toStdString());
        if(temp_employee==nullptr){

            return ;
        }
        employeebox *box = new employeebox(this->store,*temp_employee,this);
        // box->setBookInfo(*temp_book);
        layout->addWidget(box);
        connect(box, &employeebox::employee_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            delete box;
        });
        connect(box, &employeebox::employee_show_changed, this,
                [=](){
                    // this->updateBookInBST( layout, id, b);
                    clearScrollArea();
                    display_qt(layout,true);
                });

    }
    else if(selected=="Phone"){
        int len = text.toStdString().length();
        for(int i = 0 ; i < len ; i++){
            if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') return ;
        }
        Employee *temp_employee=this->store->search_by_phone_number_employee(text.toStdString());
        if(temp_employee==nullptr){

            return ;
        }
        employeebox *box = new employeebox(this->store,*temp_employee,this);
        // box->setBookInfo(*temp_book);
        layout->addWidget(box);
        connect(box, &employeebox::employee_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            delete box;
        });
        connect(box, &employeebox::employee_show_changed, this,
                [=](){
                    // this->updateBookInBST( layout, id, b);
                    clearScrollArea();
                    display_qt(layout,true);
                });

    }
    layout->addStretch();


}


void employee_dialog::on_pushButton_Add_clicked()
{
    EmployeeAdd = new employee_add(this->store);

    connect(EmployeeAdd, &QDialog::finished, this, [=]() {
        this->show();
        EmployeeAdd->deleteLater(); // tránh leak
    });

    connect(EmployeeAdd, &employee_add::employeeadd, this, [=](/*const std::string &id, const Book &book*/) {
        clearScrollArea();
        display_qt(ui->verticalLayout_area_scroll_employee,true);
        EmployeeAdd->close();
    });
    QApplication::setQuitOnLastWindowClosed(false);

    EmployeeAdd->show();

}


void employee_dialog::on_pushButton_2_clicked()
{
    if(ui->comboBox_search->currentText()=="Name"){
        clearScrollArea();
        bst_display_qt(this->store->sort_by_name_employee().get_root(),ui->verticalLayout_area_scroll_employee,this->sort_bool);

    }
    else if(ui->comboBox_search->currentText()=="ID") {
        clearScrollArea();
        bst_display_qt(this->store->sort_by_id_employee().get_root(),ui->verticalLayout_area_scroll_employee,this->sort_bool);
    }
    // BST<Book>  temp=this->store->sort_by_id_book(sort_bool);
    // clearScrollArea();
    // bst_display_qt(temp.get_root(),ui->verticalLayout_area_scroll);
    sort_bool=!sort_bool;
}
// void employee_dialog::on_pushButton_3_clicked()
// {
//     close();
// }




