#pragma once
#include <string>
#ifdef DATEDYNAMICLIB_EXPORTS
#define DATEDYNAMICLIB_API __declspec(dllexport)
#else
#define DATEDYNAMICLIB_API __declspec(dllimport)
#endif
class DATEDYNAMICLIB_API Date
{
private:
    unsigned int year, month, day;

public:
    // КОНСТРУКТОРИ 
    Date();
    Date(int y, int m, int d);
    Date(const std::string& dateStr);
    // Публічні методи класу
    Date Init(int y, int m, int d);
    Date Init(const std::string& dateStr);
    Date Init(const Date& otherDate);
    void Read();
    void Display() const;
    std::string toString() const;
    // Обов'язкові операції
    Date addDays(int days) const;
    Date subtractDays(int days) const;
    bool isLeapYear() const;
    int daysBetween(const Date& other) const;
    // Методи для отримання окремих частин
    unsigned int getYear() const { return year; }
    unsigned int getMonth() const { return month; }
    unsigned int getDay() const { return day; }
    // Методи для встановлення окремих частин
    void setYear(unsigned int y) { year = y; }
    void setMonth(unsigned int m) { month = m; }
    void setDay(unsigned int d) { day = d; }
    // Операції порівняння
    bool equals(const Date& other) const;
    bool isBefore(const Date& other) const;
    bool isAfter(const Date& other) const;
    // ПЕРЕВАНТАЖЕНІ ОПЕРАЦІЇ
    Date operator+(int days) const;
    Date operator-(int days) const;
    bool operator==(const Date& other) const;
};
