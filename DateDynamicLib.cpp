#include "pch.h"
#include "DateDynamicLib.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <windows.h>
#include <stdexcept>

using namespace std;
// Конструктор за замовчуванням
Date::Date() {
    year = 2000;
    month = 1;
    day = 1;
}
// Конструктор з параметрами
Date::Date(int y, int m, int d)
{
    if (y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= 31)
    {
        year = y;
        month = m;
        day = d;
    }
    else {
        year = 2000;
        month = 1;
        day = 1;
    }
}
// Конструктор з рядком
Date::Date(const std::string& dateStr)
{
    if (dateStr.length() >= 10 && dateStr[4] == '.' && dateStr[7] == '.')
    {
        year = stoi(dateStr.substr(0, 4));
        month = stoi(dateStr.substr(5, 2));
        day = stoi(dateStr.substr(8, 2));
    }
    else {
        year = 2000;
        month = 1;
        day = 1;
    }
}
// Ініціалізація об'єкта числами
Date Date::Init(int y, int m, int d)
{
    Date tmp;
    if (y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= 31)
    {
        tmp.year = y;
        tmp.month = m;
        tmp.day = d;
    }
    else {
        tmp.year = 2000;
        tmp.month = 1;
        tmp.day = 1;
    }
    return tmp;
}
// Ініціалізація об'єкта рядком
Date Date::Init(const std::string& dateStr)
{
    if (dateStr.length() >= 10 && dateStr[4] == '.' && dateStr[7] == '.')
    {
        int y = stoi(dateStr.substr(0, 4));
        int m = stoi(dateStr.substr(5, 2));
        int d = stoi(dateStr.substr(8, 2));
        return Init(y, m, d);
    }
    return Init(2000, 1, 1);
}
// Ініціалізація об'єкта іншим об'єктом
Date Date::Init(const Date& otherDate)
{
    return Init(otherDate.year, otherDate.month, otherDate.day);
}
// Зчитування даних з клавіатури
void Date::Read()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Введіть рік: ";
    cin >> year;
    cout << "Введіть місяць: ";
    cin >> month;
    cout << "Введіть день: ";
    cin >> day;

    if (month < 1) month = 1;
    if (month > 12) month = 12;
    if (day < 1) day = 1;
    if (day > 31) day = 31;
}
// Виведення даних на екран
void Date::Display() const
{
    cout << toString() << endl;
}
// Перетворення в рядок
std::string Date::toString() const
{
    stringstream ss;
    ss << year << "."
        << (month < 10 ? "0" : "") << month << "."
        << (day < 10 ? "0" : "") << day;
    return ss.str();
}
// Перевірка на високосний рік
bool Date::isLeapYear() const
{
    return (year % 4 == 0);
}
// Допоміжна функція для отримання кількості днів у місяці
int daysInMonth(int m, int y)
{
    if (m == 2) return 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}
// Додавання днів до дати
Date Date::addDays(int days) const
{
    Date result = *this;
    result.day += days;
    while (result.day > daysInMonth(result.month, result.year))
    {
        result.day -= daysInMonth(result.month, result.year);
        result.month++;
        if (result.month > 12)
        {
            result.month = 1;
            result.year++;
        }
    }
    return result;
}
// Віднімання днів від дати
Date Date::subtractDays(int days) const
{
    return addDays(-days);
}
// Різниця в днях між датами
int Date::daysBetween(const Date& other) const
{
    if (equals(other)) return 0;
    if (isBefore(other)) {
        Date temp = *this;
        int days = 0;
        while (!temp.equals(other))
        {
            temp = temp.addDays(1);
            days++;
        }
        return days;
    }
    else {
        Date temp = other;
        int days = 0;
        while (!temp.equals(*this))
        {
            temp = temp.addDays(1);
            days++;
        }
        return days;
    }
}
// Перевірка на рівність
bool Date::equals(const Date& other) const
{
    return year == other.year && month == other.month && day == other.day;
}
// Перевірка чи дата раніше
bool Date::isBefore(const Date& other) const
{
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}
// Перевірка чи дата пізніше
bool Date::isAfter(const Date& other) const
{
    if (year != other.year) return year > other.year;
    if (month != other.month) return month > other.month;
    return day > other.day;
}
// ПЕРЕВАНТАЖЕНІ ОПЕРАЦІЇ
// Операція додавання днів до дати
Date Date::operator+(int days) const
{
    return addDays(days);
}
// Операція віднімання днів від дати
Date Date::operator-(int days) const
{
    return subtractDays(days);
}
// Операція порівняння на рівність
bool Date::operator==(const Date& other) const
{
    return equals(other);
}