#include "customer_add.h"
#include "ui_customer_add.h"

customer_add::customer_add(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::customer_add)
    ,store(store)
{
    ui->setupUi(this);
    ui->dateEdit->setCalendarPopup(true);
}

customer_add::~customer_add()
{
    delete ui;
}

void customer_add::on_pushButton_clicked()
{
    if(ui->lineEdit_name->text().toStdString()==""||ui->lineEdit_id->text().toStdString()==""||ui->lineEdit_age->text().toStdString()==""||
        ui->lineEdit_address->text().toStdString()==""||ui->lineEdit_phone->text().toStdString()=="")
    {
        QMessageBox::critical(this,"Error","Khong duoc de trong");
        return;
    }
    else if(ui->radioButton_female->isChecked()==false&&ui->radioButton_male->isChecked()==false)
    {
        QMessageBox::critical(this,"Erorr","Hay chon gioi tinh");
        return;
    }
    else if(ui->lineEdit_id->text().toInt()!=0&&this->store->search_by_id_customer(ui->lineEdit_id->text().toStdString())!=NULL){
        QMessageBox::critical(this,"Erorr","Id da ton tai");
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

    else{
        string gender;
        if(ui->radioButton_male->isChecked()) gender="Nam";
        else gender="Nu";
        Customer customer_add(
            ui->lineEdit_name->text().toStdString(),
            ui->lineEdit_age->text().toInt(),
            Date(ui->dateEdit->date().day(),
                 ui->dateEdit->date().month(),
                 ui->dateEdit->date().year()),
            gender,
            ui->lineEdit_address->text().toStdString(),
            ui->lineEdit_phone->text().toStdString(),
            ui->lineEdit_id->text().toStdString());
        this->store->add_customer(customer_add);
        emit customeradd();
        // emit bookadd(ui->lineEdit_id->text().toStdString(),book_add);
        // connect(manager, &book_ma::closeSignal, BookAdd, &book_add::onCloseSignal);

    }
}


void customer_add::on_pushButton_2_clicked()
{
    close();
}

