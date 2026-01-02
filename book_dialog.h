#ifndef BOOK_DIALOG_H
#define BOOK_DIALOG_H
#include <QDialog>
#include "bookstore.h"
#include "book_add.h"
#include <QVBoxLayout>
#include <QFile>
#include <QLineEdit>




namespace Ui {
class book_dialog;
}

class book_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit book_dialog(BookStore *s,string position,QWidget *parent = nullptr);
    ~book_dialog();

    void bst_display_qt(Node<Book> *bucket, QVBoxLayout *layout,bool ASC);
    void display_qt(bool ASC);

    void clearScrollArea();
    void Reload_Book_Dialog();

    void search_book(string a,QVBoxLayout *layout);
    void add_book(string a,Book b,QVBoxLayout *layout);

signals:
    void closeSignal();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_Add_clicked();

    void on_pushButton_2_clicked();

private:
    BookStore *store;
    Ui::book_dialog *ui;
    string position;
    BST<Book> sort_only;
    book_add *BookAdd;
    bool sort_bool=true;
};

#endif // BOOK_DIALOG_H
