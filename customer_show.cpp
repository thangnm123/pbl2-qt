#include "customer_show.h"
#include "ui_customer_show.h"

customer_show::customer_show(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::customer_show)
    ,store(store)

{
    ui->setupUi(this);
    // setReadOnlyMode(this->read_only);
    connect(ui->lineEdit_id, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_address, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_age, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_name, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    connect(ui->lineEdit_phone, &QLineEdit::textEdited, this, [=](){ isEdited = true; });
    // QDateEdit: Khi chọn ngày khác
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, [=](){ isEdited = true; });
    connect(ui->radioButton_male, &QRadioButton::toggled, this, [=]{ isEdited = true; });
    connect(ui->radioButton_female, &QRadioButton::toggled, this, [=]{ isEdited = true; });
}

customer_show::~customer_show()
{
    delete ui;
}
void customer_show::Set_customer_show_infor(Customer e){
    this->customer_id=e.get_id();
    ui->lineEdit_id->setText(QString::fromStdString(e.get_id()));
    ui->lineEdit_name->setText(QString::fromStdString(e.get_name()));
    ui->lineEdit_address->setText(QString::fromStdString(e.get_address().tostring()));
    ui->lineEdit_phone->setText(QString::fromStdString(e.get_phone_number()));
    ui->lineEdit_age->setText(QString::number(e.get_age()));
    if(e.get_gender()=="Nam") ui->radioButton_male->setChecked(true);
    else ui->radioButton_female->setChecked(true);
    // Date temp=e.get_nam_XB();
    ui->dateEdit->setCalendarPopup(true);

    ui->dateEdit->setDate(QDate(e.get_birth_day().year, e.get_birth_day().month, e.get_birth_day().day));
    // Ngày phát hành
    isEdited = false; // sau khi gọi setText() cho tất cả lineEdit
}

void customer_show::on_pushButton_clicked()
{
    if(this->read_only==true){
        close();
    }
    else if (isEdited)
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn thay đổi ?",
                                      QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            // Người dùng bấm Yes → thực hiện hành động
            if(this->store->search_by_id_customer(ui->lineEdit_id->text().toStdString())!=NULL&&ui->lineEdit_id->text().toStdString()!=this->customer_id){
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
            Customer *changed = this->store->search_by_id_customer(this->customer_id);
            changed->set_address(parse_address(ui->lineEdit_address->text().toStdString()));
            changed->set_age(ui->lineEdit_age->text().toInt());
            changed->set_birth_day(
                Date(ui->dateEdit->date().day(),
                ui->dateEdit->date().month(),
                ui->dateEdit->date().year()));
            changed->set_customer_id( ui->lineEdit_id->text().toStdString());
            changed->set_gender(gender);
            changed->set_name( ui->lineEdit_name->text().toStdString());
            changed->set_phone_number(ui->lineEdit_phone->text().toStdString());

            // Customer changedaa(
            //     ui->lineEdit_name->text().toStdString(),
            //     ui->lineEdit_age->text().toInt(),
            //     Date(ui->dateEdit->date().day(),
            //          ui->dateEdit->date().month(),
            //          ui->dateEdit->date().year()),
            //     gender,
            //     ui->lineEdit_address->text().toStdString(),
            //     ui->lineEdit_phone->text().toStdString(),
            //     ui->lineEdit_id->text().toStdString());
            // this->store->remove_customer(this->customer_id);
            // this->store->add_customer(changed);
            emit customer_show_changed();/*this->book_id,changed*/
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
void customer_show::setReadOnlyMode(bool read_only)
{
    ui->lineEdit_address->setReadOnly(read_only);
    ui->lineEdit_age->setReadOnly(read_only);
    ui->lineEdit_id->setReadOnly(read_only);
    ui->lineEdit_name->setReadOnly(read_only);
    ui->lineEdit_phone->setReadOnly(read_only);
    ui->dateEdit->setReadOnly(read_only);
    ui->radioButton_female->setEnabled(!read_only);
    ui->radioButton_male->setEnabled(!read_only);

    this->read_only=true;
}



void customer_show::on_pushButton_3_clicked()
{
    // Tạo đối tượng book_show như một con trỏ
    customer_history_dialog* Customer_History_Show = new customer_history_dialog(this->store,this->get_customer_id());
    // std::cout<<this->get_customer_id();

    // Thiết lập cửa sổ modal và thông tin sách
    Customer_History_Show->setModal(true);
    // Book_Show->setBook_showInfo(this->book_infor);

    // Kết nối tín hiệu
    // connect(Book_Show, &book_show::book_show_changed, this, &bookbox::book_show_changed);
    QApplication::setQuitOnLastWindowClosed(false);
    // Mở cửa sổ modal
    Customer_History_Show->exec();

    // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
    delete Customer_History_Show;
}


void customer_show::on_pushButton_2_clicked()
{
    close();
}

