#ifndef LOGIN_DIALOG_H
#define LOGIN_DIALOG_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
#include "mainwindow2.h"
namespace Ui {
class login_dialog;
}

class login_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit login_dialog(BookStore *store,QWidget *parent = nullptr);
    ~login_dialog();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_4_clicked();

private:
    Ui::login_dialog *ui;
    BookStore *store;
    MainWindow2 *Main_Window;

};

#endif // LOGIN_DIALOG_H
