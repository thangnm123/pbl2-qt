#include "transaction_all_dialog.h"
#include "ui_transaction_all_dialog.h"

transaction_all_dialog::transaction_all_dialog(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::transaction_all_dialog)
    , store(store)

{
    ui->setupUi(this);
    ui->transaction_all_TabWidget->verticalHeader()->setVisible(false);
    // Lấy đối tượng HeaderView của bảng
    QHeaderView *header = ui->transaction_all_TabWidget->horizontalHeader();

    // 1. Đặt độ rộng cố định bằng pixel
    ui->transaction_all_TabWidget->setColumnWidth(0, 40);
    ui->transaction_all_TabWidget->setColumnWidth(4, 40);

    // 2. ÉP CHẾ ĐỘ CỘT 0 LÀ FIXED
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(4, QHeaderView::Fixed);

    // 3. các cột khác chia đều không gian còn lại
    for (int i = 1; i < ui->transaction_all_TabWidget->columnCount(); ++i) {
        if(i==4)continue;
        header->setSectionResizeMode(i, QHeaderView::Stretch);
    }
    set_table_header();

    // Set_Daily_Transaction();
    ui->dateEdit->setCalendarPopup(true);
    connect(ui->dateEdit, &QDateEdit::dateChanged,
            this, &transaction_all_dialog::ShowTransactionByDate);
    ui->dateEdit->setDate(QDate::currentDate());
}

transaction_all_dialog::~transaction_all_dialog()
{
    delete ui;
}
// void transaction_all_dialog::addTransaction(const Transaction &newTran){
//     Date tranDate = newTran.get_date();
//     this->dailyTransactions[tranDate].push(newTran);
// }
// stack<Transaction> transaction_all_dialog::getTransactionsByDate( Date date) {
//     return dailyTransactions.value(date);
// }
// void transaction_all_dialog::Set_Daily_Transaction(){
//     std::stack<Transaction> temp = this->store->get_transaction();
//     while (!temp.empty()) {
//         const Transaction &t = temp.top();
//         addTransaction(t);
//         temp.pop();

//     }
// }
// Hàm helper để bọc QLabel và căn giữa


// Hàm helper để bọc QLabel và căn giữa
QWidget* transaction_all_dialog:: createCenteredWidget(QLabel* label) {
    QWidget *widget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->addWidget(label, 0, Qt::AlignCenter);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    return widget;
}

