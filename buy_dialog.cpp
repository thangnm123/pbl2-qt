#include "buy_dialog.h"
#include "ui_buy_dialog.h"
buy_dialog::buy_dialog(BookStore *store,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::buy_dialog)
    ,store(store)
{
    ui->setupUi(this);
    QVBoxLayout *layout = ui->verticalLayout_area_scroll_buy_dialog;// ten cua layout cua area scroll de no in ra cai layout no
    display_qt(layout,true);
    Set_Up_Buy_Dialog();
    ui->pushButton_Buy->clicked();




}

buy_dialog::~buy_dialog()
{
    delete ui;
}
void buy_dialog:: Set_Up_Buy_Dialog(){
    ui->verticalLayout_buy->addStretch();
    ui->verticalLayout_borrow->addStretch();

    QLocale vietnamLocale(QLocale::Vietnamese, QLocale::Vietnam);// QLocale systemLocale = QLocale::system();
    ui->spinBox_cost->setLocale(vietnamLocale);// 2. Áp dụng Locale vào SpinBox
    ui->spinBox_cost->setGroupSeparatorShown(true);// 3. Bật dấu phân cách nhóm (dấu phân cách nghìn)
    ui->spinBox_cost->setSuffix(" VND");
    ui->spinBox_cost->setReadOnly(true);
    ui->stackedWidget->setCurrentIndex(0);
    //////
    connect(ui->pushButton_Buy, &QPushButton::clicked, [=]() {
        update_Cart_MenuSelection(ui->pushButton_Buy);
    });
    connect(ui->pushButton_Borrow, &QPushButton::clicked, [=]() {
        update_Cart_MenuSelection(ui->pushButton_Borrow);
    });

}
void buy_dialog::update_Cart_MenuSelection(QPushButton *currentButton){
    // Tìm tất cả các QPushButton trong widget Sidebar
    QList<QPushButton *> menuButtons = ui->frame_Cart->findChildren<QPushButton *>();

    foreach (QPushButton *button, menuButtons) {
        // Đặt thuộc tính 'active' về false
        button->setProperty("active", false);
        // Buộc cập nhật style để loại bỏ style Active cũ
        button->style()->unpolish(button);
        button->style()->polish(button);
    }
    // Đặt thuộc tính 'active' của nút vừa được bấm thành true
    currentButton->setProperty("active", true);
    // Buộc cập nhật style để áp dụng style ACTIVE mới
    currentButton->style()->unpolish(currentButton);
    currentButton->style()->polish(currentButton);
    ui->frame_Cart->update(); // Hoặc repaint()
    // Tùy chọn: Đảm bảo nút này cũng kích hoạt trang tương ứng

}

