#ifndef BOOKBOX_H
#define BOOKBOX_H
#include<QDate>
#include <QDialog>
#include "bookstore.h"
#include "book_show.h"
#include <QString>

namespace Ui {
class bookbox;
}

class bookbox : public QDialog
{
    Q_OBJECT

public:
    explicit bookbox(BookStore *store,Book book_infor,string position,QWidget *parent = nullptr);
    ~bookbox();

    Book get_book(){
        return this->book_infor;
    }
signals:
    void book_remove();
    void book_show_changed();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void updateStatusLabelColor(int value);

private:
    Ui::bookbox *ui;
    Book book_infor;
    BookStore *store;
    string position;
};

#endif // BOOKBOX_H



// #ifndef BOOKBOX_H
// #define BOOKBOX_H

// #include <QDialog>

// namespace Ui {
// class bookbox;
// }

// class bookbox : public QDialog
// {
//     Q_OBJECT

// public:
//     explicit bookbox(QWidget *parent = nullptr);
//     ~bookbox();

// private:
//     Ui::bookbox *ui;
// };

// #endif // BOOKBOX_H