void transaction_all_dialog::Set_Transaction_to_Table(stack<Transaction> temp){
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int totalTransactions = temp.size();
    QTableWidget *table = ui->transaction_all_TabWidget;
    table->setRowCount(totalTransactions);
    int row = 0;
    int stt = 1; // Khởi tạo STT
    while (!temp.empty()) {
        const Transaction &t = temp.top();
        // ... (Phần lấy dữ liệu Book và Customer giữ nguyên)
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";
        QString customerName = QString::fromStdString(this->store->search_by_id_customer(t.get_customer_id())->get_name());
        long long totalPrice = (long long)t.get_book_price() * t.get_book_quantity();
        // --- CỘT MỚI 0: SỐ THỨ TỰ (STT) ---
        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(stt));
        sttItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, sttItem);
        // --- CỘT 1: Mã giao dịch (Trade ID) --- (QLabel - Màu xanh)
        QLabel *idLabel = new QLabel(QString::fromStdString(t.get_id()));
        idLabel->setStyleSheet("color: #007bff; font-weight: 600;"); // Màu xanh nổi bật
        table->setCellWidget(row, 1, createCenteredWidget(idLabel));
        // Cột 2 (Cũ là Cột 1): Tên khach
        QTableWidgetItem *customerItem = new QTableWidgetItem(customerName);
        customerItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 2, customerItem); // Đã chuyển sang Index 2
        // Cột 3 (Cũ là Cột 2): Tên sach
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 3, bookItem); // Đã chuyển sang Index 3
        // CỘT 4 (Cũ là Cột 3): Số lượng
        QLabel *quantityLabel = new QLabel(QString::number(t.get_book_quantity()));
        quantityLabel->setStyleSheet("color: #28a745; font-weight: 600;"); // Màu xanh lá
        table->setCellWidget(row, 4, createCenteredWidget(quantityLabel));

        // CỘT 5: Tổng tiền (Giá) (QLabel - Màu xanh lá)
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QLabel *priceLabel = new QLabel(formattedTotalPrice);
        priceLabel->setStyleSheet("color: #28a745; font-weight: 600;"); // Màu xanh lá
        table->setCellWidget(row, 5, createCenteredWidget(priceLabel));
        // Cột 6: Trạng thái (Status) (QLabel - Tag Style)
        QString status = QString::fromStdString(t.get_status());
        QLabel *statusTag = new QLabel(status);
        if (status == "Mua") {
            statusTag->setStyleSheet("background-color: #d4edda; color: #155724; border: 1px solid #c3e6cb;border-radius: 5px;padding: 3px 3px;font-size: 13pt;font-weight: 600;");
        } else if (status == "Da Tra") {
            statusTag->setStyleSheet("background-color: #f8f9fa;color: #495057;border: 1px solid #e9ecef;border-radius: 5px;padding: 3px 3px;font-size: 13pt;font-weight: 600;");
        } else if (status == "Muon") {
            statusTag->setStyleSheet("background-color: #cfe2ff;color: #052c65;border: 1px solid #b9caff;border-radius: 5px;padding: 3px 3px;font-size: 13pt;font-weight: 600;");
        } else {
            statusTag->setStyleSheet("background-color: #eeeeee; border-radius: 12px; padding: 3px 10px;");
        }
        table->setCellWidget(row, 6, createCenteredWidget(statusTag));
        // Cột 7 (Cũ là Cột 6): Ngày mua
        QTableWidgetItem *dateItem = new QTableWidgetItem(QString::fromStdString(t.get_date().tostring()));
        dateItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 7, dateItem); // Đã chuyển sang Index 7

        // Cột 8 (Cũ là Cột 7): Thời gian mua
        QTableWidgetItem *timeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
        timeItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 8, timeItem); // Đã chuyển sang Index 8
        if(t.get_status()=="Muon"){
            // Cột 9 (Cũ là Cột 8): Ngày hết hạn
            QTableWidgetItem *expiryDateItem = new QTableWidgetItem(QString::fromStdString(add_10day(t.get_date()).tostring()));
            expiryDateItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 9, expiryDateItem); // Đã chuyển sang Index 9
            // Cột 10 (Cũ là Cột 9): Giờ hết hạn
            QTableWidgetItem *expiryTimeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
            expiryTimeItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 10, expiryTimeItem); // Đã chuyển sang Index 10
        }
        else {
            // Cột 9 (Cũ là Cột 8): Ngày hết hạn
            QTableWidgetItem *expiryDateItem = new QTableWidgetItem("-");
            expiryDateItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 9, expiryDateItem); // Đã chuyển sang Index 9
            // Cột 10 (Cũ là Cột 9): Giờ hết hạn
            QTableWidgetItem *expiryTimeItem = new QTableWidgetItem("-");
            expiryTimeItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 10, expiryTimeItem); // Đã chuyển sang Index 10
        }
        row++;
        stt++; // Tăng STT cho hàng kế tiếp
        temp.pop();
    }

}
void transaction_all_dialog::Set_Transaction_to_Table1(stack<Transaction> temp){
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int totalTransactions = temp.size();
    QTableWidget *table = ui->transaction_all_TabWidget;

    table->setRowCount(totalTransactions);

    int row = 0;
    int stt = 1;

    while (!temp.empty()) {
        const Transaction &t = temp.top();
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";
        // Giả định hàm search_by_id_customer trả về con trỏ hợp lệ
        QString customerName = QString::fromStdString(this->store->search_by_id_customer(t.get_customer_id())->get_name());
        long long totalPrice = (long long)t.get_book_price() * t.get_book_quantity();

        // --- CỘT 0: SỐ THỨ TỰ (STT) --- (QTableWidgetItem)
        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(stt));
        sttItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, sttItem);

        // --- CỘT 1: Mã giao dịch (Trade ID) --- (QLabel - Màu xanh)
        QLabel *idLabel = new QLabel(QString::fromStdString(t.get_id()));
        idLabel->setStyleSheet("color: #007bff; font-weight: 600;"); // Màu xanh nổi bật
        table->setCellWidget(row, 1, createCenteredWidget(idLabel));

        // Cột 2: Tên khach (QLabel - Thêm ảnh đại diện/Initials nếu cần, hiện tại chỉ là text)
        // Hiện tại giữ là QTableWidgetItem, nhưng nếu muốn hình tròn phải dùng widget
        QTableWidgetItem *customerItem = new QTableWidgetItem(customerName);
        customerItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 2, customerItem);

        // Cột 3: Tên sach (QTableWidgetItem)
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 3, bookItem);

        // CỘT 4: Số lượng (SL) (QLabel - Màu xanh lá)
        QLabel *quantityLabel = new QLabel(QString::number(t.get_book_quantity()));
        quantityLabel->setStyleSheet("color: #28a745; font-weight: 600;"); // Màu xanh lá
        table->setCellWidget(row, 4, createCenteredWidget(quantityLabel));

        // CỘT 5: Tổng tiền (Giá) (QLabel - Màu xanh lá)
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QLabel *priceLabel = new QLabel(formattedTotalPrice);
        priceLabel->setStyleSheet("color: #28a745; font-weight: 600;"); // Màu xanh lá
        table->setCellWidget(row, 5, createCenteredWidget(priceLabel));

        // Cột 6: Trạng thái (Status) (QLabel - Tag Style)
        QString status = QString::fromStdString(t.get_status());
        QLabel *statusTag = new QLabel(status);

        if (status == "Mua") {
            statusTag->setStyleSheet("background-color: #d4edda; color: #155724; border: 1px solid #c3e6cb;border-radius: 5px;padding: 3px 3px;font-size: 13pt;font-weight: 600;");
        } else if (status == "Da Tra") {
            statusTag->setStyleSheet(".statusTagDaTra");
        } else if (status == "Muon") {
            statusTag->setStyleSheet(".statusTagMuon");
        } else {
            statusTag->setStyleSheet("background-color: #eeeeee; border-radius: 12px; padding: 3px 10px;");
        }
        table->setCellWidget(row, 6, createCenteredWidget(statusTag));

        // Cột 7: Ngày mua (QTableWidgetItem)
        QTableWidgetItem *dateItem = new QTableWidgetItem(QString::fromStdString(t.get_date().tostring()));
        dateItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 7, dateItem);

        // Cột 8: Thời gian mua (QTableWidgetItem)
        QTableWidgetItem *timeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
        timeItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 8, timeItem);

        // ... (Logic cột hết hạn giữ nguyên)
        if(t.get_status()=="Muon"){
            // Cột 9: Ngày hết hạn
            QTableWidgetItem *expiryDateItem = new QTableWidgetItem(QString::fromStdString(add_10day(t.get_date()).tostring()));
            expiryDateItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 9, expiryDateItem);

            // Cột 10: Giờ hết hạn
            QTableWidgetItem *expiryTimeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
            expiryTimeItem->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, 10, expiryTimeItem);
        }



        row++;
        stt++;
        temp.pop();
    }
    table->resizeColumnsToContents(); // Đảm bảo cột có độ rộng phù hợp
}
void transaction_all_dialog::ShowTransactionByDate(){
    Date TranDate(ui->dateEdit->date().day(),ui->dateEdit->date().month(),ui->dateEdit->date().year());
    // std::stack<Transaction> temp = dailyTransactions.value(TranDate);
    stack<Transaction> temp= this->store->get_transaction();
    stack<Transaction> temp2;
    while(!temp.empty()){
        const Transaction &t=temp.top();
        if(t.get_date()==TranDate){
            temp2.push(t);
        }
        temp.pop();
    }

    Set_Transaction_to_Table(temp2);

    ui->transaction_all_TabWidget->hideColumn(7);
}


