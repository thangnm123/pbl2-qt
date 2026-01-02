#ifndef BOOK_BUY_BOX_H
#define BOOK_BUY_BOX_H

#include <QDialog>
#include "bookstore.h"
#include "book_show.h"
#include "buy_box.h"
namespace Ui {
class book_buy_box;
}

class book_buy_box : public QDialog
{
    Q_OBJECT

public:
    explicit book_buy_box(BookStore *store,Book book_infor,QWidget *parent = nullptr);
    ~book_buy_box();

    void setBookInfo( Book b);
    void updateStatusLabelColor(int value);

signals:
    void buy_book(Book book_infor);
    void borrow_book(Book book_infor);

private slots:
    void on_pushButton_3_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::book_buy_box *ui;
    BookStore *store;
    Book book_infor;
};

#endif // BOOK_BUY_BOX_H
