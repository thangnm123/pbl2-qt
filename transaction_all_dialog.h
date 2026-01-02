#ifndef TRANSACTION_ALL_DIALOG_H
#define TRANSACTION_ALL_DIALOG_H

#include <QDialog>
#include <QMap>
#include <QList>
#include <QDate>
#include <QLabel>
#include <QHBoxLayout>
#include "bookstore.h"
namespace Ui {
class transaction_all_dialog;
}

class transaction_all_dialog : public QDialog
{
    Q_OBJECT

public:
    explicit transaction_all_dialog(BookStore *store,QWidget *parent = nullptr);
    ~transaction_all_dialog();

    void ShowTransactionByDate();
    QWidget*  createCenteredWidget(QLabel* label) ;

    void Set_Transaction_to_Table(stack<Transaction> temp);
    void set_table_header();
    void Set_Transaction_to_Table1(stack<Transaction> temp);

    void Reload_Transacton_All_Dialog();





private slots:
    void on_pushButton_clicked();

private:
    Ui::transaction_all_dialog *ui;
    BookStore *store;
    QMap<Date, stack<Transaction>> dailyTransactions;
};

#endif // TRANSACTION_ALL_DIALOG_H