void buy_dialog::bst_display_qt(Node<Book> *bucket, QVBoxLayout *layout,bool ASC) {

    if (bucket == nullptr) return;
    // duyệt trái
    if(ASC){
    bst_display_qt(bucket->left, layout,ASC);

    // tạo widget mới và thêm vào layout
    book_buy_box *box = new book_buy_box(this->store,bucket->value,this);
    layout->addWidget(box);
    connect(box, &book_buy_box::buy_book, this, [=](Book book_infor) {
        bool bookFound = false;

        for (int i = 0; i < ui->verticalLayout_buy->count(); ++i) {
            QLayoutItem *item = ui->verticalLayout_buy->itemAt(i);

            if (item && item->widget()) {
                QWidget *widget = item->widget();
                buy_box *box_jr = dynamic_cast<buy_box*>(widget);
                if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==true) {
                    box_jr->increase_spinbox();
                    bookFound = true;
                    break; // Thoát vòng lặp ngay khi tìm thấy
                }
            }
        }

        // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
        if (!bookFound) {
            buy_box *buybox = new buy_box(this->store, book_infor,true);
            connect(buybox, &buy_box::priceDeltaChanged,
                    this, &buy_dialog::updateBasketTotal);
            connect(buybox, &buy_box::buy_quantity_changed,
                    this, &buy_dialog::update_buy_quantity);
            ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
            update_buy_quantity(1);
            ui->verticalLayout_buy->insertWidget(0, buybox);

        }

    });
    connect(box, &book_buy_box::borrow_book, this, [=](Book book_infor) {////an nut buy

        bool bookFound = false;

        for (int i = 0; i < ui->verticalLayout_borrow->count(); ++i) {
            QLayoutItem *item = ui->verticalLayout_borrow->itemAt(i);

            if (item && item->widget()) {
                QWidget *widget = item->widget();
                buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==false) {
                    box_jr->increase_spinbox();
                    bookFound = true;
                    break; // Thoát vòng lặp ngay khi tìm thấy
                }
            }
        }

        // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
        if (!bookFound) {
            buy_box *buybox = new buy_box(this->store, book_infor,false);
            connect(buybox, &buy_box::priceDeltaChanged,
                    this, &buy_dialog::updateBasketTotal);
            connect(buybox, &buy_box::borrow_quantity_changed,
                    this, &buy_dialog::update_borrow_quantity);
            ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
            update_borrow_quantity(1);
            ui->verticalLayout_borrow->insertWidget(0, buybox);

        }

    });

    bst_display_qt(bucket->right, layout,ASC);
    }
    else{
    bst_display_qt(bucket->right, layout,ASC);

        // tạo widget mới và thêm vào layout
        book_buy_box *box = new book_buy_box(this->store,bucket->value,this);
        layout->addWidget(box);
        connect(box, &book_buy_box::buy_book, this, [=](Book book_infor) {
            bool bookFound = false;

            for (int i = 0; i < ui->verticalLayout_buy->count(); ++i) {
                QLayoutItem *item = ui->verticalLayout_buy->itemAt(i);

                if (item && item->widget()) {
                    QWidget *widget = item->widget();
                    buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                    if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==true) {
                        box_jr->increase_spinbox();
                        bookFound = true;
                        break; // Thoát vòng lặp ngay khi tìm thấy
                    }
                }
            }

            // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
            if (!bookFound) {
                buy_box *buybox = new buy_box(this->store, book_infor,true);
                connect(buybox, &buy_box::priceDeltaChanged,
                        this, &buy_dialog::updateBasketTotal);
                connect(buybox, &buy_box::buy_quantity_changed,
                        this, &buy_dialog::update_buy_quantity);
                ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                update_buy_quantity(1);
                ui->verticalLayout_buy->insertWidget(0, buybox);

            }

        });
        connect(box, &book_buy_box::borrow_book, this, [=](Book book_infor) {////an nut buy

            bool bookFound = false;

            for (int i = 0; i < ui->verticalLayout_borrow->count(); ++i) {
                QLayoutItem *item = ui->verticalLayout_borrow->itemAt(i);

                if (item && item->widget()) {
                    QWidget *widget = item->widget();
                    buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                    if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==false) {
                        box_jr->increase_spinbox();
                        bookFound = true;
                        break; // Thoát vòng lặp ngay khi tìm thấy
                    }
                }
            }

            // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
            if (!bookFound) {
                buy_box *buybox = new buy_box(this->store, book_infor,false);
                connect(buybox, &buy_box::priceDeltaChanged,
                        this, &buy_dialog::updateBasketTotal);
                connect(buybox, &buy_box::borrow_quantity_changed,
                        this, &buy_dialog::update_borrow_quantity);
                ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                update_borrow_quantity(1);
                ui->verticalLayout_borrow->insertWidget(0, buybox);

            }

        });
        bst_display_qt(bucket->left, layout,ASC);

    }
}


void buy_dialog::display_qt(QVBoxLayout *layout,bool ASC){
    for(int i = 0 ; i < TABLE_SIZE; i++){
        if(this->store->books.table[i].root == nullptr) cout << "empty" << endl;
        else{
            bst_display_qt(this->store->books.table[i].root,layout,ASC);
        }
    }
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
}

