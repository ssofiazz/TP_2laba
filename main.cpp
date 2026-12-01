#include <iostream>
#include <fstream>
#include <string>
#include "train.h"

using namespace std;

int readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода! Введите число: ";
    }
    return value;
}

void task1() {
    TRAIN s;
    while (true) {
        cout << "\nМеню:\n"
             << "1 - Добавить отправление\n"
             << "2 - Удаление отправления\n"
             << "3 - Вывод отправлений\n"
             << "4 - Вывод отправлений в алфавитном порядке\n"
             << "5 - Поиск поездов после введенного времени\n"
             << "6 - Редактирование данных отправлений\n"
             << "0 - Вернуться к выбору задания\n\n";

        int button = readInt("Выберите пункт: ");
        if (button == 0) {
            cout << "\nВозврат в главное меню...\n";
            break;
        }

        switch (button) {
        case 1:
            s.push();
            break;
        case 2:
            s.show();
            s.pop(readInt("Выберите индекс для удаления: "));
            break;
        case 3:
            s.show();
            break;
        case 4:
            s.destination_in_vocabulary();
            s.show();
            break;
        case 5:
            s.destination_after_time();
            break;
        case 6:
            s.show();
            s.edit(readInt("Выберите индекс для изменения: "));
            break;
        default:
            cout << "\nВведите другое число!\n";
            break;
        }
        system("pause");
    }
}

void task2() {
    ifstream inputFile("input.txt");
    if (!inputFile) {
        cout << "Ошибка открытия файла input.txt.\n";
        return;
    }

    string word;
    int count = 0;

    while (inputFile >> word) {
        // Убираем знаки препинания с краев слова (если есть), чтобы считать только буквы
        while (!word.empty() && ispunct(static_cast<unsigned char>(word.back()))) {
            word.pop_back();
        }
        if (!word.empty() && word.length() <= 4) {
            count++;
        }
    }

    cout << "Количество слов, состоящих не более чем из четырех букв: " << count << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    while (true) {
        cout << "\nМеню:\n"
             << "1 - Первое задание\n"
             << "2 - Второе задание\n"
             << "0 - Завершение работы\n";

        int knopka = readInt("> ");
        if (knopka == 0) {
            cout << "\nЗавершение работы\n";
            break;
        }

        switch (knopka) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        default:
            cout << "\nВведите другое число!\n";
            break;
        }
        system("pause");
    }
    return 0;
}
