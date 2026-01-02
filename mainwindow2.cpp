#include "mainwindow2.h"
#include "ui_mainwindow2.h"

MainWindow2::MainWindow2(BookStore *store,string emp_id,string position,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow2)
    ,store(store)
    ,position(position)
    ,emp_id(emp_id)
{
    ui->setupUi(this);
    SetUpPages(store);
    // Book_Dialog *bookPage= new Book_Dialog(this)
    SetcolorIcon();


    setupAccountMenuTable();
    ui->tableWidget->setVisible(false);
    ui->label->setText(QString::fromStdString(this->store->search_by_id_employee(emp_id)->get_name())+"(ID: "+QString::fromStdString(this->emp_id)+")");
    ui->label_2->setText("Shift: "+QString::fromStdString(this->store->search_by_id_employee(emp_id)->get_shift()));
}

MainWindow2::~MainWindow2()
{
    delete ui;
}
void MainWindow2::closeEvent(QCloseEvent *event)
{
    // Quan trọng: Gọi deleteLater() để hủy đối tượng sau khi đóng.
    // Việc này sẽ phát ra tín hiệu QObject::destroyed.
    this->deleteLater();

    // Tiếp tục sự kiện đóng
    QMainWindow::closeEvent(event);
}
void MainWindow2::SetUpPages(BookStore *store){
    Book_Dialog = new book_dialog(store,this->position,this);
    Employee_Dialog = new employee_dialog(store,this);
    Customer_Dialog = new customer_dialog(store,this->position,this);
    Buy_Dialog = new buy_dialog(store,this);
    Statistics_Table_Dialog = new statistics_table(store,this);
    Transaction_All_Dialog = new transaction_all_dialog(store,this);

    int book_Index = ui->stackedWidget->addWidget(Book_Dialog);
    int employee_Index = ui->stackedWidget->addWidget(Employee_Dialog);
    int customer_Index = ui->stackedWidget->addWidget(Customer_Dialog);
    int buy_Index = ui->stackedWidget->addWidget(Buy_Dialog);
    int statistics_table_Index = ui->stackedWidget->addWidget(Statistics_Table_Dialog);
    int transaction_all_Index = ui->stackedWidget->addWidget(Transaction_All_Dialog);
    // ui->stackedWidget->setCurrentIndex(book_Index);


    connect(ui->bookButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(book_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->bookButton);
        Book_Dialog->Reload_Book_Dialog();
    });
    connect(ui->customerButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(customer_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->customerButton);
    });
    connect(ui->employeeButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(employee_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->employeeButton);
    });
    connect(ui->buyButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(buy_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->buyButton);
    });
    connect(ui->statisticButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(statistics_table_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->statisticButton);
        Statistics_Table_Dialog->Reload_Statistics_Table();
    });
    connect(ui->transactionButton, &QPushButton::clicked, [=]() {
        ui->stackedWidget->setCurrentIndex(transaction_all_Index); // Chuyển đến trang Book
        updateMenuSelection(ui->transactionButton);
        Transaction_All_Dialog->Reload_Transacton_All_Dialog();
    });
    if(this->position=="EMP"){
        ui->employeeButton->hide();
        ui->statisticButton->hide();
    }
    ui->bookButton->click();
}
// mainwindow.cpp

void MainWindow2::updateMenuSelection(QPushButton *currentButton)
{
    // --- 1. RESET TẤT CẢ CÁC NÚT VỀ TRẠNG THÁI MẶC ĐỊNH ---

    // Tìm tất cả các QPushButton trong widget Sidebar (Giả sử tên là sidebarFrame)
    QList<QPushButton *> menuButtons = ui->sidebarFrame->findChildren<QPushButton *>();

    foreach (QPushButton *button, menuButtons) {
        // Đặt thuộc tính 'active' về false
        button->setProperty("active", false);

        // Buộc cập nhật style để loại bỏ style Active cũ
        button->style()->unpolish(button);
        button->style()->polish(button);
    }

    // --- 2. THIẾT LẬP NÚT HIỆN TẠI (CURRENT BUTTON) LÀ ACTIVE ---

    // Đặt thuộc tính 'active' của nút vừa được bấm thành true
    currentButton->setProperty("active", true);

    // Buộc cập nhật style để áp dụng style ACTIVE mới
    currentButton->style()->unpolish(currentButton);
    currentButton->style()->polish(currentButton);

    // Tùy chọn: Đảm bảo nút này cũng kích hoạt trang tương ứng
    // (Lưu ý: Việc này đã được thực hiện trong hàm connect)
}

