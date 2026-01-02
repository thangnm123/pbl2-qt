#ifndef EMPLOYEE_DIALOG_H
#define EMPLOYEE_DIALOG_H

#include <QDialog>
#include "bookstore.h"
#include "employeebox.h"
#include <QVBoxLayout>
#include "employee_add.h"
namespace Ui {
class employee_dialog;
}

class employee_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit employee_dialog(BookStore *store,QWidget *parent = nullptr);
    ~employee_dialog();

    void bst_display_qt(Node<Employee> *bucket, QVBoxLayout *layout,bool ASC);
    void display_qt(QVBoxLayout *layout,bool ASC);
    void clearScrollArea();
    void search_employee(string a,QVBoxLayout *layout);
private slots:

    void on_pushButton_clicked();

    void on_pushButton_Add_clicked();

    void on_pushButton_2_clicked();



private:
    Ui::employee_dialog *ui;
    BookStore *store;
    employee_add *EmployeeAdd;
    bool sort_bool=true;
};

#endif // EMPLOYEE_DIALOG_H
