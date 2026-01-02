#ifndef EMPLOYEEBOX_H
#define EMPLOYEEBOX_H

#include <QDialog>
#include "bookstore.h"
#include "employee_show.h"
namespace Ui {
class employeebox;
}

class employeebox : public QDialog
{
    Q_OBJECT

public:
    explicit employeebox(BookStore *store,Employee employee_infor,QWidget *parent = nullptr);
    ~employeebox();

signals:
    void employee_remove();
    void employee_show_changed();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::employeebox *ui;
    BookStore *store;
    Employee employee_infor;
};

#endif // EMPLOYEEBOX_H
