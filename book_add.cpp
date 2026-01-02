#include "book_add.h"
#include "ui_book_add.h"
#include <QMessageBox>
// #include "book_dialog.h"
book_add::book_add(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::book_add)
    ,store(store)
{
    ui->setupUi(this);
    ui->date_book->setCalendarPopup(true);
}

book_add::~book_add()
{
    delete ui;
}

void book_add::on_pushButton_clicked()
{
    bool So_hay_chu;
    if(ui->lineEdit_title->text().toStdString()==""||ui->lineEdit_id->text().toStdString()==""||ui->lineEdit_author->text().toStdString()==""||
        ui->lineEdit_nxb->text().toStdString()==""/*||ui->lineEdit_count->text().toInt()==0||ui->lineEdit_price->text().toInt()==0*/)
    {
        QMessageBox::critical(this,"Error","Khong duoc de trong");
    }
    else if(ui->lineEdit_id->text().toInt()==0){
        QMessageBox::critical(this,"Error","Id sach khong duoc la chu hay la so 0");
    }
    else if(this->store->search_by_id_book(ui->lineEdit_id->text().toStdString())!=NULL){
        QMessageBox::critical(this,"Erorr","Id da ton tai");
    }

    else if(ui->lineEdit_count->text().toInt(&So_hay_chu)==0&&So_hay_chu==false)
    {
        QMessageBox::critical(this,"Erorr","So luong sach khong duoc de chu");
    }
    else if(ui->lineEdit_price->text().toInt()==0){
        QMessageBox::critical(this,"Error","Gia sach khong de chu hay so 0");
    }

    else{
        Book book_add(
            ui->lineEdit_id->text().toStdString(),
            ui->lineEdit_title->text().toStdString(),
            ui->lineEdit_author->text().toStdString(),
            ui->lineEdit_nxb->text().toStdString(),
            ui->lineEdit_price->text().toInt(),
            ui->lineEdit_count->text().toInt(),
            Date(ui->date_book->date().day(),
                 ui->date_book->date().month(),
                 ui->date_book->date().year())
            );
        this->store->add_book(book_add);
        emit bookadd();
        // emit bookadd(ui->lineEdit_id->text().toStdString(),book_add);
        // connect(manager, &book_ma::closeSignal, BookAdd, &book_add::onCloseSignal);
    }
}


void book_add::on_pushButton_2_clicked()
{
    close();
}
void book_add::onCloseSignal()
{
    close();
}

