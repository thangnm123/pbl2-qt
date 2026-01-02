#ifndef BUY_DIALOG_H
#define BUY_DIALOG_H

#include <QDialog>
#include "bookstore.h"
#include <QVBoxLayout>
#include "book_buy_box.h"
#include "customer_show.h"
#include "total_cart.h"
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QDialog>
#include <QVBoxLayout>



namespace Ui {
class buy_dialog;
}

class buy_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit buy_dialog(BookStore *store,QWidget *parent = nullptr);
    ~buy_dialog();

    void  Set_Up_Buy_Dialog();


    void bst_display_qt(Node<Book> *bucket, QVBoxLayout *layout,bool ASC);
    void display_qt(QVBoxLayout *layout,bool ASC);
    void search_book(string a,QVBoxLayout *layout);

    void updateBasketTotal(int delta_price);
    void update_buy_quantity(int detal_quantity);
    void update_borrow_quantity(int detal_quantity);
    void update_Cart_MenuSelection(QPushButton *currentButton);





    void clearScrollArea(QVBoxLayout *layout);
    void Reset_after_buy();
signals:
    void buy_signal();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_Buy_clicked();

    void on_pushButton_Borrow_clicked();

private:
    Ui::buy_dialog *ui;
    BookStore *store;
    bool sort_bool;
    int buy_quantity=0;
    int borrow_quantity=0;
    Total_Cart *TotalCart;
};

#endif // BUY_DIALOG_H
