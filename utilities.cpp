#include"utilities.h"
using namespace std;

/*Struct Address*/
/*Constructor*/
Address::Address(string house_number ,string street , string ward, string city )
    :house_number(house_number), street(street), ward(ward), city(city){}
/*Ham hien thi*/
void  Address::display(){
    cout << house_number <<"," << street << "," << ward << "," << city << ","<< endl;
}
string Address::tostring(){ // ghep tat ca thanh mot chuoi
    string res="";
    res += house_number + ",";
    res += street + ",";
    res += ward + ",";
    res += city;
    return res;
}

/*Struct Date*/
/*Constructor*/
Date::Date(int day , int month ,int year )
    :day(day),month(month),year(year){}
/*Ham hien thi*/
void Date::display() const{
    cout << day << "/" << month << "/" << year << endl;
}
string Date::tostring() const{
    string res ="";
    res += to_string(day) + "/";
    res += to_string(month) + "/";
    res += to_string(year);
    return res;
}
Time::Time(int hour,int minute,int second)
    :hour(hour),minute(minute),second(second){}
void Time::display() const{
    cout << hour << ":" << minute << ":" << second << endl;
}
string Time::tostring() const{
    string res ="";
    res += to_string(hour) + ":";
    res += to_string(minute) + ":";
    res += to_string(second);
    return res;
}
/*Chinh sua ky tu*/
string fixcharacter(string all) {
    char str[100];
    strcpy(str, all.c_str());

    char *token = strtok(str, " ");
    string tong = "";

    while (token != NULL) {
        int count = strlen(token);
        for (int i = 0; i < count; i++) {
            if (i == 0) token[i] = toupper(token[i]);
            else token[i] = tolower(token[i]);
        }
        tong += token;
        token = strtok(NULL, " ");
        if (token != NULL) tong += " ";
    }

    all=tong;
    return all;
}
bool date(int d, int m, int y) {//kiem tra ngay thang nam nhuan hoac kh nhuan
    if (m < 1 || m > 12) return false;
    int max[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) max[2] = 29;
    if (d < 1 || d > max[m]) return false;

    return true;
}

Date NhapDate(){
    Date d;
    int checkall=0;
    while(checkall==0){
        cout<<"Nhap ngay:";
        if(!(cin>>d.day)){
            cout<<"Khong hop le,vui long nhap lai";
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<endl;
            continue;
        }
        cout<<"Nhap thang:";
        if(!(cin>>d.month)){
            cout<<"Khong hop le,vui long nhap lai";
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<endl;
            continue;
        }
        cout<<"Nhap nam:";
        if(!(cin>>d.year)){
            cout<<"Khong hop le,vui long nhap lai";
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<endl;
            continue;
        }
        checkall=date(d.day,d.month,d.year);
        if(checkall==0){
            cout<<"Thoi gian ban nhap khong hop le,vui long nhap lai"<<endl;
        }
    }
    return d;
}
int NhapSo(){
    int checkall=0;
    int all;
    do{
        if(!(cin>>all)){
            cout << "Nhap lai:";
            cin.clear();
            cin.ignore(10000,'\n');
            checkall=0;
            continue;
        }
        if(all<0){
            checkall=0;
            cout<<"Nhap lai:";
            continue;
        }
        else checkall=1;
    }while(checkall==0);
    return all;
}

string Show_Date(Date d){
    string temp = "";
    temp += to_string(d.day);
    temp += '/';
    temp += to_string(d.month);
    temp += '/';
    temp += to_string(d.year);
    return temp;
}
string Show_Time(Time t) {
    string temp = "";
    temp += to_string(t.hour);
    temp += '/';
    temp += to_string(t.minute);
    temp += '/';
    temp += to_string(t.second);
    return temp;
}

