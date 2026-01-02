#include "bill_dialog.h"
#include "ui_bill_dialog.h"

bill_dialog::bill_dialog(BookStore *store,string trade_id,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::bill_dialog)
    , store(store)
    , trade_id(trade_id)
{
    ui->setupUi(this);
    QHeaderView *header = ui->transaction_all_TabWidget->horizontalHeader();

    header->setSectionResizeMode(QHeaderView::Stretch);
    Set_up_bill();

}

bill_dialog::~bill_dialog()
{
    delete ui;
}
void bill_dialog::Set_up_bill(){
    stack<Transaction> temp= this->store->search_transaction_by_id(this->trade_id);
    Transaction top= temp.top();
    ui->label_day->setText(QString::fromStdString(top.get_date().tostring()));
    ui->label_time->setText(QString::fromStdString(top.get_time().tostring()));
    Customer *cus=this->store->search_by_id_customer(top.get_customer_id());
    ui->label_cus_name->setText(QString::fromStdString(cus->get_name()));
    ui->label_phone_number->setText(QString::fromStdString(cus->get_phone_number()));
    ui->label_address->setText(QString::fromStdString(cus->get_address().tostring()));
    ui->label_trade_id->setText(QString::fromStdString(this->trade_id));
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int totalTransactions = temp.size();
    QTableWidget *table = ui->transaction_all_TabWidget;
    // table->horizontalHeader()->setVisible(false);
    table->verticalHeader()->setVisible(false);
    table->setRowCount(totalTransactions);
    for (int i = 1; i < table->columnCount(); ++i) {

        table->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Stretch);
    }

    int total=0;
    int row=0;
    while (!temp.empty()) {
        const Transaction &t = temp.top();
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";

        total += t.get_book_quantity() * t.get_book_price();
        long long totalPrice = (long long)t.get_book_price();

        // Thêm một hàng mới (rất quan trọng)
        // table->insertRow(row);

        // Cột 0: Mã sách (ĐÃ CĂN GIỮA)
        QTableWidgetItem *bookid = new QTableWidgetItem(QString::fromStdString(t.get_book_id()));
        bookid->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter); // CHỈNH SỬA TẠI ĐÂY
        table->setItem(row, 0, bookid);

        // Cột 1: Tên sách (ĐÃ CĂN GIỮA)
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter); // CHỈNH SỬA TẠI ĐÂY
        table->setItem(row, 1, bookItem);

        // Cột 2: Trạng thái (status) (ĐÃ CĂN GIỮA)
        QTableWidgetItem *status = new QTableWidgetItem(QString::fromStdString(t.get_status()));
        status->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter); // THÊM CĂN GIỮA
        table->setItem(row, 2, status);

        // Cột 3: Số lượng (SL) (ĐÃ CĂN GIỮA)
        QTableWidgetItem *quantity = new QTableWidgetItem("X" + QString::number(t.get_book_quantity()));
        quantity->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter); // THÊM CĂN GIỮA
        table->setItem(row, 3, quantity);

        // Cột 4: Tổng tiền (Giá) (ĐÃ CĂN GIỮA)
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QTableWidgetItem *price = new QTableWidgetItem(formattedTotalPrice);
        price->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter); // THÊM CĂN GIỮA
        table->setItem(row, 4, price);

        row++;
        temp.pop();
    }
    QString total_cart = vietnamLocale.toString(total) + " đ";
    ui->label_total->setText("TOTAL: "+total_cart);

    table->resizeColumnsToContents();
}

void bill_dialog::on_pushButton_2_clicked()
{
    close();
}

