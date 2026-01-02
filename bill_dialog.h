#ifndef BILL_DIALOG_H
#define BILL_DIALOG_H

#include <QDialog>
#include "bookstore.h"
namespace Ui {
class bill_dialog;
}

class bill_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit bill_dialog(BookStore *store,string trade_id,QWidget *parent = nullptr);
    ~bill_dialog();

    void Set_up_bill();


private slots:
    void on_pushButton_2_clicked();

private:
    Ui::bill_dialog *ui;
    BookStore *store;
    string trade_id;

};

#endif // BILL_DIALOG_H