string NhapPhone_Number(){
    string res_phone_number;
    int len;
    bool loop = false;
    bool is_value;
    cout << "Nhap so dien thoai: ";
    do{
        is_value = true;
        getline(cin,res_phone_number);
        len = res_phone_number.length();
        if(len != 10){ // kiem tra do dai sdt
            cout << "Nhap so dien thoai kh du do dai" << endl;
            is_value = false;
        }
        for(int i = 0 ; i < len ; i++){
            if(res_phone_number[i] > '9' || res_phone_number[i] < '0'){ // kiem tra so dien thoai co ky tu
                cout << "Nhap so dien thoai co ky tu" << endl;
                is_value = false;
                break;
            }
        }
        if(is_value) loop = true;
        else cout << "Vui long nhap lai: ";
    }while(!loop);
    return res_phone_number;
}

Address NhapAddress(){
    Address res_address;
    cout << "Nhap so nha: ";
    getline(cin,res_address.house_number);
    cout << "Nhap ten duong: ";
    getline(cin,res_address.street);
    cout << "Nhap ten phuong: ";
    getline(cin,res_address.ward);
    cout << "Nhap ten thanh pho: ";
    getline(cin,res_address.city);
    res_address.house_number = fixcharacter(res_address.house_number);
    res_address.street = fixcharacter(res_address.street);
    res_address.ward = fixcharacter(res_address.ward);
    res_address.city = fixcharacter(res_address.city);
    return res_address;
}

string NhapGender(string gender){
    string res_gender = gender;
    return res_gender;
}

string NhapId(int id){
    int cus_id = id;
    int len = len = to_string(cus_id).length();;
    while(len > 7 || len < 0){
        cout << "Nhap ID kh hop le" << endl;
        cus_id = NhapSo();
    }
    string res_customer_id = "";
    for(int i = 0 ; i < 7 - len; i++){
        res_customer_id += "0";
    }
    res_customer_id += to_string(cus_id);
    return res_customer_id;
}
int NhapStatus(){
    int res_status;
    cout <<"Nhap trang thai (0:mua|1:muon):";
    do{
        res_status = (res_status);
        if(res_status != 0 || res_status != 1) cout << "Nhap trang thai kh hop le";
    }while(res_status != 0 || res_status != 1);
    return res_status;
}
string find_last_name(const string &fullname){
    stringstream ss(fullname);
    string last_name;
    string word;
    while(ss >> word){
        last_name = word;
    }
    return last_name;
}
Date parse_date(const string &date){
    stringstream ss(date);
    string fields[3];
    int count = 0;
    while(getline(ss,fields[count],'/') && count < 3){
        count++;
    }
    int day = stoi(fields[0]);
    int month = stoi(fields[1]);
    int year = stoi(fields[2]);
    Date res = {day, month, year};
    return res;
}
Address parse_address(const string &address){
    stringstream ss(address);
    string fields[4];
    int count = 0;
    while(getline(ss,fields[count],',') && count < 4){
        count++;
    }
    string house_number = fields[0];
    string street = fields[1];
    string ward = fields[2];
    string city = fields[3];
    Address res = {house_number, street, ward, city};
    return res;
}
Time parse_time(const string &time){
    stringstream ss(time);
    string fields[3];
    int count = 0;
    while (getline(ss,fields[count],':')){
        count++;
    }
    int hour = stoi(fields[0]);
    int minute = stoi(fields[1]);
    int second = stoi(fields[2]);
    Time res = {hour,minute,second};
    return res;
}

string get_current_time(){
    time_t now = time(nullptr);
    tm *local_time = localtime(&now);
    char buf[32];
    strftime(buf, 32,"%H:%M:%S",local_time);
    return string(buf);
}
string get_current_date(){
    time_t now = time(nullptr);
    tm *local_day = localtime(&now);
    char buf[32];
    strftime(buf, 32, "%d/%m/%Y",local_day);
    return string(buf);
}
string generate_id(){
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    char buf[32];
    strftime(buf, 32, "%Y%m%d%H%M%S", local);
    return string(buf);
}
Date add_10day(const Date &now){
    tm timeinfo = {0};
    timeinfo.tm_year = now.year - 1900;
    timeinfo.tm_mon = now.month - 1;
    timeinfo.tm_mday = now.day;

    time_t timestamp = mktime(&timeinfo);
    timestamp += 10*24*60*60;
    tm *added = localtime(&timestamp);
    Date res = {added->tm_mday,added->tm_mon + 1,added->tm_year + 1900};
    return res;
}
