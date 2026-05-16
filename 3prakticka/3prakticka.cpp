// main.cpp - ПОЛНАЯ ВЕРСИЯ с русским текстом (работает в Visual Studio)
#include "DatabaseLib.h"
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

// Функция для корректного вывода русских строк
void printStudent(const Student& s) {
    cout << "ID: " << s.id
        << " | Имя: " << s.name
        << " | Возраст: " << s.age
        << " | Группа: " << s.group
        << " | Средний балл: " << s.grade << endl;
}

void showMenu() {
    cout << "\nФАЙЛОВАЯ БАЗА ДАННЫХ\n";
    cout << "1 - Добавить студента\n";
    cout << "2 - Показать всех студентов\n";
    cout << "3 - Найти студента по ID\n";
    cout << "4 - Найти студента по имени\n";
    cout << "5 - Удалить студента по ID\n";
    cout << "6 - Сохранить в JSON\n";
    cout << "7 - Загрузить из JSON\n";
    cout << "8 - Сохранить в XML\n";
    cout << "9 - Загрузить из XML\n";
    cout << "0 - Выход\n";
    cout << "Выбор: ";
}

int main() {
    // ПРАВИЛЬНАЯ настройка кодировки для Windows
    SetConsoleOutputCP(1251);  // Устанавливаем вывод в CP1251 (русский)
    SetConsoleCP(1251);        // Устанавливаем ввод в CP1251

    vector<Student> students;
    int choice;

    // Тестовые данные
    students.push_back({ 1, "Иванов", 19, "П-41", 4.5 });
    students.push_back({ 2, "Петрова", 20, "П-42", 4.8 });
    students.push_back({ 3, "Сидоров", 18, "П-41", 3.9 });

    cout << "\nБИБЛИОТЕКА ФАЙЛОВОЙ БАЗЫ ДАННЫХ\n";
    cout << "Работа с JSON и XML\n";

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1: {
            Student s;
            cout << "Введите ID: "; cin >> s.id;
            cout << "Введите имя: "; cin >> s.name;
            cout << "Введите возраст: "; cin >> s.age;
            cout << "Введите группу: "; cin >> s.group;
            cout << "Введите средний балл: "; cin >> s.grade;
            students.push_back(s);
            cout << "\nСтудент добавлен!\n";
            break;
        }
        case 2: {
            if (students.empty()) {
                cout << "\nБаза данных пуста.\n";
            }
            else {
                cout << "\nСПИСОК СТУДЕНТОВ\n";
                for (const auto& s : students) {
                    printStudent(s);
                }
               
            }
            break;
        }
        case 3: {
            int id;
            cout << "Введите ID: "; cin >> id;
            Student* found = JSONDB::findById(students, id);
            if (found) {
                cout << "\n Найден студент:\n";
                printStudent(*found);
            }
            else {
                cout << "\n Студент с ID " << id << " не найден.\n";
            }
            break;
        }
        case 4: {
            string name;
            cout << "Введите имя: "; cin >> name;
            // Здесь можно добавить поиск по имени (реализован в библиотеке)
            cout << "\n Функция поиска по имени реализована в библиотеке\n";
            break;
        }
        case 5: {
            int id;
            cout << "Введите ID для удаления: "; cin >> id;
            if (JSONDB::removeById(students, id)) {
                cout << "\n Студент удалён.\n";
            }
            else {
                cout << "\n Студент не найден.\n";
            }
            break;
        }
        case 6:
            if (JSONDB::saveToFile(students, "students.json"))
                cout << "\n Сохранено в students.json\n";
            else
                cout << "\n Ошибка сохранения JSON\n";
            break;
        case 7:
            if (JSONDB::loadFromFile(students, "students.json"))
                cout << "\n Загружено из students.json\n";
            else
                cout << "\n Ошибка загрузки JSON\n";
            break;
        case 8:
            if (XMLDB::saveToFile(students, "students.xml"))
                cout << "\n Сохранено в students.xml\n";
            else
                cout << "\n Ошибка сохранения XML\n";
            break;
        case 9:
            if (XMLDB::loadFromFile(students, "students.xml"))
                cout << "\n Загружено из students.xml\n";
            else
                cout << "\n Ошибка загрузки XML\n";
            break;
        case 0:
            cout << "\n Выход...\n";
            break;
        default:
            cout << "\n Неверный выбор!\n";
        }

        if (choice != 0) {
            cout << "\nНажмите Enter для продолжения...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);

    return 0;
}