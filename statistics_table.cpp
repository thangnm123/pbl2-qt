#include "statistics_table.h"
#include "ui_statistics_table.h"

statistics_table::statistics_table(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::statistics_table)
    ,store(store)
{
    ui->setupUi(this);
    ui->dateEdit->setCalendarPopup(true);
    ui->dateEdit->setDate(QDate::currentDate());
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, [this]() {
        // 1. Gọi hàm tính doanh thu với tham số "day"
        Reload_Statistics_Table();
        ui->pushButton_revenua_day->click();


    });
    ui->dateEdit->setDate(QDate::currentDate());
    Setup_statistic_table();
    setupRevenueChart();
    Set_low_quantity_book_to_Table(this->store->list_book_low_quantity());
    ui->list_low_book_quantity_TabWidget->verticalHeader()->setVisible(false);
    // Lấy đối tượng HeaderView của bảng
    QHeaderView *header = ui->list_low_book_quantity_TabWidget->horizontalHeader();

    // 1. Đặt độ rộng cố định bằng pixel
    ui->list_low_book_quantity_TabWidget->setColumnWidth(0, 40);
    ui->list_low_book_quantity_TabWidget->setColumnWidth(3, 40);
    ui->list_low_book_quantity_TabWidget->setColumnWidth(5, 100);


    // 2. ÉP CHẾ ĐỘ CỘT 0 LÀ FIXED
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    header->setSectionResizeMode(5, QHeaderView::Fixed);


    // 3. các cột khác chia đều không gian còn lại
    for (int i = 1; i < ui->list_low_book_quantity_TabWidget->columnCount(); ++i) {
        if(i==3||i==5)continue;
        header->setSectionResizeMode(i, QHeaderView::Stretch);
    }

}

