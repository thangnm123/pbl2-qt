#ifndef MAINWINDOW2_H
#define MAINWINDOW2_H

#include <QMainWindow>
#include"book_dialog.h"
#include <QMainWindow>
#include "bookstore.h"
#include "book_dialog.h"
#include "employee_dialog.h"
#include "customer_dialog.h"
#include "buy_dialog.h"
#include "statistics_table.h"
#include "transaction_all_dialog.h"
#include "change_password.h"
#include <QStyle>
#include <QIcon>
#include <QPainter> // Cần include QPainter!
#include <QPixmap>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow2;
}
QT_END_NAMESPACE
class MainWindow2 : public QMainWindow
{
    Q_OBJECT
protected:
    void closeEvent(QCloseEvent *event) override;

public:
    explicit MainWindow2(BookStore *store,string emp_id,string position,QWidget *parent = nullptr);
    ~MainWindow2();
    void SetUpPages(BookStore *store);

private slots:
    void updateMenuSelection(QPushButton *currentButton);
    void on_pushButton_clicked();
    QIcon recolorIcon(const QIcon &icon, const QColor &color, const QSize &size);
    void SetcolorIcon();

    void on_pushButton_7_clicked();


private:
    Ui::MainWindow2 *ui;
    book_dialog *Book_Dialog;
    employee_dialog *Employee_Dialog;
    customer_dialog *Customer_Dialog;
    BookStore *store;
    buy_dialog *Buy_Dialog;
    statistics_table *Statistics_Table_Dialog;
    transaction_all_dialog *Transaction_All_Dialog;
    change_password *Change_Password;

    string position;
    string emp_id;

    bool menu=true;
    void setupAccountMenuTable();
    void handleMenuButtonClicked(int row, const QString& actionType);
};

#endif // MAINWINDOW2_H
