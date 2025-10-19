#include <iostream>
#include <windows.h>
#include "DateDynamicLib.h"

using namespace std;
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Демонстрація роботи з динамічною бібліотекою DateDynamicLib" << endl << endl;
    // Створення тестових дат
    Date date1(2024, 3, 15);
    Date date2(2024, 3, 20);
    Date date3(2024, 3, 15);
    cout << "Порівняння дат (операція ==)" << endl;
    cout << "date1: "; date1.Display();
    cout << "date2: "; date2.Display();
    cout << "date3: "; date3.Display();
    cout << "date1 == date2: " << (date1 == date2 ? "так" : "ні") << endl;
    cout << "date1 == date3: " << (date1 == date3 ? "так" : "ні") << endl;
    cout << endl << "Додавання днів (операція +)" << endl;
    Date future = date1 + 10;
    cout << "date1 + 10 днів: "; future.Display();
    cout << endl << "Віднімання днів (операція -)" << endl;
    Date past = date2 - 5;
    cout << "date2 - 5 днів: "; past.Display();
    cout << endl << "Додаткові операції:" << endl;
    cout << "date1 високосний рік: " << (date1.isLeapYear() ? "так" : "ні") << endl;
    cout << "Різниця між date1 та date2: " << date1.daysBetween(date2) << " днів" << endl;
    system("pause");
    return 0;
}