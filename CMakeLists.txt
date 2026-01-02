cmake_minimum_required(VERSION 3.19)
project(PBL2_1 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts) # <<< ĐÃ THÊM 'Charts'
qt_standard_project_setup()

qt_add_executable(PBL2_1
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    book.h
    employee.h
    customer.h
    dsa.h
    person.h
    bookstore.h
    transaction.h
    utilities.h
    book.cpp
    bookstore.cpp
    customer.cpp
    dsa.cpp
    employee.cpp

    transaction.cpp
    utilities.cpp
    book_dialog.h book_dialog.cpp book_dialog.ui
    bookbox.h bookbox.cpp bookbox.ui
    book_show.h book_show.cpp book_show.ui
    book_add.cpp

    book_add.h
    employee_dialog.h employee_dialog.cpp employee_dialog.ui
    employeebox.h employeebox.cpp employeebox.ui
    employee_show.h employee_show.cpp employee_show.ui
    employee_add.h employee_add.cpp employee_add.ui

    book_add.ui
    book_add.ui

    person.cpp
    person.cpp
    customer_dialog.h customer_dialog.cpp customer_dialog.ui
    customerbox.h customerbox.cpp customerbox.ui
    customer_show.h customer_show.cpp customer_show.ui
    customer_add.h customer_add.cpp customer_add.ui



    styles/bookstore_dark.qss
    buy_dialog.h buy_dialog.cpp buy_dialog.ui
    book_buy_box.h book_buy_box.cpp book_buy_box.ui
    buy_box.h buy_box.cpp buy_box.ui
    customer_history_dialog.h customer_history_dialog.cpp customer_history_dialog.ui
    return_book.h return_book.cpp return_book.ui

    data/books.txt
    data/borrows.txt
    data/customers.txt data/employees.txt data/transactions.txt
    login_dialog.h login_dialog.cpp login_dialog.ui
    resource.qrc
    mainwindow2.h mainwindow2.cpp mainwindow2.ui
    statistics_table.h statistics_table.cpp statistics_table.ui
    Top_book_customer.ui
    transaction_all_dialog.h transaction_all_dialog.cpp transaction_all_dialog.ui
    change_password.h change_password.cpp change_password.ui
    top_dialog.h top_dialog.cpp top_dialog.ui
    total_cart.h total_cart.cpp total_cart.ui
    bill_dialog.h bill_dialog.cpp bill_dialog.ui









)
qt_add_resources(PBL2_1 "resource.qrc")

target_link_libraries(PBL2_1
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Charts # <<< BẮT BUỘC PHẢI THÊM ĐỂ KHẮC PHỤC LỖI LINKING
)

include(GNUInstallDirs)

install(TARGETS PBL2_1
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET PBL2_1
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})


