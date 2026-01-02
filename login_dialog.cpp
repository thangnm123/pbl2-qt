#include "login_dialog.h"
#include "ui_login_dialog.h"

login_dialog::login_dialog(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::login_dialog)
    , store(store)
{
    ui->setupUi(this);
}

login_dialog::~login_dialog()
{
    delete ui;
}

void login_dialog::on_pushButton_clicked()
{
    string username = ui->lineEdit_username->text().toStdString();
    string password = ui->lineEdit_password->text().toStdString();

    if (ui->lineEdit_username->text().isEmpty() || ui->lineEdit_password->text().isEmpty()) {
        QMessageBox::critical(this,"Lỗi","Tài khoản hoặc mật khẩu không được để trống");
        return;
    }



    string position = "";
    string employee_id = "";

    position = username.substr(0, 3); // Bắt đầu từ 0, lấy 3 ký tự ("EMP")
    size_t id_length = username.length();
    if(id_length <3){
        QMessageBox::critical(this,"Error","Khong tim thay tai khoan");
        return;
    }
    if((username[0] != 'E' && username[0] != 'A')
        || (username[1] != 'M' && username[1] != 'D')
        || (username[2] != 'P' && username[2] != 'M')){
        QMessageBox::critical(this,"Error","Khong tim thay tai khoan");
        return;
    }
    for(int i = 3 ; i < id_length ; i++){
        if(username[i] < '0' || username[i] > '9'){
            QMessageBox::critical(this,"Error","Khong tim thay tai khoan");
            return ;
        }
    }
    employee_id = username.substr(3);

    Employee *temp=this->store->search_by_id_employee(employee_id);
    if(temp==NULL||(position!="EMP"&&position!="ADM")){
        QMessageBox::critical(this,"Error","Khong tim thay tai khoan trong he thong");


        return;
    }
    else if(password!=temp->get_password()){
        QMessageBox::critical(this,"Error","Sai mat khau");

        return;
    }
    this->hide();

    // 2. Khởi tạo MainWindow
    Main_Window = new MainWindow2(store,employee_id,position);
    // 3. Kết nối tín hiệu hủy đối tượng (DESTROYED)
    connect(Main_Window, &QObject::destroyed, this, [=]() {
        // Chỉ chạy khi Main_Window bị xóa

        // a. Hiển thị lại cửa sổ đăng nhập
        this->show();

        // b. (Tùy chọn) Đảm bảo con trỏ được đặt về nullptr để tránh sử dụng con trỏ đã bị hủy (dangling pointer)
        Main_Window = nullptr;

        // KHÔNG cần gọi deleteLater() ở đây, vì Main_Window đã bị hủy rồi.
    });
    QApplication::setQuitOnLastWindowClosed(false);

    // 4. Hiển thị cửa sổ chính
    Main_Window->show();
}

void login_dialog::on_pushButton_4_clicked()
{
    close();
}

