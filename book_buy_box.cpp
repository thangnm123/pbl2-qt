#include "book_buy_box.h"
#include "ui_book_buy_box.h"

book_buy_box::book_buy_box(BookStore *store,Book book_infor,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::book_buy_box)
    , store(store)
    , book_infor(book_infor)
{
    ui->setupUi(this);
    // this->setMinimumHeight(120);
    // ui->spinBox->setReadOnly(true);
    ui->label_id_book->setText(QString::fromStdString(book_infor.get_id()));
    ui->label_title_book->setText(QString::fromStdString(book_infor.get_name()));
    ui->statusLabel->setText("In Stock ("+QString::number(book_infor.get_quantity())+")");




    // connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
    //         this, &book_buy_box ::updateStatusLabelColor);

    // 2. Thiết lập trạng thái màu ban đầu khi khởi tạo
    updateStatusLabelColor(this->book_infor.get_quantity());
}

book_buy_box::~book_buy_box()
{
    delete ui;
}
void book_buy_box::setBookInfo( Book b){
    this->book_infor=b;
    ui->label_id_book->setText(QString::fromStdString(b.get_id()));
    ui->label_title_book->setText(QString::fromStdString(b.get_name()));
    // ui->spinBox->setValue(b.get_quantity());
}
void book_buy_box::updateStatusLabelColor(int value)
{
    // Lấy widget QLabel (thay tên ui->statusLabel bằng tên thật của bạn)
    QLabel *statusLabel = ui->statusLabel;

    // Nếu giá trị lớn hơn 0, đặt màu xanh (Tồn kho)
    if (value >= 100) {
        statusLabel->setStyleSheet(
            "QLabel#statusLabel {"
            "   background-color: #A3E635;"  // Màu xanh dương
            "   color: #FFFFFF;"
            "   border-radius: 8px;"
            "   padding: 4px 8px;"
            "   border:none;"
            "}"
            );
    }
    // Nếu giá trị bằng 0, đặt màu đỏ (Hết hàng)
    else if ( value>1 && value <100) {
        statusLabel->setStyleSheet(
            "QLabel#statusLabel {"
            "   background-color: #FBBF24;"  // Màu đỏ
            "   color: #FFFFFF;"
            "   border-radius: 8px;"
            "   padding: 4px 8px;"
            "}"
            );
    }
    else {
        statusLabel->setStyleSheet(
            "QLabel#statusLabel {"
            "   background-color: #EF4444;;"  // Màu đỏ
            "   color: #FFFFFF;"
            "   border-radius: 8px;"
            "   padding: 4px 8px;"
            "}"
            );
    }
}


void book_buy_box::on_pushButton_3_clicked()
{
    book_show* Book_Show = new book_show(this->store);

    // Thiết lập cửa sổ modal và thông tin sách
    Book_Show->setModal(true);
    Book_Show->setBook_showInfo(this->book_infor);

    // Kết nối tín hiệu
    // connect(Book_Show, &book_show::book_show_changed, this, &bookbox::book_show_changed);
    QApplication::setQuitOnLastWindowClosed(false);
    Book_Show->setReadOnlyMode(true);
    // Mở cửa sổ modal
    Book_Show->exec();

    // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
    delete Book_Show;
}


void book_buy_box::on_pushButton_clicked()
{
    emit buy_book(this->book_infor);

}


void book_buy_box::on_pushButton_2_clicked()
{
    emit borrow_book(this->book_infor);
}

