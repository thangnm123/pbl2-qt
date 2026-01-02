#include "total_cart.h"
#include "ui_total_cart.h"

Total_Cart::Total_Cart(BookStore *store, stack<Transaction> cart,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Total_Cart)
    , store(store)
    , cart(cart)
{
    ui->setupUi(this);
    QHeaderView *header = ui->tableWidget->horizontalHeader();

    // 2. Thiết lập chế độ thay đổi kích thước: Kéo giãn (Stretch)
    // Chế độ 'Stretch' sẽ tự động điều chỉnh kích thước các cột để lấp đầy toàn bộ
    // không gian có sẵn trong QTableWidget.
    header->setSectionResizeMode(QHeaderView::Stretch);
    Set_up_bill();
}

Total_Cart::~Total_Cart()
{
    delete ui;
}
void Total_Cart:: Set_up_bill(){
    ui->label_cus->setText(QString::fromStdString(this->store->search_by_id_customer(this->cart.top().get_customer_id())->get_name()));
    ui->label_phone->setText(QString::fromStdString(this->store->search_by_id_customer(this->cart.top().get_customer_id())->get_phone_number()));
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int totalTransactions = this->cart.size();
    QTableWidget *table = ui->tableWidget;
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setVisible(false);
    table->setRowCount(totalTransactions);
    for (int i = 1; i < table->columnCount(); ++i) {

        table->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Stretch);
    }

    int total=0;
    int row=0;
    stack<Transaction> temp=this->cart;
    while (!temp.empty()) {

        const Transaction &t = temp.top();
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";
        // Giả định hàm search_by_id_customer trả về con trỏ hợp lệ
        total+=t.get_book_quantity()*t.get_book_price();
        long long totalPrice = (long long)t.get_book_price();
        // Cột 0: Tên sach (QTableWidgetItem)
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 0, bookItem);


        QTableWidgetItem *status = new QTableWidgetItem(QString::fromStdString(t.get_status()));
        table->setItem(row, 1, status);


        // CỘT 1: Số lượng (SL) (QLabel - Màu xanh lá)
        QTableWidgetItem *quantity = new QTableWidgetItem("X"+QString::number(t.get_book_quantity()));
        table->setItem(row, 2, quantity);

        // CỘT 5: Tổng tiền (Giá) (QLabel - Màu xanh lá)
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QTableWidgetItem *price = new QTableWidgetItem(formattedTotalPrice);
        table->setItem(row, 3, price);



        row++;
        temp.pop();
    }
    QString total_cart = vietnamLocale.toString(total) + " đ";
    ui->label_total->setText("TOTAL: "+total_cart);

    table->resizeColumnsToContents();
}

void Total_Cart::on_pushButton_clicked()
{
    stack<Transaction> temp= this->cart;
    string cus_id=temp.top().get_customer_id();
    while(!temp.empty()){
        const Transaction &t=temp.top();
        if(t.get_status()=="Mua"){
            this->store->buy_book(generate_id(),t.get_customer_id(),t.get_book_id(),t.get_book_quantity());

        }
        else if(t.get_status()=="Muon"){
            this->store->borrow_book(generate_id(),t.get_customer_id(),t.get_book_id(),t.get_book_quantity());

        }
        temp.pop();
    }
    this->store->calculate_total(cus_id);
    Bill_Dialog = new bill_dialog(this->store,generate_id());
    QApplication::setQuitOnLastWindowClosed(false);
    Bill_Dialog->show();
    emit  buy_signal();
    close();
}


void Total_Cart::on_pushButton_2_clicked()
{
    close();
}

