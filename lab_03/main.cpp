#include "BookSet.h"
#include <iostream>

using namespace std;

int main() {
    BookSet sets[2];
    int choice, number, year;
    char title[256];
    size_t index;

    while (true) {
        cout << "\n===== МЕНЮ =====\n"
             << "1. Добавить книгу\n"
             << "2. Удалить книгу\n"
             << "3. Найти книгу\n"
             << "4. Вывести множества\n"
             << "5. Объединение\n"
             << "6. Пересечение\n"
             << "7. Разность A - B\n"
             << "8. Сравнить множества\n"
             << "9. Книга по индексу\n"
             << "10. Размер множества\n"
             << "0. Выход\n"
             << "Выберите действие: ";

        if (!(cin >> choice) || choice == 0) break;

        if ((choice >= 1 && choice <= 3) || choice == 9 || choice == 10) {
            cout << "Множество (1 - A, 2 - B): ";
            if (!(cin >> number)) break;
            if (number != 1 && number != 2) {
                cout << "Неверный номер\n";
                continue;
            }
            number--;
        }

        if (choice >= 1 && choice <= 3) {
            cout << "Название книги: ";
            cin.ignore(10000, '\n');
            if (!cin.getline(title, 256)) break;
        }

        switch (choice) {
            case 1:
                cout << "Год выпуска: ";
                if (!(cin >> year)) return 0;
                if (sets[number].add(Book(title, year)))
                    cout << "Книга добавлена\n";
                else
                    cout << "Книга уже существует\n";
                break;

            case 2:
                if (sets[number].remove(Book(title, 0)))
                    cout << "Книга удалена\n";
                else
                    cout << "Книга не найдена\n";
                break;

            case 3:
                if (sets[number](Book(title, 0)))
                    cout << "Книга найдена\n";
                else
                    cout << "Книга не найдена\n";
                break;

            case 4:
                cout << "A = " << sets[0] << endl;
                cout << "B = " << sets[1] << endl;
                break;

            case 5:
                cout << (sets[0] | sets[1]) << endl;
                break;

            case 6:
                cout << (sets[0] & sets[1]) << endl;
                break;

            case 7:
                cout << (sets[0] - sets[1]) << endl;
                break;

            case 8:
                if (sets[0] == sets[1])
                    cout << "Множества равны\n";
                else
                    cout << "Множества не равны\n";
                break;

            case 9:
                cout << "Индекс: ";
                if (!(cin >> index)) return 0;
                if (index < sets[number].size())
                    cout << sets[number][index] << endl;
                else
                    cout << "Неверный индекс\n";
                break;

            case 10:
                cout << "Размер: " << sets[number].size() << endl;
                break;

            default:
                cout << "Неверная команда\n";
        }
    }
    return 0;
}