void buy_dialog::search_book(string a,QVBoxLayout *layout){
    clearScrollArea(ui->verticalLayout_area_scroll_buy_dialog);
    QString selected = ui->comboBox_search->currentText();
    QString text = ui->lineEdit_search->text();

    if(selected=="Title"){
        stack temp=this->store->search_by_name_book(text.toStdString());
        while(!temp.empty()){
            Book temp_book=*temp.top();
            book_buy_box *box = new book_buy_box(this->store,temp_book);
            connect(box, &book_buy_box::buy_book, this, [=](Book book_infor) {////an nut buy
                bool bookFound = false;

                for (int i = 0; i < ui->verticalLayout_buy->count(); ++i) {
                    QLayoutItem *item = ui->verticalLayout_buy->itemAt(i);

                    if (item && item->widget()) {
                        QWidget *widget = item->widget();
                        buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                        if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==true) {
                            box_jr->increase_spinbox();
                            bookFound = true;
                            break; // Thoát vòng lặp ngay khi tìm thấy
                        }
                    }
                }

                // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
                if (!bookFound) {
                    buy_box *buybox = new buy_box(this->store, book_infor,true);
                    connect(buybox, &buy_box::priceDeltaChanged,
                            this, &buy_dialog::updateBasketTotal);
                    connect(buybox, &buy_box::buy_quantity_changed,
                            this, &buy_dialog::update_buy_quantity);
                    ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                    update_buy_quantity(1);
                    ui->verticalLayout_buy->insertWidget(0, buybox);

                }

            });
            connect(box, &book_buy_box::borrow_book, this, [=](Book book_infor) {////an nut buy

                bool bookFound = false;

                for (int i = 0; i < ui->verticalLayout_borrow->count(); ++i) {
                    QLayoutItem *item = ui->verticalLayout_borrow->itemAt(i);

                    if (item && item->widget()) {
                        QWidget *widget = item->widget();
                        buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                        if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==false) {
                            box_jr->increase_spinbox();
                            bookFound = true;
                            break; // Thoát vòng lặp ngay khi tìm thấy
                        }
                    }
                }

                // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
                if (!bookFound) {
                    buy_box *buybox = new buy_box(this->store, book_infor,false);
                    connect(buybox, &buy_box::priceDeltaChanged,
                            this, &buy_dialog::updateBasketTotal);
                    connect(buybox, &buy_box::borrow_quantity_changed,
                            this, &buy_dialog::update_borrow_quantity);
                    ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                    update_borrow_quantity(1);
                    ui->verticalLayout_borrow->insertWidget(0, buybox);

                }

            });
            layout->addWidget(box);

            temp.pop();
        }

    }
    else{
        int len = text.toStdString().length();
        for(int i = 0 ; i < len ; i++){
            if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') return ;
        }
        Book *temp_book=this->store->search_by_id_book(text.toStdString());
        if(temp_book==nullptr){

            return ;
        }
        book_buy_box *box = new book_buy_box(this->store,*temp_book,this);
        connect(box, &book_buy_box::buy_book, this, [=](Book book_infor) {
            bool bookFound = false;

            for (int i = 0; i < ui->verticalLayout_buy->count(); ++i) {
                QLayoutItem *item = ui->verticalLayout_buy->itemAt(i);

                if (item && item->widget()) {
                    QWidget *widget = item->widget();
                    buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                    if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==true) {
                        box_jr->increase_spinbox();
                        bookFound = true;
                        break; // Thoát vòng lặp ngay khi tìm thấy
                    }
                }
            }

            // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
            if (!bookFound) {
                buy_box *buybox = new buy_box(this->store, book_infor,true);
                connect(buybox, &buy_box::priceDeltaChanged,
                        this, &buy_dialog::updateBasketTotal);
                connect(buybox, &buy_box::buy_quantity_changed,
                        this, &buy_dialog::update_buy_quantity);
                ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                update_buy_quantity(1);
                ui->verticalLayout_buy->insertWidget(0, buybox);/*addWidget(0,buybox)*//*buyLayout->insertWidget(0, buybox);*/

            }

        });
        connect(box, &book_buy_box::borrow_book, this, [=](Book book_infor) {////an nut buy

            bool bookFound = false;

            for (int i = 0; i < ui->verticalLayout_borrow->count(); ++i) {
                QLayoutItem *item = ui->verticalLayout_borrow->itemAt(i);

                if (item && item->widget()) {
                    QWidget *widget = item->widget();
                    buy_box *box_jr = dynamic_cast<buy_box*>(widget);

                    if (box_jr && box_jr->get_book_id() == book_infor.get_id()&&box_jr->get_status()==false) {
                        box_jr->increase_spinbox();
                        bookFound = true;
                        break; // Thoát vòng lặp ngay khi tìm thấy
                    }
                }
            }

            // Chỉ thêm buy_box mới nếu sách chưa được tìm thấy
            if (!bookFound) {
                buy_box *buybox = new buy_box(this->store, book_infor,false);
                connect(buybox, &buy_box::priceDeltaChanged,
                        this, &buy_dialog::updateBasketTotal);
                connect(buybox, &buy_box::borrow_quantity_changed,
                        this, &buy_dialog::update_borrow_quantity);
                ui->spinBox_cost->setValue(ui->spinBox_cost->value()+buybox->get_price());//tien lan dau buy
                update_borrow_quantity(1);
                ui->verticalLayout_borrow->insertWidget(0, buybox);/*addWidget(0,buybox)*//*buyLayout->insertWidget(0, buybox);*/

            }

        });
        layout->addWidget(box);

    }
    layout->addStretch(1);

}


