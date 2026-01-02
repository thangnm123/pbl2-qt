#include "employee_show.h"
#include "ui_employee_show.h"

employee_show::employee_show(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::employee_show)
    , store(store)
{
    ui->setupUi(this);
    connect(ui->lineEdit_id, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_address, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_age, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_name, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_phone, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_shift, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    // QDateEdit: Khi chọn ngày khác
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, [=](){ isEdited = true; });
    connect(ui->radioButton_male, &QRadioButton::toggled, this, [=]{ isEdited = true; });
    connect(ui->radioButton_female, &QRadioButton::toggled, this, [=]{ isEdited = true; });
}

employee_show::~employee_show()
{
    delete ui;
}
void employee_show::Set_employee_show_infor(Employee e){
    this->employee_id=e.get_id();
    ui->lineEdit_id->setText(QString::fromStdString(e.get_id()));
    ui->lineEdit_name->setText(QString::fromStdString(e.get_name()));
    ui->lineEdit_address->setText(QString::fromStdString(e.get_address().tostring()));
    ui->lineEdit_phone->setText(QString::fromStdString(e.get_phone_number()));
    ui->lineEdit_age->setText(QString::number(e.get_age()));
    ui->lineEdit_shift->setText(QString::fromStdString(e.get_shift()));
    if(e.get_gender()=="Nam") ui->radioButton_male->setChecked(true);
    else ui->radioButton_female->setChecked(true);
    // Date temp=e.get_nam_XB();
    ui->dateEdit->setCalendarPopup(true);

    ui->dateEdit->setDate(QDate(e.get_birth_day().year, e.get_birth_day().month, e.get_birth_day().day));
    // Ngày phát hành
    isEdited = false; // sau khi gọi setText() cho tất cả lineEdit
}

void employee_show::on_pushButton_clicked()
{
    if (isEdited)
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn thay đổi ?",
                                      QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            // Người dùng bấm Yes → thực hiện hành động
            if(this->store->search_by_id_employee(ui->lineEdit_id->text().toStdString())!=NULL&&ui->lineEdit_id->text().toStdString()!=this->employee_id){
                QMessageBox::critical(this,"Erorr","Id da ton tai");
                return;
            }
            else if(ui->radioButton_female->isChecked()==false&&ui->radioButton_male->isChecked()==false)
            {
                QMessageBox::critical(this,"Erorr","Hay chon gioi tinh");
                return;
            }
            else if(ui->lineEdit_id->text().toInt()==0){
                QMessageBox::critical(this,"Error","Id khong duoc la chu hay so 0");
                return;
            }
            else if(ui->lineEdit_age->text().toInt()==0){
                QMessageBox::critical(this,"Error","Tuoi khong duoc la chu hay so 0");
                return;
            }

            else if(ui->lineEdit_phone->text().toInt()==0){
                QMessageBox::critical(this,"Error","So dien thoai khong the la chu hay so 0");
                return;
            }
            string gender;
            if(ui->radioButton_male->isChecked()) gender="Nam";
            else gender="Nu";
            Employee *changed = this->store->search_by_id_employee(this->employee_id);
            changed->set_address(parse_address(ui->lineEdit_address->text().toStdString()));
            changed->set_age(ui->lineEdit_age->text().toInt());
            changed->set_birth_day(
                Date(ui->dateEdit->date().day(),
                     ui->dateEdit->date().month(),
                     ui->dateEdit->date().year()));
            changed->set_employee_id(ui->lineEdit_id->text().toStdString()) ;
            changed->set_gender(gender);
            changed->set_name( ui->lineEdit_name->text().toStdString());
            changed->set_phone_number(ui->lineEdit_phone->text().toStdString());
            changed->set_shift(ui->lineEdit_shift->text().toStdString());
            // Employee changed(
            //     ui->lineEdit_name->text().toStdString(),
            //     ui->lineEdit_age->text().toInt(),
            //     Date(ui->dateEdit->date().day(),
            //          ui->dateEdit->date().month(),
            //          ui->dateEdit->date().year()),
            //     gender,
            //     ui->lineEdit_address->text().toStdString(),
            //     ui->lineEdit_phone->text().toStdString(),
            //     ui->lineEdit_id->text().toStdString(),
            //     ui->lineEdit_shift->text().toStdString());
            // this->store->remove_employee(this->employee_id);
            // this->store->add_employee(changed);
            emit employee_show_changed(/*this->book_id,changed*/);
        } else {
            // Người dùng bấm No → bỏ qua
        }
    }
    else
    {
        QMessageBox::information(this, "Thông báo", "Không có thay đổi nào.");
    }

    accept(); // đóng dialog
}


void employee_show::on_pushButton_2_clicked()
{
    close();
}

