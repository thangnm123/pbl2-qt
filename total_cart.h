#ifndef TOTAL_CART_H
#define TOTAL_CART_H

#include <QDialog>
#include "bookstore.h"
#include "bill_dialog.h"
namespace Ui {
class Total_Cart;
}

class Total_Cart : public QDialog
{
    Q_OBJECT

public:
    explicit Total_Cart(BookStore *store, stack <Transaction> cart,QWidget *parent = nullptr);
    ~Total_Cart();

    void Set_up_bill();


private slots:
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();

signals:
    void buy_signal();

private:
    Ui::Total_Cart *ui;
    BookStore *store;
    stack<Transaction> cart;
    bill_dialog *Bill_Dialog;

};

#endif // TOTAL_CART_H
