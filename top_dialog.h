#ifndef TOP_DIALOG_H
#define TOP_DIALOG_H

#include <QDialog>
#include "book.h"
#include "customer.h"
namespace Ui {
class Top_dialog;
}

class Top_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Top_dialog(Book book_infor,int quantity,QWidget *parent = nullptr);
    explicit Top_dialog(Customer cus_infor,int revenue,QWidget *parent = nullptr);

    ~Top_dialog();
    void Set_Top_Book();
    void Set_Top_Customer();
    void Set_top_number(int top);




private:
    Ui::Top_dialog *ui;
    Book book_infor;
    Customer cus_infor;
    int quantity;
    int revenue;
};

#endif // TOP_DIALOG_H
