#ifndef RETURN_BOOK_H
#define RETURN_BOOK_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
namespace Ui {
class return_book;
}

class return_book : public QDialog
{
    Q_OBJECT

public:
    explicit return_book(BookStore *store,string trade_id,string cus_id,string book_id,QWidget *parent = nullptr);
    ~return_book();

    void Set_Infor();
    void updateExtraCost();
signals:
    void ResetHistory();
private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

private:
    Ui::return_book *ui;
    BookStore *store;
    string cus_id="";
    string book_id="";
    string trade_id="";
};

#endif // RETURN_BOOK_H
