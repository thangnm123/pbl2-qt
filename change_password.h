#ifndef CHANGE_PASSWORD_H
#define CHANGE_PASSWORD_H

#include <QDialog>
#include <QMessageBox>
#include "bookstore.h"

namespace Ui {
class change_password;
}

class change_password : public QDialog
{
    Q_OBJECT

public:
    explicit change_password(BookStore *store,string emp_id,QWidget *parent = nullptr);
    ~change_password();

    void Change_Password();


private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::change_password *ui;
    BookStore *store;
    string emp_id;
};

#endif // CHANGE_PASSWORD_H