void buy_dialog::on_pushButton_clicked()
{
    if(ui->lineEdit_search->text()==""){
        clearScrollArea(ui->verticalLayout_area_scroll_buy_dialog);
        display_qt(ui->verticalLayout_area_scroll_buy_dialog,true);
        return;
    }

    // clearScrollArea();
    this->search_book(ui->lineEdit_search->text().toStdString(),ui->verticalLayout_area_scroll_buy_dialog);
}
void buy_dialog::updateBasketTotal(int delta_price){
    ui->spinBox_cost->setValue(ui->spinBox_cost->value()+delta_price);
}
void buy_dialog::update_buy_quantity(int detal_quantity){
    this->buy_quantity+=detal_quantity;
    ui->pushButton_Buy->setText("Buy("+QString::number(this->buy_quantity)+")");
}
void buy_dialog::update_borrow_quantity(int detal_quantity){
    this->borrow_quantity+=detal_quantity;
    ui->pushButton_Borrow->setText("Borrow("+QString::number(this->borrow_quantity)+")");
}


void buy_dialog::on_pushButton_5_clicked()
{
    QString text = ui->lineEdit_search_id_cus->text();
    int len = text.toStdString().length();
    for(int i = 0 ; i < len ; i++){
        if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') {
            QMessageBox::critical(this,"Error","Id phai la so");
            return ;
        }
    }
    if (text==""){
        QMessageBox::critical(this,"Error","Nhap id khach hang");
        return;
    }
    Customer *temp_customer=this->store->search_by_id_customer(text.toStdString());
    if(temp_customer==nullptr){

        QMessageBox::critical(this,"Error","Not Found") ;
    }
    else{///
        customer_show* Customer_show = new customer_show(this->store);

        // Thiết lập cửa sổ modal và thông tin sách
        Customer_show->setModal(true);
        Customer_show->Set_customer_show_infor(*temp_customer);
        Customer_show->setReadOnlyMode(true);
        QApplication::setQuitOnLastWindowClosed(false);///khong tat ca chuong trinh

        // Mở cửa sổ modal
        Customer_show->exec();

        // Xóa đối tượng sau khi sử dụng (tùy chọn, vì exec() sẽ tự hủy nếu là modal con)
        delete Customer_show;
    }

}
void buy_dialog::clearScrollArea(QVBoxLayout *layout)
{
    // Xoá từng phần tử trong layout
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();  // Xoá widget (bookbox)
        }
        delete child; // Xoá item khỏi layout
    }
    if (ui->scrollArea->widget())
        ui->scrollArea->widget()->adjustSize();
    layout->addStretch();

}
void buy_dialog::Reset_after_buy(){
    clearScrollArea(ui->verticalLayout_area_scroll_buy_dialog);
    display_qt(ui->verticalLayout_area_scroll_buy_dialog,true);
    clearScrollArea(ui->verticalLayout_buy);
    clearScrollArea(ui->verticalLayout_borrow);
    ui->lineEdit_search_id_cus->setText("");
    ui->verticalLayout_buy->addStretch();
    ui->spinBox_cost->setValue(0);
    this->buy_quantity=0;
    this->borrow_quantity=0;
    update_buy_quantity(0);
    update_borrow_quantity(0);

}
void buy_dialog::on_pushButton_3_clicked()
{
    QString text = ui->lineEdit_search_id_cus->text();
    if(text==""){
        QMessageBox::critical(this,"Erorr","Id khach hang de trong");
        return;
    }
    int len = text.toStdString().length();
    for(int i = 0 ; i < len ; i++){
        if(text.toStdString()[i] < '0' || text.toStdString()[i] > '9') {
            QMessageBox::critical(this,"Error","Id khach hang phai la so");
            return ;
        }
    }
    Customer *temp_customer=this->store->search_by_id_customer(text.toStdString());
    if(temp_customer==nullptr){

        QMessageBox::critical(this,"Error","Not Found, kiem tra lai Id khach hang") ;
        return;
    }
        stack<Transaction> temp;
        for (int i = 0; i < ui->verticalLayout_buy->count(); ++i) {
            QLayoutItem *item = ui->verticalLayout_buy->itemAt(i);

            if (item && item->widget()) {
                QWidget *widget = item->widget();
                buy_box *box_jr = dynamic_cast<buy_box*>(widget);
                Transaction t;
                t.set_customer_id(text.toStdString());
                t.set_book_id(box_jr->get_book_id());
                t.set_status(!box_jr->get_status());
                t.set_book_quantity(box_jr->get_spinbox_value());
                t.set_book_price(box_jr->get_price());
                temp.push(t);
            }
        }
        for (int i = 0; i < ui->verticalLayout_borrow->count(); ++i) {
            QLayoutItem *item = ui->verticalLayout_borrow->itemAt(i);

            if (item && item->widget()) {
                QWidget *widget = item->widget();
                buy_box *box_jr = dynamic_cast<buy_box*>(widget);
                Transaction t;
                t.set_customer_id(text.toStdString());
                t.set_book_id(box_jr->get_book_id());
                t.set_status(!box_jr->get_status());
                t.set_book_quantity(box_jr->get_spinbox_value());
                t.set_book_price(box_jr->get_price());
                temp.push(t);

            }
        }

        TotalCart = new Total_Cart(this->store,temp);
        QApplication::setQuitOnLastWindowClosed(false);
        TotalCart->show();
        connect(TotalCart, &Total_Cart::buy_signal, this, [=](){
        Reset_after_buy();
        emit buy_signal();
        });
}



void buy_dialog::on_pushButton_4_clicked()
{
    clearScrollArea(ui->verticalLayout_buy);
    clearScrollArea(ui->verticalLayout_borrow);
    ui->spinBox_cost->setValue(0);
    this->buy_quantity=0;
    this->borrow_quantity=0;
    update_buy_quantity(0);
    update_borrow_quantity(0);
}


void buy_dialog::on_pushButton_6_clicked()
{
    if(ui->comboBox_search->currentText()=="Title"){
        clearScrollArea(ui->verticalLayout_area_scroll_buy_dialog);
        bst_display_qt(this->store->sort_by_name_book().get_root(),ui->verticalLayout_area_scroll_buy_dialog,sort_bool);

    }
    else {
        clearScrollArea(ui->verticalLayout_area_scroll_buy_dialog);
        bst_display_qt(this->store->sort_by_id_book().get_root(),ui->verticalLayout_area_scroll_buy_dialog,sort_bool);
    }
    sort_bool=!sort_bool;
}


void buy_dialog::on_pushButton_Buy_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void buy_dialog::on_pushButton_Borrow_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

}



