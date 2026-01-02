#ifndef EMPLOYEE_SHOW_H
#define EMPLOYEE_SHOW_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
namespace Ui {
class employee_show;
}

class employee_show : public QDialog
{
    Q_OBJECT

public:
    explicit employee_show(BookStore *store,QWidget *parent = nullptr);
    ~employee_show();

    void Set_employee_show_infor(Employee e);
signals:
    void employee_show_changed();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::employee_show *ui;
    BookStore *store;
    bool isEdited = false;
    string employee_id;
};

#endif // EMPLOYEE_SHOW_H
