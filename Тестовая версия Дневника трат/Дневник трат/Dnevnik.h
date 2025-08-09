#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#include <mutex>
#include <locale>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <windows.h>
#include <limits>
using namespace std;

class Diary {
public:
    string name;
    double purchase_amount;
    map<string, double> expenses;

    
    void addEndum(const string& name, const auto& purchase_amount);// создание записей
    void showList(); // показ всех записей
    void findList(); 
    void Deleting_items(const string& category);// удаление записей
    void loadFromFile(const string& filename); //загрузка данных
	void showTopExpenses(const map<string, double>& expenses); // показ топ расходов
    void Help();
    void Menu();
};

class Date {
public:
    struct ExpenseRecord {
        double amount;
        std::string date;
    };

    std::map<std::string, ExpenseRecord> expenses;

    std::string getCurrentDate() {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);

        std::tm tm;
#ifdef _WIN32
        localtime_s(&tm, &in_time_t);
#else
        localtime_r(&in_time_t, &tm);
#endif

        std::stringstream ss;
        ss << std::put_time(&tm, "%Y-%m-%d");
        return ss.str();
    }

    void addExpense(const std::string& name, double amount);
	void Langugage(const std::string& lang);


};