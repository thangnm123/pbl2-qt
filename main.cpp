#include "mainwindow2.h"
#include "login_dialog.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);

    QFile styleFile("/Users/nguyenthitrucquynh/PBL2_1/styles/bookstore_dark.qss");  // Không có dấu :/
    if(styleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(styleFile.readAll());
        a.setStyleSheet(style);
        styleFile.close();
    }
    // QFile styleFile(":/Users/nguyenthitrucquynh/PBL2_1/styles/bookstore_dark.qss");
    // if(styleFile.open(QFile::ReadOnly)) {
    //     QString style = QLatin1String(styleFile.readAll());
    //     a.setStyleSheet(style);
    //     styleFile.close();
    //     qDebug() << "✅ Dark theme loaded successfully!";
    // } else {
    //     qDebug() << "❌ Failed to load dark theme!";
    //     qDebug() << "Error:" << styleFile.errorString();
    // }

    BookStore *store=new BookStore();
    // store->read_book_from_file("book.txt");
    // store->read_employee_from_file("employee.txt");
    // store->read_customer_from_file("customers.txt");
    // store->read_borrow_from_file("borrows.txt");
    // store->read_transaction_from_file("transactions.txt");
    QObject::connect(&a, &QApplication::aboutToQuit,
                     store, &BookStore::save_to_file_2);
    login_dialog l(store);
    l.show();
    // MainWindow2 w(store,"001","EMP");
    // w.show();
    return a.exec();
}