statistics_table::~statistics_table()
{
    delete ui;
}
void statistics_table::Setup_statistic_table(){

    connect(ui->pushButton_revenua_day, &QPushButton::clicked, [=]() {
        updateRevenue_MenuSelection(ui->pushButton_revenua_day);
        SetUp_calculate_revenue("day");
    });
    connect(ui->pushButton_revenue_month, &QPushButton::clicked, [=]() {
        updateRevenue_MenuSelection(ui->pushButton_revenue_month);
        SetUp_calculate_revenue("month");

    });
    connect(ui->pushButton_revenue_year, &QPushButton::clicked, [=]() {
        updateRevenue_MenuSelection(ui->pushButton_revenue_year);
        SetUp_calculate_revenue("year");

    });
    ui->pushButton_revenua_day->clicked();
    /////
    connect(ui->pushButton_top_book, &QPushButton::clicked, [=]() {
        update_Top_List_MenuSelection(ui->pushButton_top_book);
        SetUp_Top_Book();

    });
    connect(ui->pushButton_top_customer, &QPushButton::clicked, [=]() {
        update_Top_List_MenuSelection(ui->pushButton_top_customer);
        SetUp_Top_Customer();

    });
    ui->pushButton_top_book->clicked();
}
void statistics_table::updateRevenue_MenuSelection(QPushButton *currentButton){
    // --- 1. RESET TẤT CẢ CÁC NÚT VỀ TRẠNG THÁI MẶC ĐỊNH ---
    // Tìm tất cả các QPushButton trong widget Sidebar
    QList<QPushButton *> menuButtons = ui->frame_revenue_menu->findChildren<QPushButton *>();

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
    ui->frame_revenue_menu->update(); // Hoặc repaint()
    // Tùy chọn: Đảm bảo nút này cũng kích hoạt trang tương ứng
    // (Lưu ý: Việc này đã được thực hiện trong hàm connect)
}
void statistics_table::update_Top_List_MenuSelection(QPushButton *currentButton){
    // --- 1. RESET TẤT CẢ CÁC NÚT VỀ TRẠNG THÁI MẶC ĐỊNH ---

    // Tìm tất cả các QPushButton trong widget Sidebar (
    QList<QPushButton *> menuButtons = ui->frame_TopList_menu->findChildren<QPushButton *>();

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
    ui->frame_TopList_menu->update(); // Hoặc repaint()

}
void statistics_table:: SetUp_calculate_revenue(string a){
    // QDate currentDate = QDate::currentDate();
    QDate currentDate = ui->dateEdit->date();

    QLocale vietnameseLocale = QLocale(QLocale::Vietnamese, QLocale::Vietnam);

    if(a=="day"){
        int amount=this->store->calculate_revenue_by_day(currentDate.day(),currentDate.month(),currentDate.year());
        QString formattedNumber = vietnameseLocale.toString((double)amount, 'f', 0)+" VND";
        ui->label_revenue->setText(formattedNumber);
    }
    else if(a=="month"){
        int amount=this->store->calculate_revenue_by_month(currentDate.month(),currentDate.year());
        QString formattedNumber = vietnameseLocale.toString((double)amount, 'f', 0)+" VND";
        ui->label_revenue->setText(formattedNumber);    }
    else if(a=="year"){
        int amount=this->store->calculate_revenue_by_year(currentDate.year());
        QString formattedNumber = vietnameseLocale.toString((double)amount, 'f', 0)+" VND";
        ui->label_revenue->setText(formattedNumber);
    }
}
void statistics_table::clearScrollArea(QVBoxLayout *layout)
{
    // Lấy layout chứa các bookbox
    // QVBoxLayout *layout = ui->verticalLayout_area_scroll;

    // Xoá từng phần tử trong layout
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();  // Xoá widget (bookbox)
        }
        delete child; // Xoá item khỏi layout
    }

    // Điều chỉnh lại kích thước cho gọn
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}
void statistics_table::SetUp_Top_Book(){
    clearScrollArea(ui->verticalLayout_top_book_customer);
    stack<Book*> books;
    stack<int> quantity;
    this->store->top_selling_books(books,quantity);


    while(!books.empty()){
        Book temp= *books.top();
        int temp2= quantity.top();
        Top_dialog *box = new Top_dialog(temp,temp2,this);

        ui->verticalLayout_top_book_customer->addWidget(box);
        books.pop();
        quantity.pop();

    }
        for (int i = 0; i < 3; ++i) {
            QLayoutItem *item = ui->verticalLayout_top_book_customer->itemAt(i);

            if (item && item->widget()) {
                QWidget *widget = item->widget();
                Top_dialog *box_jr = dynamic_cast<Top_dialog*>(widget);
                box_jr->Set_top_number(i+1);
            }
        }

}
void statistics_table::SetUp_Top_Customer(){
    clearScrollArea(ui->verticalLayout_top_book_customer);
    stack<Customer*> customers;
    stack<int> revenue;
    this->store->top_customers(customers,revenue);


    while(!customers.empty()){
        Customer temp= *customers.top();
        int temp2= revenue.top();

        Top_dialog *box = new Top_dialog(temp,temp2,this);

        ui->verticalLayout_top_book_customer->addWidget(box);
        customers.pop();
        revenue.pop();

    }
    for (int i = 0; i < 3; ++i) {
        QLayoutItem *item = ui->verticalLayout_top_book_customer->itemAt(i);

        if (item && item->widget()) {
            QWidget *widget = item->widget();
            Top_dialog *box_jr = dynamic_cast<Top_dialog*>(widget);
            box_jr->Set_top_number(i+1);
        }
    }
}
void statistics_table::setupRevenueChart() {

    // --- 1. CHUẨN BỊ DỮ LIỆU ĐỘNG ---
    QBarSet *setRevenue = new QBarSet("Doanh thu");

    // SỬA LỖI 1: Dùng QList<double> để lưu giá trị (126.0)
    QList<double> weeklyRevenueData;

    QDate today = ui->dateEdit->date();
    int currentDayOfWeek = today.dayOfWeek();

    // std::cout... (Giữ nguyên cho việc debug)

    for(int i=1;i<8;i++){
        QDate DayOfWeek = today.addDays(i - currentDayOfWeek);
        double currentRevenue = 0.0; // Khởi tạo biến double

        if(i<=currentDayOfWeek){
            int rawRevenue = this->store->calculate_revenue_by_day(DayOfWeek.day(),DayOfWeek.month(),DayOfWeek.year());

            // SỬA LỖI 2: Chia cho 1000.0 để kết quả là double, tránh làm tròn
            currentRevenue = (double)rawRevenue / 1000.0;

            // std::cout... (Giữ nguyên)
        }

        weeklyRevenueData.append(currentRevenue);
    }

    // SỬA LỖI 3: Thêm dữ liệu từ QList<double> vào QBarSet
    for (double revenue : weeklyRevenueData) {
        *setRevenue << revenue;
    }


    // --- 2. TẠO SERIES VÀ CHART (Giữ nguyên) ---
    QBarSeries *series = new QBarSeries();
    series->append(setRevenue);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("📊 Biểu đồ Doanh thu Tuần");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    // -----------------------------------------------------------------
    // --- 3. TRỤC X (NGÀY) - SỬ DỤNG CÁCH CỐ ĐỊNH ---
    // -----------------------------------------------------------------
    QStringList categories;
    categories << "T2" << "T3" << "T4" << "T5" << "T6" << "T7" << "CN";

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);

    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    // -----------------------------------------------------------------
    // --- 4. TRỤC Y (DOANH THU) - TỰ ĐỘNG ĐIỀU CHỈNH MAX Y ---
    // -----------------------------------------------------------------
    QValueAxis *axisY = new QValueAxis();

    // TÍNH TOÁN MAX Y TỰ ĐỘNG (Dựa trên dữ liệu đã chia)
    double max_revenue = 0.0;
    if (!weeklyRevenueData.isEmpty()) {
        max_revenue = *std::max_element(weeklyRevenueData.begin(), weeklyRevenueData.end());
    }

    // KHẮC PHỤC LỖI MAX Y CỐ ĐỊNH: Đặt Max Y có đệm 50%
    double maxY = max_revenue * 1.5;

    // Đảm bảo Max Y tối thiểu là 10.0 (Nếu tất cả doanh thu quá nhỏ)
    axisY->setMax(std::max(10.0, maxY));

    // Định dạng lại nhãn
    axisY->setTitleText("Doanh thu (Nghìn VNĐ)");
    axisY->setLabelFormat("%.0f");
    axisY->setMin(0);

    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(false);

    // --- 5. HIỂN THỊ TRONG UI (Giữ nguyên) ---
    if (ui->revenueChartContainer) {
        ui->revenueChartContainer->setChart(chart);
        ui->revenueChartContainer->setRenderHint(QPainter::Antialiasing);
    }
}
void statistics_table::Set_low_quantity_book_to_Table(stack<Book> temp){
    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);
    int totalTransactions = temp.size();

    QTableWidget *table = ui->list_low_book_quantity_TabWidget;

    table->setRowCount(totalTransactions);

    int row = 0;
    int stt = 1; // Khởi tạo STT

    while (!temp.empty()) {
        const Book &t = temp.top();

        // ... (Phần lấy dữ liệu Book giữ nguyên) ...

        // --- CỘT 0: SỐ THỨ TỰ (STT) ---
        QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(stt));
        sttItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, sttItem);

        // --- CỘT 1: Mã sách ---
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::fromStdString(t.get_id()));
        idItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 1, idItem);

        // Cột 2: Tên sách
        QTableWidgetItem *bookItem = new QTableWidgetItem(QString::fromStdString(t.get_name()));
        bookItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->setItem(row, 2, bookItem);

        // CỘT 3: Số lượng Tồn kho
        QTableWidgetItem *quantityItem = new QTableWidgetItem(QString::number(t.get_quantity()));
        quantityItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 3, quantityItem);


        // ----------------------------------------------------------------------
        // CỘT 4 (INDEX 4): TRẠNG THÁI (Sử dụng QLabel thay cho QTableWidgetItem)
        // ----------------------------------------------------------------------

        // Giả định logic kiểm tra số lượng thấp (Ví dụ: dưới 10 là Thấp, dưới 5 là Nguy Cấp)
        int quantity = t.get_quantity();
        QLabel *statusLabel = new QLabel();
        QString statusText;
        QString statusStyle;

        if (quantity < 10) {
            statusText = "Nguy Cấp";
            // Style Tag Nguy Cấp (Đỏ nhạt + Chữ đỏ)
            statusStyle = "background-color: #f8d7da; color: #721c24; border: 1px solid #f5c6cb; border-radius: 12px; padding: 3px 10px; font-weight: 600;";
        }
        else {
            statusText = "Thấp";
            // Style Tag Thấp (Vàng nhạt + Chữ vàng)
            statusStyle = "background-color: #fff3cd; color: #856404; border: 1px solid #ffeeba; border-radius: 12px; padding: 3px 10px; font-weight: 600;";
        }
        statusLabel->setText(statusText);
        statusLabel->setStyleSheet(statusStyle);
        statusLabel->setAlignment(Qt::AlignCenter);

        // BỌC LABEL VÀO LAYOUT ĐỂ CĂN GIỮA VÀ FILL CHIỀU CAO Ô
        QWidget *statusWidget = new QWidget();
        QHBoxLayout *statusLayout = new QHBoxLayout(statusWidget);

        // Quan trọng: Căn giữa QLabel trong ô
        statusLayout->addWidget(statusLabel, 0, Qt::AlignCenter);

        // Loại bỏ margin của layout để tag nằm giữa ô
        statusLayout->setContentsMargins(0, 0, 0, 0);

        // Gán Widget Status vào Cột 4 (Index 4)
        table->setCellWidget(row, 4, statusWidget);


        // ----------------------------------------------------------------------
        // CỘT 5 (INDEX 5): HÀNH ĐỘNG (Nút Nhập Hàng)
        // ----------------------------------------------------------------------

        QPushButton *addBookButton = new QPushButton("Nhập Hàng");

        // Đặt style cho nút Hành động (Màu xanh lá theo hình mẫu)
        addBookButton->setStyleSheet(
            "QPushButton { "
            "background-color: #28a745; color: white; border: none;"
            "border-radius: 6px; padding: 5px 5px; font-weight: 600;"
            "}"
            "QPushButton:hover { background-color: #218838; }"
            );

        // BỌC NÚT VÀO LAYOUT ĐỂ BUỘC NÓ FILL HẾT Ô
        QWidget *actionWidget = new QWidget();
        QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);

        actionLayout->addWidget(addBookButton);

        // QUAN TRỌNG: Loại bỏ margin và spacing mặc định
        actionLayout->setContentsMargins(0, 0, 0, 0);
        actionLayout->setSpacing(0);

        // Gán Widget Action vào Cột 5 (Index 5)
        table->setCellWidget(row, 5, actionWidget);
        Book_Show = new book_show(this->store);
        connect(addBookButton, &QPushButton::clicked, this, [=](){

            // **KIỂM TRA NULL TẠI ĐÂY**
            if (Book_Show == nullptr) {
                // Cần khởi tạo lại nếu nó bị xóa (nhưng tốt nhất là tránh xóa nó)
                // Ví dụ: Book_Show = new BookShowDialog(this);
                // HOẶC dùng Lựa chọn 2
                return;
            }

            // Phương thức setAttribute được gọi bên trong setModal(true)
            Book_Show->setModal(true);
            Book_Show->setBook_showInfo(t);
            Book_Show->Set_hide_or_show(false);
            Book_Show->setReadOnlyMode(true);

            Book_Show->exec();

            // Đừng delete Book_Show nếu nó là biến thành viên!
        });

        // ... (Phần Connect cho nút Nhập Hàng nếu có) ...


        row++;
        stt++; // Tăng STT cho hàng kế tiếp
        temp.pop();
    }
    table->resizeColumnsToContents();
}
void statistics_table::Reload_Statistics_Table(){
    Setup_statistic_table();
    setupRevenueChart();
    Set_low_quantity_book_to_Table(this->store->list_book_low_quantity());
    ui->list_low_book_quantity_TabWidget->verticalHeader()->setVisible(false);
    // Lấy đối tượng HeaderView của bảng
    QHeaderView *header = ui->list_low_book_quantity_TabWidget->horizontalHeader();

    // 1. Đặt độ rộng cố định bằng pixel
    ui->list_low_book_quantity_TabWidget->setColumnWidth(0, 40);
    ui->list_low_book_quantity_TabWidget->setColumnWidth(3, 40);
    ui->list_low_book_quantity_TabWidget->setColumnWidth(5, 100);


    // 2. ÉP CHẾ ĐỘ CỘT 0 LÀ FIXED
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    header->setSectionResizeMode(5, QHeaderView::Fixed);


    // 3. các cột khác chia đều không gian còn lại
    for (int i = 1; i < ui->list_low_book_quantity_TabWidget->columnCount(); ++i) {
        if(i==3||i==5)continue;
        header->setSectionResizeMode(i, QHeaderView::Stretch);
    }
}

