#include "employeebox.h"
#include "ui_employeebox.h"

employeebox::employeebox(BookStore *store,Employee employee_infor,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::employeebox)
    , store(store)
    , employee_infor(employee_infor)
{
    ui->setupUi(this);
    this->setMinimumHeight(120);
    ui->label_id_employee->setText(QString::fromStdString(employee_infor.get_id()));
    ui->label_name_employee->setText(QString::fromStdString(employee_infor.get_name()));
    ui->label_phonenumber_employee->setText(QString::fromStdString(employee_infor.get_phone_number()));
    ui->label_shift_employee->setText(QString::fromStdString(employee_infor.get_shift()));
    ui->label_gender_employee->setText(QString::fromStdString(employee_infor.get_gender()));
}

employeebox::~employeebox()
{
    delete ui;
}

void employeebox::on_pushButton_clicked()
{
    employee_show* Employee_Show = new employee_show(this->store);

    // Thiết lập cửa sổ modal và thông tin sách
    Employee_Show->setModal(true);
    Employee_Show->Set_employee_show_infor(this->employee_infor);

    // Kết nối tín hiệu
    connect(Employee_Show, &employee_show::employee_show_changed, this, &employeebox::employee_show_changed);
    QApplication::setQuitOnLastWindowClosed(false);
    // Mở cửa sổ modal
    Employee_Show->exec();

    // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
    delete Employee_Show;
}


void employeebox::on_pushButton_2_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn nhập hàng ?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        this->store->remove_employee(this->employee_infor.get_id());
        emit employee_remove();
    }
    else {

    }
    // this->store->remove_employee(this->employee_infor.get_id());
    // emit employee_remove();
}

