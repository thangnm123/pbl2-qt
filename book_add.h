#ifndef BOOK_ADD_H
#define BOOK_ADD_H
// #pragma once
#include <QDialog>
#include "bookstore.h"
// #include "book_dialog.h"
class book_dialog;
namespace Ui {
class book_add;
}

class book_add : public QDialog
{
    Q_OBJECT

public:
    explicit book_add(BookStore *store,QWidget *parent = nullptr);
    ~book_add();
public slots:
    void onCloseSignal();
signals:
    void bookadd(/*string a,Book b*/);
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::book_add *ui;
    BookStore *store;
};

#endif // BOOK_ADD_H
