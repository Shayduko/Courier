#include "Courier.h"
#include <iostream>
#include <limits>

using namespace std;

int main() {
	setlocale(LC_ALL, "rus");
    char choice;
    do {
        courier courier;
        courier.registerfromconsole();
        courier.printinfo();

        // Симуляция работы
        cout << "\n= Симуляция работы курьера =\n";
        string addr, desc;
        double rat;
        size_t ordindex;

        // Принять несколько заказов
        for (int i = 0; i < 3; ++i) {  // пример 3 заказа
            cout << "\nВведите адрес заказа: ";
            getline(cin, addr);
            cout << "Описание заказа: ";
            getline(cin, desc);
            courier.acceptorder(addr, desc);
        }

        courier.printorders();

        // Завершить заказы
        while (true) {
            cout << "Введите индекс заказа для завершения (-1 для выхода): ";
            cin >> ordindex;
            cin.ignore();
            if (ordindex == static_cast<size_t>(-1)) break;
            cout << "Рейтинг за заказ (1-5): ";
            cin >> rat;
            cin.ignore();
            courier.completeorder(ordindex, rat);
            courier.printorders();
            courier.printinfo();
        }

        cout << "\nЗарегистрировать ещё одного? (y/n): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (choice == 'y' || choice == 'Y');

    cout << "Программа завершена.\n";
    return 0;
}
