#ifndef STATISTICS_TABLE_H
#define STATISTICS_TABLE_H

#include <QDialog>
#include <QStyle>
#include <QDate>
#include <QLocale>
#include <QVBoxLayout>
#include "bookstore.h"
#include "top_dialog.h"
#include "book_show.h"
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>
namespace Ui {
class statistics_table;
}

class statistics_table : public QDialog
{
    Q_OBJECT

public:
    explicit statistics_table(BookStore *store,QWidget *parent = nullptr);
    ~statistics_table();

    void clearScrollArea(QVBoxLayout *layout);
    void Setup_statistic_table();

    void updateRevenue_MenuSelection(QPushButton *currentButton);
    void update_Top_List_MenuSelection(QPushButton *currentButton);

    void SetUp_calculate_revenue(string a);
    void SetUp_Top_Book();
    void SetUp_Top_Customer();
    void Set_low_quantity_book_to_Table(stack<Book> temp);
    void setupRevenueChart();

    void Reload_Statistics_Table();





private:
    Ui::statistics_table *ui;
    BookStore *store;
    book_show *Book_Show;

};

#endif // STATISTICS_TABLE_H
