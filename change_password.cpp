#include "change_password.h"
#include "ui_change_password.h"

change_password::change_password(BookStore *store,string emp_id,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::change_password)
    , store(store)
    ,emp_id(emp_id)
{
    ui->setupUi(this);
}

change_password::~change_password()
{
    delete ui;
}
void change_password::Change_Password(){
    string text1=ui->lineEdit_name->text().toStdString();
    string text2=ui->lineEdit_name_2->text().toStdString();
    string text3=ui->lineEdit_name_3->text().toStdString();
    if(text1==""||text2==""||text3==""){
        QMessageBox::critical(this,"Error","Khong duoc de trong");

    }
    else if(text2!=text3){
        QMessageBox::critical(this,"Error","Xac nhan mat khau khong dung");

    }
    else if(text1!=this->store->search_by_id_employee(this->emp_id)->get_password()){
        QMessageBox::critical(this,"Error","Mat khau hien tai khong dung");

    }
    else {
        this->store->search_by_id_employee(this->emp_id)->set_password(text2);
        QMessageBox::information(this,"Success","Mat khau da thay doi thanh cong");
        close();
    }
}

void change_password::on_pushButton_clicked()
{
    Change_Password();

}


void change_password::on_pushButton_2_clicked()
{
    close();
}

