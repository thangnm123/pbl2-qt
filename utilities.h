#ifndef UTILITIES_H
#define UTILITIES_H

#include <iostream>
#include <sstream>
#include <string.h>
#include <fstream>
#include <cctype>
#include <ctime>


using namespace std;

/*Struct Adress: dinh nghia kieu du lieu Address*/
struct Address {
    string house_number; // so nha
    string street;      // duong
    string ward;        // phuong
    string city;        // thanh pho

    /* Constructor */
    Address(string house_number = "1", string street = "duong 1", string ward = "phuong 1", string city = "thanh pho 1");

    /* Methods */
    void display();
    string tostring(); // ghep tat ca thanh mot chuoi
};


struct Date {
    int day;
    int month;
    int year;

    /* Constructor */
    Date(int day = 1, int month = 1,int year = 1);
    /*Methods*/
    void display() const;
    string tostring() const;
    bool operator<(const Date& other) const {
        if (year != other.year) {
            return year < other.year;
        }
        if (month != other.month) {
            return month < other.month;
        }
        return day < other.day;
    }

    // Toán tử Bằng (==): Tốt để định nghĩa rõ ràng, giúp so sánh chính xác
    bool operator==(const Date& other) const {
        return (day == other.day && month == other.month && year == other.year);
    }

    // Toán tử Khác (!=) (Có thể tự suy ra từ ==)
    bool operator!=(const Date& other) const {
        return !(*this == other);
    }
};
struct Time{
    int hour;
    int minute;
    int second;
    Time(int hour = 1,int minute = 1,int second = 1);
    void display() const;
    string tostring() const;
};
string fixcharacter(string all);
Date NhapDate();
int NhapSo();
string NhapPhone_Number();
Address NhapAddress();
string NhapGender(string gender);
string NhapId(int id);
int NhapStatus();
string Show_Date(Date);
string Show_Time(Time);
string find_last_name(const string &fullname);
Date parse_date(const string &date);//tach chuoi ngay thanh struct
Address parse_address(const string &address);
Time parse_time(const string &time);
string get_current_time();
string get_current_date();
string generate_id();

// Date add_60day(const Date &now);
Date add_10day(const Date &now);


#endif
