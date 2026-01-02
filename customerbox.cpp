#include "customerbox.h"
#include "ui_customerbox.h"

customerbox::customerbox(BookStore *store,Customer customer_infor,string position,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::customerbox)
    ,store(store)
    ,customer_infor(customer_infor)
    ,position(position)
{
    ui->setupUi(this);
    this->setMinimumHeight(120);
    ui->label_id_customer->setText(QString::fromStdString(customer_infor.get_id()));
    ui->label_title_customer->setText(QString::fromStdString(customer_infor.get_name()));
    ui->label_phonenumber_customer->setText(QString::fromStdString(customer_infor.get_phone_number()));
    ui->label_gender_customer->setText(QString::fromStdString(customer_infor.get_gender()));
    ui->label_birthday_customer->setText(QString::fromStdString(customer_infor.get_birth_day().tostring()));
}

customerbox::~customerbox()
{
    delete ui;
}

void customerbox::on_pushButton_clicked()
{
    customer_show* Customer_show = new customer_show(this->store);

    // Thiết lập cửa sổ modal và thông tin sách
    Customer_show->setModal(true);
    Customer_show->Set_customer_show_infor(this->customer_infor);
    if(this->position=="EMP") Customer_show->setReadOnlyMode(true);
    // Kết nối tín hiệu
    connect(Customer_show, &customer_show::customer_show_changed, this, &customerbox::customer_show_changed);
    QApplication::setQuitOnLastWindowClosed(false);
    // Mở cửa sổ modal
    Customer_show->exec();

    // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
    delete Customer_show;
}


void customerbox::on_pushButton_2_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn nhập hàng ?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        this->store->remove_customer(this->customer_infor.get_id());
        emit customer_remove();
    }
    else {

    }
    // this->store->remove_customer(this->customer_infor.get_id());
    // emit customer_remove();
}

