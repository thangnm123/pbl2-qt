#ifndef CUSTOMER_ADD_H
#define CUSTOMER_ADD_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
namespace Ui {
class customer_add;
}

class customer_add : public QDialog
{
    Q_OBJECT

public:
    explicit customer_add(BookStore *store,QWidget *parent = nullptr);
    ~customer_add();
signals:
    void customeradd();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::customer_add *ui;
    BookStore *store;
};

#endif // CUSTOMER_ADD_H
