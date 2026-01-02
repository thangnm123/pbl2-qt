

#include "book_dialog.h"
#include "ui_book_dialog.h"
// #include"book_add.h"
// #include"book_remove.h"
#include <QDate>
// #include "bookstore.h"
#include"bookbox.h"
#include <QVBoxLayout>
#include"dsa.h"
#include <QComboBox>
#include<QMessageBox>
#include <QCloseEvent>
// #include "book_manager.h"
#define TABLE_SIZE 10
book_dialog::book_dialog(BookStore *s,string position,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::book_dialog)
    ,store(s)
    ,position(position)
{
    ui->setupUi(this);
    display_qt(true);

}

book_dialog::~book_dialog()
{
    delete ui;
}
void book_dialog::bst_display_qt(Node<Book> *bucket, QVBoxLayout *layout,bool ASC) {

    if (bucket == nullptr) return;
    // duyệt trái
    if (ASC){
    bst_display_qt(bucket->left, layout,ASC);

    // tạo widget mới và thêm vào layout
    bookbox *box = new bookbox(this->store,bucket->value,this->position,this);
    layout->addWidget(box);
    connect(box, &bookbox::book_remove, this, [=](/*QString Book_ID*/) {
        layout->removeWidget(box); // Gỡ khỏi layout
        box->setParent(nullptr);   //  Cắt liên kết với scrollArea
        // delete box;
        box->deleteLater();
    });
    connect(box, &bookbox::book_show_changed, this, [=](){
        clearScrollArea();
        display_qt(ASC);
            });

    // duyệt phải
    bst_display_qt(bucket->right, layout,ASC);
    }
    else{
    bst_display_qt(bucket->right, layout,ASC);

        bookbox *box = new bookbox(this->store,bucket->value,this->position,this);
        layout->addWidget(box);
        connect(box, &bookbox::book_remove, this, [=]() {
            layout->removeWidget(box); // Gỡ khỏi layout
            box->setParent(nullptr);   // Cắt liên kết với scrollArea
            // delete box;
            box->deleteLater();
        });
        connect(box, &bookbox::book_show_changed, this, [=](){
            clearScrollArea();
            display_qt(ASC);
        });
    bst_display_qt(bucket->left, layout,ASC);

    }

}


void book_dialog::display_qt(bool ASC){
    QVBoxLayout *layout=ui->verticalLayout_area_scroll;
    for(int i = 0 ; i < TABLE_SIZE; i++){
        if(this->store->books.table[i].root == nullptr) cout << "empty" << endl;
        else{
            bst_display_qt(this->store->books.table[i].root,layout,ASC);
        }
    }
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}

void book_dialog::clearScrollArea()
{
    // Lấy layout chứa các bookbox
    QVBoxLayout *layout = ui->verticalLayout_area_scroll;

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
void book_dialog::search_book(string a,QVBoxLayout *layout){
    clearScrollArea();
    QString selected = ui->comboBox_search->currentText();
    QString text = ui->lineEdit_search->text();

    if(selected=="Title"){
        stack temp=this->store->search_by_name_book(text.toStdString());
        while(!temp.empty()){
            Book temp_book=*temp.top();
            bookbox *box = new bookbox(this->store,temp_book,this->position,this);
            layout->addWidget(box);
            connect(box, &bookbox::book_remove, this, [=]() {
                layout->removeWidget(box); //  Gỡ khỏi layout
                box->setParent(nullptr);   // Cắt liên kết với scrollArea
                delete box;
            });
            connect(box, &bookbox::book_show_changed, this,
                    [=](){
                clearScrollArea();
                display_qt(true);
                    });
            temp.pop();
        }
    }
    else if(selected=="ID"){
        int len = text.toStdString().length();
        for(int i = 0 ; i < len ; i++){
            if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') return ;
        }
        Book *temp_book=this->store->search_by_id_book(text.toStdString());
        if(temp_book==nullptr){

            return ;
        }
        bookbox *box = new bookbox(this->store,*temp_book,this->position,this);
        layout->addWidget(box);
        connect(box, &bookbox::book_remove, this, [=](/*QString Book_ID*/) {
            layout->removeWidget(box); // Gỡ khỏi layout
            box->setParent(nullptr);   // Cắt liên kết với scrollArea
            delete box;
        });
        connect(box, &bookbox::book_show_changed, this,
                [=](){
            clearScrollArea();
            display_qt(true);
                });

    }
    layout->addStretch();

}
void book_dialog::add_book(string a,Book b,QVBoxLayout *layout){
    Book* temp=this->store->search_by_id_book(a);
    if(temp==NULL){
        this->store->add_book(b);
        clearScrollArea();
        display_qt(true);
    }
    else {
        QMessageBox::critical(this,"Erorr","id sach da co,vui long nhap lai");
    }
}


void book_dialog::on_pushButton_clicked()
{
    if(ui->lineEdit_search->text()==""){
        clearScrollArea();
        display_qt(true);
        return;
    }

    // clearScrollArea();
    this->search_book(ui->lineEdit_search->text().toStdString(),ui->verticalLayout_area_scroll);
}


void book_dialog::on_pushButton_Add_clicked()
{
    if(this->position=="EMP"){
        QMessageBox::information(this,"Noice","Ban khong co quyen them sach");
        return;
    }
    BookAdd = new book_add(this->store);

    connect(BookAdd, &QDialog::finished, this, [=]() {
        this->show();
        BookAdd->deleteLater(); // tránh leak
    });

    connect(BookAdd, &book_add::bookadd, this, [=](/*const std::string &id, const Book &book*/) {
        clearScrollArea();
        display_qt(true);
        BookAdd->close();
    });
    QApplication::setQuitOnLastWindowClosed(false);

    BookAdd->show();

}
void book_dialog::on_pushButton_2_clicked()
{
    if(ui->comboBox_search->currentText()=="Title"){
        clearScrollArea();
        bst_display_qt(this->store->sort_by_name_book().get_root(),ui->verticalLayout_area_scroll,this->sort_bool);

    }
    else {
        clearScrollArea();
        bst_display_qt(this->store->sort_by_id_book().get_root(),ui->verticalLayout_area_scroll,this->sort_bool);
    }
    sort_bool=!sort_bool;
}
void book_dialog::Reload_Book_Dialog(){
    ui->lineEdit_search->setText("");
    ui->pushButton->click();
}
