#ifndef CUSTOMERBOX_H
#define CUSTOMERBOX_H

#include <QDialog>
#include "bookstore.h"
#include "customer_show.h"
namespace Ui {
class customerbox;
}

class customerbox : public QDialog
{
    Q_OBJECT

public:
    explicit customerbox(BookStore *store,Customer customer_infor,string position,QWidget *parent = nullptr);
    ~customerbox();
signals:
    void customer_remove();
    void customer_show_changed();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::customerbox *ui;
    BookStore *store;
    Customer customer_infor;

    string position;
};

#endif // CUSTOMERBOX_H
