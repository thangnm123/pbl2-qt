#include "book_show.h"
#include "ui_book_show.h"
#include "book.h"
#include<QDate>
#include<QMessageBox>
book_show::book_show(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::book_show)
    ,store(store)
{
    ui->setupUi(this);
    setWindowTitle("Book Detail");
    // QLineEdit: Khi gõ text mới
    connect(ui->lineEdit, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_2, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_3, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_4, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_5, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_6, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    // QDateEdit: Khi chọn ngày khác
    connect(ui->date_book, &QDateEdit::dateChanged, this, [=](){ isEdited = true; });
    Set_hide_or_show(true);


}

book_show::~book_show()
{
    delete ui;
}
void book_show::setBook_showInfo( Book b)
{
    set_bookshow_id(b.get_id());
    // Gán giá trị cho các QLineEdit và QDateEdit trong UI
    ui->lineEdit->setText(QString::fromStdString(b.get_name()));
    ui->lineEdit_2->setText(QString::fromStdString(b.get_id()));      // Author
    ui->lineEdit_3->setText(QString::fromStdString(b.get_author_name()));   // NXB
    ui->lineEdit_4->setText(QString::fromStdString(b.get_NXB()));       // Thể loại
    ui->lineEdit_5->setText(QString::number(b.get_price()));        // ISBN
    ui->lineEdit_6->setText(QString::number(b.get_quantity()));       // Giá
    Date temp=b.get_nam_XB();
    ui->date_book->setCalendarPopup(true);

    ui->date_book->setDate(QDate(temp.year, temp.month, temp.day));
    // Ngày phát hành
    isEdited = false; // sau khi gọi setText() cho tất cả lineEdit

}

void book_show::on_pushButton_clicked()
{
    bool So_hay_chu;

    if(this->nhap_hang==false){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn nhập hàng ?",
                                      QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            int increa= ui->spinBox->value();
            increa+=ui->lineEdit_6->text().toInt();
            this->store->search_by_id_book(this->book_id)->set_quantity(increa);
            close();
        }
        else {

        }
        return;
    }
    else if(this->read_only==true){
        close();
    }
    else if (isEdited)
    {

        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn thay đổi ?",
                                      QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            // Người dùng bấm Yes → thực hiện hành động
            if(ui->lineEdit_2->text().toInt()==0){
                QMessageBox::critical(this,"Error","Id sach khong duoc la chu hay la so 0");
                return;
            }
            else if(this->store->search_by_id_book(ui->lineEdit_2->text().toStdString())!=NULL&&ui->lineEdit_2->text().toStdString()!=this->book_id){
                QMessageBox::critical(this,"Erorr","Id da ton tai");
                return;
            }

            else if(ui->lineEdit_6->text().toInt(&So_hay_chu)==0&&So_hay_chu==false)
            {
                QMessageBox::critical(this,"Erorr","So luong sach khong duoc de chua ");
                return;
            }
            // int soluong=ui->lineEdit_5->text().toInt(&So_hay_chu);
            else if(ui->lineEdit_5->text().toInt()==0){
                QMessageBox::critical(this,"Error","Gia sach khong de chu hay so 0");
                return;
            }
            Book *changed= this->store->search_by_id_book(this->book_id);
            changed->set_author_name(ui->lineEdit_3->text().toStdString());
            changed->set_book_id(ui->lineEdit_2->text().toStdString());
            changed->set_nam_XB(
                     Date(ui->date_book->date().day(),
                     ui->date_book->date().month(),
                     ui->date_book->date().year())
                );
            changed->set_NXB(ui->lineEdit_4->text().toStdString());
            changed->set_price(ui->lineEdit_5->text().toInt());
            changed->set_quantity(ui->lineEdit_6->text().toInt());
            changed->set_title(ui->lineEdit->text().toStdString());
            // Book changed(
            //     ui->lineEdit_2->text().toStdString(),
            //     ui->lineEdit->text().toStdString(),
            //     ui->lineEdit_3->text().toStdString(),
            //     ui->lineEdit_4->text().toStdString(),
            //     ui->lineEdit_5->text().toInt(),
            //     ui->lineEdit_6->text().toInt(),
            //     Date(ui->date_book->date().day(),
            //          ui->date_book->date().month(),
            //          ui->date_book->date().year())
            //     );
            // this->store->remove_book(this->book_id);
            // this->store->add_book(changed);
            emit book_show_changed(/*this->book_id,changed*/);
        } else {
            // Người dùng bấm No → bỏ qua
        }
    }
    else
    {
        QMessageBox::information(this, "Thông báo", "Không có thay đổi nào.");
    }

    QDialog::close(); // đóng dialog

}
void book_show::setReadOnlyMode(bool read_only)
{
    ui->lineEdit->setReadOnly(read_only);
    ui->lineEdit_2->setReadOnly(read_only);
    ui->lineEdit_3->setReadOnly(read_only);
    ui->lineEdit_4->setReadOnly(read_only);
    ui->lineEdit_5->setReadOnly(read_only);
    ui->lineEdit_6->setReadOnly(read_only);
    ui->date_book->setReadOnly(read_only);
    this->read_only=true;
}


void book_show::on_pushButton_2_clicked()
{
    close();
}
void book_show::Set_hide_or_show(bool check){
    if(check==true){
    ui->pushButton_increa->hide();
    ui->pushButton_decrea->hide();
    ui->spinBox->hide();
    this->nhap_hang=true;
    }
    else{
        ui->pushButton_increa->show();
        ui->pushButton_decrea->show();
        ui->spinBox->show();
        this->nhap_hang=false;
    }
}

