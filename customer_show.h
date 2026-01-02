#ifndef CUSTOMER_SHOW_H
#define CUSTOMER_SHOW_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
#include "customer_history_dialog.h"
namespace Ui {
class customer_show;
}

class customer_show : public QDialog
{
    Q_OBJECT

public:
    explicit customer_show(BookStore *store,QWidget *parent = nullptr);
    ~customer_show();

    void Set_customer_show_infor(Customer e);
    void setReadOnlyMode(bool read_only);
    string get_customer_id(){
        return this->customer_id;
    }


signals:
    void customer_show_changed();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::customer_show *ui;
    BookStore *store;
    bool isEdited = false;
    string customer_id;
    bool read_only=false;

};

#endif // CUSTOMER_SHOW_H
