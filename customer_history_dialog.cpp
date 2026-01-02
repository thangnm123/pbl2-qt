#include "customer_history_dialog.h"
#include "ui_customer_history_dialog.h"
#include <QPushButton>
customer_history_dialog::customer_history_dialog(BookStore *store,string customer_id,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::customer_history_dialog)
    , store(store)
    ,customer_id(customer_id)
{
    ui->setupUi(this);
    ui->borrow_history_tableWidget_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->buy_history_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    loadHistory();
    loadBorrowHistory();


}

customer_history_dialog::~customer_history_dialog()
{
    delete ui;
}
void customer_history_dialog::loadHistory()
{
    // ... (BƯỚC 1 & 2: Lấy dữ liệu và Thiết lập số hàng) ...

    Customer *cus = this->store->search_by_id_customer(this->customer_id);
    if (!cus) {
        std::cerr << "error cus_history: Customer not found." << std::endl;
        return;
    }

    std::stack<Transaction> temp = cus->get_history();
    int totalTransactions = temp.size();
    QTableWidget *table = ui->buy_history_tableWidget;
    table->setRowCount(totalTransactions);
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);

    // --- CẤU HÌNH CỘT STT ---
    table->setColumnWidth(0, 50); // Đặt độ rộng cố định cho cột STT
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    table->setColumnWidth(5, 50); // Đặt độ rộng cố định cho cột STT
    table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    // Tùy chọn: Ẩn cột STT mặc định
    table->verticalHeader()->setVisible(false);

    int row = 0;
    int stt = 1;

    // BƯỚC 3: Duyệt stack
    while (!temp.empty()) {
        const Transaction &t = temp.top();
        // Lấy thông tin sách
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";

        long long bookPrice  = t.get_book_price(); // giá 1 quyển
        long long totalPrice = (long long)t.get_book_price() * t.get_book_quantity();

        // ----------------------------------------------------
        // CỘT 0 MỚI: SỐ THỨ TỰ (STT)
        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(stt));
        sttItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, sttItem);

        // Cột 1 (Cũ là Cột 0): Mã giao dịch
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::fromStdString(t.get_id()));
        idItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 1, idItem);

        // Cột 2 (Cũ là Cột 1): Tên sách
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 2, bookItem);

        // Cột 3 (Cũ là Cột 2): Trạng thái
        QTableWidgetItem *statusItem = new QTableWidgetItem(QString::fromStdString(t.get_status()));
        statusItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 3, statusItem);

        // Cột 4 (Cũ là Cột 3): Giá 1 quyển
        QString formattedBookPrice = vietnamLocale.toString(bookPrice) + " đ";
        QTableWidgetItem *bookPriceItem = new QTableWidgetItem(formattedBookPrice);
        bookPriceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(row, 4, bookPriceItem);

        // Cột 5 (Cũ là Cột 4): Số lượng
        QTableWidgetItem *quantityItem = new QTableWidgetItem(QString::number(t.get_book_quantity()));
        quantityItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 5, quantityItem);

        // Cột 6 (Cũ là Cột 5): Thành tiền
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QTableWidgetItem *priceItem = new QTableWidgetItem(formattedTotalPrice);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(row, 6, priceItem);

        // Cột 7 (Cũ là Cột 6): Ngày mua
        QTableWidgetItem *dateItem = new QTableWidgetItem(QString::fromStdString(t.get_date().tostring()));
        dateItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 7, dateItem);

        // Cột 8 (Cũ là Cột 7): Thời gian mua
        QTableWidgetItem *timeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
        timeItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 8, timeItem);
        // ----------------------------------------------------
        row++;
        stt++;
        temp.pop();
    }

    // Tự động điều chỉnh độ rộng các cột
    table->resizeColumnsToContents();
}
void customer_history_dialog::loadBorrowHistory()
{
    // ... (BƯỚC 1 & 2: Lấy dữ liệu và Thiết lập số hàng) ...
    ui->borrow_history_tableWidget_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->buy_history_tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    Customer *cus = this->store->search_by_id_customer(this->customer_id);
    if (!cus) {
        std::cerr << "error cus_history: Customer not found." << std::endl;
        return;
    }

    std::stack<Transaction> temp = cus->get_borrow();
    int totalTransactions = temp.size();
    QTableWidget *table = ui->borrow_history_tableWidget_2;
    table->setRowCount(totalTransactions);
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);

    // --- CẤU HÌNH CỘT STT ---
    table->setColumnWidth(0, 50); // Đặt độ rộng cố định cho cột STT
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    table->setColumnWidth(4, 50); // Đặt độ rộng cố định cho cột STT
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    // Tùy chọn: Ẩn cột STT mặc định
    table->verticalHeader()->setVisible(false);

    int row = 0;
    int stt = 1;

    // BƯỚC 3: Duyệt stack
    while (!temp.empty()) {
        const Transaction &t = temp.top();
        // Lấy thông tin sách
        Book *book = this->store->search_by_id_book(t.get_book_id());
        QString bookName = book ? QString::fromStdString(book->get_name()) : "N/A";

        long long bookPrice  = t.get_book_price(); // giá 1 quyển
        long long totalPrice = (long long)t.get_book_price() * t.get_book_quantity();

        // ----------------------------------------------------
        // CỘT 0 MỚI: SỐ THỨ TỰ (STT)
        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(stt));
        sttItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, sttItem);

        // Cột 1 (Cũ là Cột 0): Mã giao dịch
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::fromStdString(t.get_id()));
        idItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 1, idItem);

        // Cột 2 (Cũ là Cột 1): Tên sách
        QTableWidgetItem *bookItem = new QTableWidgetItem(bookName);
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 2, bookItem);

        // Cột 3 (Cũ là Cột 2): Giá 1 quyển
        QString formattedBookPrice = vietnamLocale.toString(bookPrice) + " đ";
        QTableWidgetItem *bookPriceItem = new QTableWidgetItem(formattedBookPrice);
        bookPriceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(row, 3, bookPriceItem);

        // Cột 4 (Cũ là Cột 3): Số lượng
        QTableWidgetItem *quantityItem = new QTableWidgetItem(QString::number(t.get_book_quantity()));
        quantityItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 4, quantityItem);

        // Cột 5 (Cũ là Cột 4): Thành tiền
        QString formattedTotalPrice = vietnamLocale.toString(totalPrice) + " đ";
        QTableWidgetItem *priceItem = new QTableWidgetItem(formattedTotalPrice);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        table->setItem(row, 5, priceItem);

        // Cột 6 (Cũ là Cột 5): Ngày mua
        QTableWidgetItem *dateItem = new QTableWidgetItem(QString::fromStdString(t.get_date().tostring()));
        dateItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 6, dateItem);

        // Cột 7 (Cũ là Cột 6): Thời gian mua
        QTableWidgetItem *timeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
        timeItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 7, timeItem);

        // Cột 8 (Cũ là Cột 7): Ngày hết hạn
        QTableWidgetItem *expiryDateItem = new QTableWidgetItem(QString::fromStdString(add_10day(t.get_date()).tostring()));
        expiryDateItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 8, expiryDateItem);

        // Cột 9 (Cũ là Cột 8): Giờ hết hạn
        QTableWidgetItem *expiryTimeItem = new QTableWidgetItem(QString::fromStdString(t.get_time().tostring()));
        expiryTimeItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 9, expiryTimeItem);

        // ----------------------------------------------------
        // CỘT 10 (Cũ là Cột 9): Nút Trả Sách
        QPushButton *returnButton = new QPushButton("Trả Sách");
        // ... (Giữ nguyên phần thiết lập Style và Connect cho nút Trả Sách) ...

        returnButton->setStyleSheet(
            "QPushButton { "
            "background-color: #007bff; color: white; border: 1px solid #FFFFFF;"
            "border-radius: 4px; padding: 5px 10px; font-weight: 600;"
            "}"
            "QPushButton:hover { background-color: #0069d9; border: 1px solid #0099FF; }"
            );

        string cus_id= t.get_customer_id();
        string book_id=t.get_book_id();
        string trade_id=t.get_id();
        connect(returnButton, &QPushButton::clicked, this,
                [this,trade_id,cus_id,book_id]() {
                    this->handleBookReturn(trade_id,cus_id,book_id);
                });

        table->setCellWidget(row, 10, returnButton); // Index mới là 10

        // ----------------------------------------------------
        row++;
        stt++; // Tăng STT
        temp.pop();
    }

    // Tự động điều chỉnh độ rộng các cột
    table->resizeColumnsToContents();
}
void customer_history_dialog::handleBookReturn(string trade_id,string cus_id,string book_id) {
    // Hàm xử lý này sẽ nhận đúng Trade ID của hàng được bấm
    // QMessageBox::information(this, "Trả Sách", "Xử lý trả sách cho Trade ID: " );
    // ... (Cập nhật database và làm mới bảng) ...
    // Tạo đối tượng book_show như một con trỏ

    return_book* Return_book = new return_book(this->store,trade_id,cus_id,book_id,this);

    // Thiết lập cửa sổ modal và thông tin sách
    Return_book->setModal(true);
    // Return_book->setBook_showInfo(this->book_infor);

    // Kết nối tín hiệu
    connect(Return_book, &return_book::ResetHistory, this, &customer_history_dialog::ResetHistory);
    QApplication::setQuitOnLastWindowClosed(false);
    // Mở cửa sổ modal
    Return_book->exec();

    // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
    delete Return_book;
}
void customer_history_dialog::ResetHistory(){
    ui->borrow_history_tableWidget_2->clearContents();
    ui->buy_history_tableWidget->clearContents();
    this->loadHistory();
    this->loadBorrowHistory();
    ui->pushButton_7->click();
    ui->pushButton_8->click();
}

void customer_history_dialog::on_pushButton_7_clicked()
{
    ui->buy_history_tableWidget->show();
    ui->borrow_history_tableWidget_2->hide();
}


void customer_history_dialog::on_pushButton_8_clicked()
{
    ui->buy_history_tableWidget->hide();
    ui->borrow_history_tableWidget_2->show();
}


void customer_history_dialog::on_pushButton_3_clicked()
{
    close();
}

