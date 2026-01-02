#include "buy_box.h"
#include "ui_buy_box.h"

buy_box::buy_box(BookStore *store,Book book_infor,bool Is_buy,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::buy_box)
    , store(store)
    ,book_infor(book_infor)
    ,Is_buy(Is_buy)
{
    ui->setupUi(this);
    int amount=this->get_price();
    QLocale vietnameseLocale = QLocale(QLocale::Vietnamese, QLocale::Vietnam);
    QString formattedNumber = vietnameseLocale.toString((double)amount, 'f', 0)+" VND";

    if(this->get_status()){
        ui->label_price_book->setText(formattedNumber);
        // LỆNH 1: Khi giá trị spinBox thay đổi -> gọi update_buy_quantity
        connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
                this, &buy_box::update_buy_quantity);
    }
    else{
        ui->label_price_book->setText(formattedNumber);
        connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
                this, &buy_box::update_borrow_quantity);

    }
    ui->label_title_book->setText(QString::fromStdString(this->book_infor.get_name()));
    ui->spinBox->setValue(1);
    connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &buy_box::removeIfZero);
    connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &buy_box::reach_max);


    // m_unitPrice = book_infor.get_price();


    m_previousQuantity = ui->spinBox->value();/// khoi tao so luong

    // Kết nối QSpinBox::valueChanged với slot mới của bạn
    connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),/// khi so kuong thay doi thi tinh so tien tang/giam
            this, &buy_box::updatePriceDelta);

}

buy_box::~buy_box()
{
    delete ui;
}
void buy_box::increase_spinbox(){
    ui->spinBox->stepUp();
}
void buy_box::removeIfZero(int value)
{
    if (value == 0) {
        // 1. Gửi tín hiệu thông báo cho widget cha (nếu cần cập nhật tổng tiền)
        // emit itemRemoved(this->book_infor.get_id());

        // 2. Gọi deleteLater()
        // deleteLater() là cách an toàn nhất để xóa một QObject/QWidget,
        // đảm bảo việc xóa diễn ra sau khi tất cả các sự kiện Qt hiện tại được xử lý.
        this->deleteLater();
    }
}
void buy_box::reach_max(){
    if (ui->spinBox->value()>this->book_infor.get_quantity()){
        QMessageBox::critical(this,"Error","Vuot qua so sach cua quan");
        ui->spinBox->setValue(this->book_infor.get_quantity());
    }
}

void buy_box::on_pushButton_3_clicked()
{
    ui->spinBox->setValue(0);
    this->deleteLater();
}
void buy_box::updatePriceDelta(int new_quantity)/// tien tang/giam sau khi thay doi spinbox
{
    // 1. Tính toán sự thay đổi về số lượng
    int quantity_delta = new_quantity - this->m_previousQuantity;

    // 2. Tính toán sự chênh lệch tổng tiền
    int price_delta = quantity_delta * this->get_price();

    // 3. Cập nhật biến theo dõi cho lần thay đổi tiếp theo
    m_previousQuantity = new_quantity;

    // 4. Phát Signal chứa sự chênh lệch tổng tiền
    emit priceDeltaChanged(price_delta);

    // 5. (Tùy chọn) Cập nhật hiển thị tổng tiền cho buy_box này
    // ui->label_total->setText(QString::number(new_quantity * m_unitPrice));
}
void buy_box::update_buy_quantity(int new_quantity)/// tien tang/giam sau khi thay doi spinbox
{
    // 1. Tính toán sự thay đổi về số lượng
    int quantity_delta = new_quantity - this->m_previousQuantity;

    emit buy_quantity_changed(quantity_delta);

}
void buy_box::update_borrow_quantity(int new_quantity)/// tien tang/giam sau khi thay doi spinbox
{
    // 1. Tính toán sự thay đổi về số lượng
    int quantity_delta = new_quantity - this->m_previousQuantity;

    emit borrow_quantity_changed(quantity_delta);

}

