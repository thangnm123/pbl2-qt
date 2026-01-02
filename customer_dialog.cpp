#include "customer_dialog.h"
#include "ui_customer_dialog.h"

customer_dialog::customer_dialog(BookStore *store,string position,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::customer_dialog)
    ,store(store)
    , position(position)
{
    ui->setupUi(this);
    // ui->comboBox_search->addItem("Title");
    // ui->comboBox_search->addItem("ID");
    QVBoxLayout *layout = ui->verticalLayout_area_scroll_customer;// ten cua layout cua area scroll de no in ra cai layout no
    display_qt(layout,true);
}

customer_dialog::~customer_dialog()
{
    delete ui;
}
void customer_dialog::bst_display_qt(Node<Customer> *bucket, QVBoxLayout *layout,bool ASC) {

    if (bucket == nullptr) return;
    // qDebug() << "Displaying node:" << QString::fromStdString(bucket->key);
    if(ASC){
    // duyệt trái
    bst_display_qt(bucket->left, layout,ASC);

    // tạo widget mới và thêm vào layout
    customerbox *box = new customerbox(this->store,bucket->value,position,this);
    // box->setBookInfo(bucket->value);
    layout->addWidget(box);
    connect(box, &customerbox::customer_remove, this, [=](/*QString Book_ID*/) {

        // this->reset_bookList( layout, Book_ID);
        layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
        box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
        // delete box;
        box->deleteLater();
    });
    connect(box, &customerbox::customer_show_changed, this, [=](){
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
        customerbox *box = new customerbox(this->store,bucket->value,position,this);
        // box->setBookInfo(bucket->value);
        layout->addWidget(box);
        connect(box, &customerbox::customer_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            // delete box;
            box->deleteLater();
        });
        connect(box, &customerbox::customer_show_changed, this, [=](){
            // this->updateBookInBST( layout, id, b);
            clearScrollArea();
            display_qt(layout,ASC);
        });
    bst_display_qt(bucket->left, layout,ASC);

    }
}


void customer_dialog::display_qt(/*HashTableBST<Book> &h,*/QVBoxLayout *layout,bool ASC){
    for(int i = 0 ; i < TABLE_SIZE; i++){
        if(/*this->book_list.*/this->store->customers.table[i].root == nullptr) cout << "empty" << endl;
        else{
            bst_display_qt(/*this->book_list.*/this->store->customers.table[i].root,layout,ASC);
        }
    }
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}
void customer_dialog::clearScrollArea()
{
    // Lấy layout chứa các bookbox
    QVBoxLayout *layout = ui->verticalLayout_area_scroll_customer;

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

// void customer_dialog::on_pushButton_3_clicked()
// {
//     close();
// }


void customer_dialog::on_pushButton_Add_clicked()
{
    CustomerAdd = new customer_add(this->store);

    connect(CustomerAdd, &QDialog::finished, this, [=]() {
        this->show();
        CustomerAdd->deleteLater(); // tránh leak
    });

    connect(CustomerAdd, &customer_add::customeradd, this, [=](/*const std::string &id, const Book &book*/) {
        clearScrollArea();
        display_qt(ui->verticalLayout_area_scroll_customer,true);
        CustomerAdd->close();
    });
    QApplication::setQuitOnLastWindowClosed(false);

    CustomerAdd->show();
}
void customer_dialog::search_customer(string a,QVBoxLayout *layout){
    clearScrollArea();
    QString selected = ui->comboBox_search->currentText();
    QString text = ui->lineEdit_search->text();

    if(selected=="Name"){
        stack temp=/*this->book_list.*/this->store->search_by_name_customer(text.toStdString());
        while(!temp.empty()){
            Customer temp_customer=*temp.top();
            customerbox *box = new customerbox(this->store,temp_customer,position,this);
            // box->setBookInfo(temp_book);
            layout->addWidget(box);
            connect(box, &customerbox::customer_remove, this, [=](/*QString Book_ID*/) {

                // this->reset_bookList( layout, Book_ID);
                layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
                box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
                delete box;
            });
            connect(box, &customerbox::customer_show_changed, this,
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
        Customer *temp_customer=/*this->book_list.*/this->store->search_by_id_customer(text.toStdString());
        if(temp_customer==nullptr){

            return ;
        }
        customerbox *box = new customerbox(this->store,*temp_customer,position,this);
        // box->setBookInfo(*temp_book);
        layout->addWidget(box);
        connect(box, &customerbox::customer_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            delete box;
        });
        connect(box, &customerbox::customer_show_changed, this,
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
        Customer *temp_customer=this->store->search_by_phone_number_customer(text.toStdString());
        if(temp_customer==nullptr){

            return ;
        }
        customerbox *box = new customerbox(this->store,*temp_customer,position,this);
        // box->setBookInfo(*temp_book);
        layout->addWidget(box);
        connect(box, &customerbox::customer_remove, this, [=](/*QString Book_ID*/) {

            // this->reset_bookList( layout, Book_ID);
            layout->removeWidget(box); // 1️⃣ Gỡ khỏi layout
            box->setParent(nullptr);   // 2️⃣ Cắt liên kết với scrollArea
            delete box;
        });
        connect(box, &customerbox::customer_show_changed, this,
                [=](){
                    // this->updateBookInBST( layout, id, b);
                    clearScrollArea();
                    display_qt(layout,true);
                });

    }


    layout->addStretch();

}


void customer_dialog::on_pushButton_clicked()
{
    if(ui->lineEdit_search->text()==""){
        clearScrollArea();
        display_qt(ui->verticalLayout_area_scroll_customer,true);
        return;
    }

    // clearScrollArea();
    this->search_customer(ui->lineEdit_search->text().toStdString(),ui->verticalLayout_area_scroll_customer);
}


void customer_dialog::on_pushButton_2_clicked()
{
    if(ui->comboBox_search->currentText()=="Name"){
        clearScrollArea();
        bst_display_qt(this->store->sort_by_name_customer().get_root(),ui->verticalLayout_area_scroll_customer,this->sort_bool);

    }
    else if(ui->comboBox_search->currentText()=="ID") {
        clearScrollArea();
        bst_display_qt(this->store->sort_by_id_customer().get_root(),ui->verticalLayout_area_scroll_customer,this->sort_bool);
    }
    // BST<Book>  temp=this->store->sort_by_id_book(sort_bool);
    // clearScrollArea();
    // bst_display_qt(temp.get_root(),ui->verticalLayout_area_scroll);
    sort_bool=!sort_bool;
}

