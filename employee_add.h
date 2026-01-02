#ifndef EMPLOYEE_ADD_H
#define EMPLOYEE_ADD_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
namespace Ui {
class employee_add;
}

class employee_add : public QDialog
{
    Q_OBJECT

public:
    explicit employee_add(BookStore *store,QWidget *parent = nullptr);
    ~employee_add();
signals:
    void employeeadd();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::employee_add *ui;
    BookStore *store;
};

#endif // EMPLOYEE_ADD_H