void MainWindow2::on_pushButton_clicked()
{
    close();
}
QIcon MainWindow2::recolorIcon(const QIcon &icon, const QColor &color, const QSize &size)
{
    QPixmap originalPixmap = icon.pixmap(size);
    QPainter painter(&originalPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(originalPixmap.rect(), color);
    painter.end();
    return QIcon(originalPixmap);
}
void MainWindow2::SetcolorIcon(){
    // QIcon book_icon = ui->bookButton->icon();
    // QIcon customer_icon = ui->customerButton->icon();
    // QIcon employee_icon = ui->employeeButton->icon();
    // QIcon buy_icon = ui->buyButton->icon();
    // QIcon statistic_icon =ui->statisticButton->icon();
    // QIcon transaction_icon = ui->transactionButton->icon();
    // QIcon blackicon1 = recolorIcon(book_icon, QColor("#606060"), QSize(32, 32));
    // QIcon blackicon2 = recolorIcon(customer_icon, QColor("#606060"), QSize(32, 32));
    // QIcon blackicon3 = recolorIcon(employee_icon, QColor("#606060"), QSize(32, 32));
    // QIcon blackicon4 = recolorIcon(buy_icon, QColor("#606060"), QSize(32, 32));
    // QIcon blackicon = recolorIcon(transaction_icon, QColor("#606060"), QSize(32, 32));
    // QIcon blackicon5  = recolorIcon(statistic_icon, QColor("#606060"), QSize(32, 32));

    // ui->bookButton->setIcon(blackicon1);
    // ui->customerButton->setIcon(blackicon2);
    // ui->employeeButton->setIcon(blackicon3);
    // ui->buyButton->setIcon(blackicon4);
    // ui->transactionButton->setIcon(blackicon);
    // ui->statisticButton->setIcon(blackicon5);


    QIcon originalIcon = ui->pushButton->icon();

    // Tạo Icon màu Xanh Lá
    // Thêm đối số thứ 3 (Kích thước Icon của bạn)
    QIcon redicon = recolorIcon(originalIcon, QColor("#D32F2F"), QSize(32, 32));
    // Đổi Icon
    ui->pushButton->setIcon(redicon);
}
void MainWindow2::setupAccountMenuTable()
{
    // Bắt buộc: Đảm bảo bảng có 4 hàng và 1 cột
    ui->tableWidget->setRowCount(3);
    ui->tableWidget->setColumnCount(1);
    // --- Nút 2: Thông tin cá nhân (Row 1) ---
    QPushButton *btnInfo = new QPushButton("Thông tin cá nhân", ui->tableWidget);
    ui->tableWidget->setCellWidget(0, 0, btnInfo);
    connect(btnInfo, &QPushButton::clicked, this, [=]() {
        handleMenuButtonClicked(0, "info");
    });
    // --- Nút 3: Đổi mật khẩu (Row 2) ---
    QPushButton *btnPassword = new QPushButton("Đổi mật khẩu", ui->tableWidget);
    ui->tableWidget->setCellWidget(1, 0, btnPassword);
    connect(btnPassword, &QPushButton::clicked, this, [=]() {
        handleMenuButtonClicked(1, "password");
    });
    // --- Nút 4: Quit (Row 3) ---
    QPushButton *btnLogout = new QPushButton("Quit", ui->tableWidget);
    btnLogout->setStyleSheet("background-color: #dc3545; color: white;"); // Màu đỏ
    ui->tableWidget->setCellWidget(2, 0, btnLogout);
    connect(btnLogout, &QPushButton::clicked, this, [=]() {
        handleMenuButtonClicked(2, "logout");
    });

    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->resizeRowsToContents();
}
void MainWindow2::handleMenuButtonClicked(int row, const QString& actionType)
{

    if (actionType == "avatar")
    {
        QMessageBox::information(this, "Action", "Mở cửa sổ chọn ảnh đại diện.");
    }
    else if (actionType == "info")
    {
        employee_show* Employee_Show = new employee_show(this->store);
        Employee_Show->setModal(true);
        Employee_Show->Set_employee_show_infor(*this->store->search_by_id_employee(this->emp_id));
        QApplication::setQuitOnLastWindowClosed(false);
        Employee_Show->exec();
        delete Employee_Show;
    }
    else if (actionType == "password")
    {
        change_password* Change_Password = new change_password(this->store,this->emp_id);
        Change_Password->setModal(true);
        QApplication::setQuitOnLastWindowClosed(false);
        Change_Password->exec();
        delete Change_Password;
    }
    else if (actionType == "logout")
    {
        if (QMessageBox::question(this, "Xác nhận", "Bạn có chắc chắn muốn thoát?",
                                  QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
        {
            this->close();
        }
    }
}

void MainWindow2::on_pushButton_7_clicked()
{
    ui->tableWidget->setVisible(this->menu); // Đảm bảo ẩn ban đầu
    this->menu=!this->menu;
}




