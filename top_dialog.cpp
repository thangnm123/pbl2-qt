#include "top_dialog.h"
#include "ui_top_dialog.h"

Top_dialog::Top_dialog(Book book_infor,int quantity,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_dialog)
    , book_infor(book_infor)
    , quantity(quantity)
{
    ui->setupUi(this);
    this->setMinimumHeight(120);
    Set_Top_Book();

}
Top_dialog::Top_dialog(Customer cus_infor,int revenue,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_dialog)
    ,cus_infor(cus_infor)
    , revenue(revenue)
{
    ui->setupUi(this);
    this->setMinimumHeight(120);
    Set_Top_Customer();

}

Top_dialog::~Top_dialog()
{
    delete ui;
}
void Top_dialog::Set_Top_Book(){
    ui->label_author_book->setText(QString::fromStdString(book_infor.get_author_name()));
    ui->label_title_book->setText(QString::fromStdString(book_infor.get_name()));
    ui->label_quantity->setText(QString::number(quantity));
    ui->label_top_number->hide();
}
void Top_dialog::Set_Top_Customer(){
    QLocale vietnameseLocale = QLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int amount=this->revenue;
    QString formattedNumber = vietnameseLocale.toString((double)amount, 'f', 0)+" VND";
    ui->label_revenue->setText(formattedNumber);
    ui->label_phone_customer->setText(QString::fromStdString(cus_infor.get_phone_number()));
    ui->label_title_book->setText(QString::fromStdString(cus_infor.get_name()));
    ui->label_revenue->setText(formattedNumber);
    ui->label_top_number->hide();
}
void Top_dialog::Set_top_number(int top){
    if(top==1){
        ui->label_top_number->show();
    }
    else if(top==2){
        ui->label_top_number->show();
        ui->label_top_number->setText("2");
        ui->label_top_number->setStyleSheet
            (
             " min-width: 40px;"
             " max-width: 40px;"
             "min-height: 40px;"
             "max-height: 40px;"
            "background-color: qlineargradient(x1: 0, y1: 0, x2: 1, y2: 1,stop: 0 #EBEBEB,stop: 0.5 #C0C0C0,  stop: 1 #A9A9A9);"
            "qproperty-alignment: AlignCenter;"
             "border-radius: 20px;"
             "color: white;"
             "font-size:16pt;"
             "border:none; "
            );
    }
    else if(top==3){
        ui->label_top_number->show();
        ui->label_top_number->setText("3");
        ui->label_top_number->setStyleSheet
            (
                " min-width: 40px;"
                " max-width: 40px;"
                "min-height: 40px;"
                "max-height: 40px;"
                "background-color: qlineargradient(x1: 0, y1: 0, x2: 1, y2: 1,stop: 0 #CD7F32,stop: 0.5 #B87333,stop: 1 #8B4513);"
                "qproperty-alignment: AlignCenter;"
                "border-radius: 20px;"
                "color: white;"
                "font-size:16pt;"
                "border:none; "
                );
    }
}
