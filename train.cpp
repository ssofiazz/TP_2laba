#include "train.h"
#include <stdexcept>
#include <utility>

static int inputRange(const string& prompt, int minVal, int maxVal) {
    int value;
    cout << prompt;
    while (true) {
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введите значение от " << minVal << " до " << maxVal << ": ";
    }
}

TRAIN::TRAIN() {
    cout << "Вызов конструктора по умолчанию для класса TRAIN\n\n";
}

TRAIN::TRAIN(int x) {
    cout << "Вызов конструктора с параметром для класса TRAIN\n\n";
}

TRAIN::TRAIN(const TRAIN& other) 
    : destination(other.destination), train_number(other.train_number),
      departure_time_hours(other.departure_time_hours), 
      departure_time_minutes(other.departure_time_minutes) {
    cout << "Вызов конструктора копирования для класса TRAIN\n\n";
}

TRAIN::~TRAIN() {
    delete[] ptr;
    cout << "Вызов деструктора для класса TRAIN\n\n";
}

void TRAIN::push() {
    TRAIN* temp = new TRAIN[size + 1];
    for (int i = 0; i < size; ++i) {
        temp[i] = ptr[i];
    }
    delete[] ptr;
    ptr = temp;

    cin >> ptr[size];
    ++size;
    cout << "\nНовый объект добавлен\n\n";
}

void TRAIN::pop(int num) {
    try {
        if (size == 0) throw runtime_error("Пусто");
        if (num < 0 || num >= size) throw runtime_error("Неверный номер");

        TRAIN* temp = (size > 1) ? new TRAIN[size - 1] : nullptr;
        for (int i = 0, j = 0; i < size; ++i) {
            if (i != num) temp[j++] = ptr[i];
        }
        delete[] ptr;
        ptr = temp;
        --size;
        cout << "\nОбъект удален\n\n";
    }
    catch (const exception& e) {
        cout << e.what() << "\n\n";
    }
}

void TRAIN::show() const {
    if (size == 0) {
        cout << "Пусто\n\n";
        return;
    }
    for (int i = 0; i < size; ++i) {
        cout << "[" << i << "] " << ptr[i] << endl;
    }
}

void TRAIN::destination_after_time() const {
    if (size == 0) {
        cout << "Пусто\n\n";
        return;
    }

    cout << "Введите интересующее вас время:\n";
    int h = inputRange("Сначала введите часы -> ", 0, 23);
    int m = inputRange("Введите минуты -> ", 0, 59);
    int targetMinutes = h * 60 + m;

    cout << "Ваше время: " << h << ":" << m << endl;
    bool found = false;

    for (int i = 0; i < size; ++i) {
        int trainMinutes = ptr[i].departure_time_hours * 60 + ptr[i].departure_time_minutes;
        if (trainMinutes > targetMinutes) {
            cout << ptr[i] << endl;
            found = true;
        }
    }
    if (!found) cout << "Поездов после указанного времени нет\n";
}

void TRAIN::destination_in_vocabulary() {
    if (size == 0) {
        cout << "Пусто\n\n";
        return;
    }
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (ptr[j].destination > ptr[j + 1].destination) {
                swap(ptr[j], ptr[j + 1]);
            }
        }
    }
    cout << "Записи отсортированы по алфавиту.\n\n";
}

void TRAIN::edit(int change) {
    try {
        if (size == 0) throw runtime_error("Пусто");
        if (change < 0 || change >= size) throw runtime_error("Неверный номер");
        cin >> ptr[change];
    }
    catch (const exception& e) {
        cout << e.what() << "\n\n";
    }
}

ostream& operator<<(ostream& out, const TRAIN& obj) {
    out << "Название пункта назначения: " << obj.destination << "\n"
        << "Номер поезда: " << obj.train_number << "\n"
        << "Время отправления: " << obj.departure_time_hours << ":" << obj.departure_time_minutes << "\n";
    return out;
}

istream& operator>>(istream& in, TRAIN& obj) {
    cout << "Введите данные:\n\n";
    cout << "Название пункта назначения: ";
    getline(in >> ws, obj.destination);

    cout << "Номер отправления: ";
    in >> obj.train_number;

    obj.departure_time_hours = inputRange("Время отправления (часы): ", 0, 23);
    obj.departure_time_minutes = inputRange("Время отправления (минуты): ", 0, 59);

    cout << "Время отправления: " << obj.departure_time_hours << ":" << obj.departure_time_minutes << "\n";
    return in;
}
