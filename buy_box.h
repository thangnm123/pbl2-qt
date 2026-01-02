#ifndef BUY_BOX_H
#define BUY_BOX_H

#include <QDialog>
#include "bookstore.h"
#include <QMessageBox>
#include <QLocale>
namespace Ui {
class buy_box;
}

class buy_box : public QDialog
{
    Q_OBJECT

public:
    explicit buy_box(BookStore *store,Book book_infor,bool Is_buy,QWidget *parent = nullptr);
    ~buy_box();
    string get_book_id(){
        return this->book_infor.get_id();
    }
    bool get_status(){
        return this->Is_buy;
    }
    void increase_spinbox();
    void removeIfZero(int value);
    void reach_max();
    int get_price(){
        if(Is_buy){
        return book_infor.get_price();
        }
        else {
            return (this->book_infor.get_price()/10);
        }
    }
    int get_spinbox_value(){
        return this->m_previousQuantity;
    }
    void update_buy_quantity(int new_quantity);
    void update_borrow_quantity(int new_quantity);


signals:
    void priceDeltaChanged(int delta_price);
    void buy_quantity_changed(int );
    void borrow_quantity_changed(int );

private slots:
    void on_pushButton_3_clicked();
    void updatePriceDelta(int new_quantity);


private:
    Ui::buy_box *ui;
    BookStore *store;
    Book book_infor;
    bool Is_buy;
    int m_previousQuantity;

};

#endif // BUY_BOX_H
