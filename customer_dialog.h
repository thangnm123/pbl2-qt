#ifndef CUSTOMER_DIALOG_H
#define CUSTOMER_DIALOG_H

#include <QDialog>
#include "bookstore.h"
#include "customerbox.h"
#include "customer_add.h"
#include <QVBoxLayout>
namespace Ui {
class customer_dialog;
}

class customer_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit customer_dialog(BookStore *store,string position,QWidget *parent = nullptr);
    ~customer_dialog();

    void bst_display_qt(Node<Customer> *bucket, QVBoxLayout *layout,bool ASC);
    void display_qt(QVBoxLayout *layout,bool ASC);
    void clearScrollArea();
    void search_customer(string a,QVBoxLayout *layout);



private slots:

    void on_pushButton_Add_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::customer_dialog *ui;
    BookStore *store;
    customer_add *CustomerAdd;
    bool sort_bool;

    string position;
};

#endif // CUSTOMER_DIALOG_H
