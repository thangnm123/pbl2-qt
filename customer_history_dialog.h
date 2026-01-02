#ifndef CUSTOMER_HISTORY_DIALOG_H
#define CUSTOMER_HISTORY_DIALOG_H

#include <QDialog>
#include "bookstore.h"
#include<QMessageBox>
#include "return_book.h"
namespace Ui {
class customer_history_dialog;
}

class customer_history_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit customer_history_dialog(BookStore *store,string customer_id,QWidget *parent = nullptr);
    ~customer_history_dialog();

    void loadHistory();
    void loadBorrowHistory();

    void handleBookReturn(string trade_id,string cus_id,string book_id);
    void ResetHistory();

private slots:
    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::customer_history_dialog *ui;
    BookStore *store;
    string customer_id;
};

#endif // CUSTOMER_HISTORY_DIALOG_H
