#ifndef BOOK_SHOW_H
#define BOOK_SHOW_H

#include <QDialog>
#include "bookstore.h"
#include<QDate>
#include<QMessageBox>
namespace Ui {
class book_show;
}

class book_show : public QDialog
{
    Q_OBJECT

public:
    explicit book_show(BookStore *store,QWidget *parent = nullptr);
    ~book_show();
    void setBook_showInfo( Book b);
    void set_bookshow_id(string a){
        this->book_id=a;
    }
    string get_bookshow_id(){
        return this->book_id;
    }
    void setReadOnlyMode(bool read_only);

    void Set_hide_or_show(bool check);

signals:
    void book_show_changed(/*string a,Book b*/);
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::book_show *ui;
    bool isEdited = false;
    string book_id;
    BookStore *store;
    bool read_only=false;
    bool nhap_hang;
};

#endif // BOOK_SHOW_H