void transaction_all_dialog::on_pushButton_clicked()
{
    QString selected = ui->comboBox_search->currentText();
    QString text = ui->lineEdit_search->text();
    if (text==""){
        ShowTransactionByDate();
        return;
    }
    if(selected=="Name"){
        stack<Transaction> temp=this->store->search_transaction_by_name(text.toStdString());
        Set_Transaction_to_Table(temp);
        ui->transaction_all_TabWidget->showColumn(7);

    }
    else{
        stack<Transaction> temp=this->store->search_transaction_by_id(text.toStdString());
        Set_Transaction_to_Table(temp);
        ui->transaction_all_TabWidget->showColumn(7);

    }
}
void transaction_all_dialog:: set_table_header(){
    int buy=0,borrow=0,return_book=0,total=0;
    stack<Transaction> temp=this->store->get_transaction();
    while(!temp.empty()){
        const Transaction &t=temp.top();
        if(t.get_status()=="Mua"){
            buy+=t.get_book_quantity();
            total++;

        }
        else if(t.get_status()=="Muon"){
            borrow+=t.get_book_quantity();
            total++;
        }
        else if(t.get_status()=="Da Tra"){
            return_book+=t.get_book_quantity();
            total++;
        }
        temp.pop();

    }
    ui->label_buy->setText(QString::number(buy));
    ui->label_borrow->setText(QString::number(borrow));
    ui->label_return->setText(QString::number(return_book));
    ui->label_total->setText(QString::number(total));



}
void transaction_all_dialog::Reload_Transacton_All_Dialog(){
    ui->transaction_all_TabWidget->verticalHeader()->setVisible(false);
    // Lấy đối tượng HeaderView của bảng
    QHeaderView *header = ui->transaction_all_TabWidget->horizontalHeader();

    // 1. Đặt độ rộng cố định bằng pixel
    ui->transaction_all_TabWidget->setColumnWidth(0, 40);
    ui->transaction_all_TabWidget->setColumnWidth(4, 40);

    // 2. ÉP CHẾ ĐỘ CỘT 0 LÀ FIXED
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(4, QHeaderView::Fixed);

    // 3. các cột khác chia đều không gian còn lại
    for (int i = 1; i < ui->transaction_all_TabWidget->columnCount(); ++i) {
        if(i==4)continue;
        header->setSectionResizeMode(i, QHeaderView::Stretch);
    }
    set_table_header();

    // Set_Daily_Transaction();
    ui->dateEdit->setCalendarPopup(true);
    connect(ui->dateEdit, &QDateEdit::dateChanged,
            this, &transaction_all_dialog::ShowTransactionByDate);
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->dateChanged(QDate::currentDate());
}

