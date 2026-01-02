#include "return_book.h"
#include "ui_return_book.h"

return_book::return_book(BookStore *store,string trade_id,string cus_id,string book_id,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::return_book)
    , store(store)
    , cus_id(cus_id)
    , book_id(book_id)
    , trade_id(trade_id)
{
    ui->setupUi(this);
    Set_Infor();

    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);// QLocale systemLocale = QLocale::system();
    ui->spinBox_cost->setLocale(vietnamLocale);// 2. Áp dụng Locale vào SpinBox
    ui->spinBox_cost->setGroupSeparatorShown(true);// 3. Bật dấu phân cách nhóm (dấu phân cách nghìn)
    ui->spinBox_cost->setReadOnly(true);

    connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),/// khi so kuong thay doi thi tinh so tien tang/giam
            this, &return_book::updateExtraCost);
    ui->lineEdit_book_id->setReadOnly(true);
    ui->lineEdit_day_borrow->setReadOnly(true);
    ui->lineEdit_day_expired->setReadOnly(true);
    ui->lineEdit_extra_day->setReadOnly(true);
    ui->lineEdit_quanlity->setReadOnly(true);
    ui->lineEdit_title->setReadOnly(true);
    ui->spinBox_cost->setReadOnly(true);


}


return_book::~return_book()
{
    delete ui;
}
void return_book::Set_Infor(){
    // std:: cout<<this->book_id;
    std::stack<Transaction> temp = this->store->search_by_id_customer(this->cus_id)->get_borrow();

    string title=this->store->search_by_id_book(this->book_id)->get_name();
    // int cost;

    while (!temp.empty()) {
        const Transaction &t = temp.top();

        // Kiểm tra điều kiện tìm kiếm
        if (t.get_book_id() == this->book_id && t.get_id() == this->trade_id) {

            // --- Cập nhật giao diện (Code xử lý) ---
            ui->lineEdit_title->setText(QString::fromStdString(title));
            ui->lineEdit_book_id->setText(QString::fromStdString(t.get_book_id()));
            ui->lineEdit_day_borrow->setText(QString::fromStdString(t.get_date().tostring()) + " " + QString::fromStdString(t.get_time().tostring()));
            ui->lineEdit_day_expired->setText(QString::fromStdString(add_10day(t.get_date()).tostring()) + " " + QString::fromStdString(t.get_time().tostring()));
            ui->lineEdit_quanlity->setText(QString::number(t.get_book_quantity()));
            Date due_borrow = add_10day(t.get_date());
            Date current_time = parse_date(get_current_date());
            tm due_time = {0};
            due_time.tm_year = due_borrow.year - 1900;
            due_time.tm_mon = due_borrow.month - 1;
            due_time.tm_mday = due_borrow.day;
            tm now_time = {0};
            now_time.tm_year = current_time.year - 1900;
            now_time.tm_mon = current_time.month - 1;
            now_time.tm_mday = current_time.day;
            time_t due = mktime(&due_time);
            time_t now = mktime(&now_time);
            int cost = now - due;
            if(cost < 0) cost =0;
            cost/=86000;
            ui->lineEdit_extra_day->setText(QString::number(cost));

            // Đặt giới hạn tối thiểu cho spinBox
            // ui->spinBox->setMinimum(t.get_book_quantity());
            ui->spinBox->setMaximum(t.get_book_quantity()); // Nên đặt maximum bằng minimum để ngăn người dùng tăng số lượng
            ui->spinBox->setValue(t.get_book_quantity());   // Đặt giá trị hiện tại
            ui->spinBox_cost->setValue(1000*cost*ui->spinBox->value());
            // ----------------------------------------

            break; // <--- SỬA LỖI: Thoát khỏi vòng lặp ngay sau khi tìm thấy
        }
        else {
            temp.pop(); // Tiếp tục tìm kiếm
        }
    }
}
void return_book::updateExtraCost(){
    int extra_day=ui->lineEdit_extra_day->text().toInt();
    ui->spinBox_cost->setValue(ui->spinBox->value()*1000*extra_day);
}

void return_book::on_pushButton_2_clicked()
{
    close();
}


void return_book::on_pushButton_clicked()
{
    int return_book_count=ui->spinBox->value();
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Xác nhận", "Ban co chac chan chua ?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        int temp=this->store->return_book(this->trade_id,this->cus_id,this->book_id,return_book_count);
        emit ResetHistory();
        this->accept();
    } else {
        // Người dùng bấm No → bỏ qua
        // this->accept();
    }
}

