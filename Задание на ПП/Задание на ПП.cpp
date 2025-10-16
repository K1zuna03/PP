#include <iostream>
#include <fstream>
#include <string>
#include <limits> // Очистка буфкра ввода

using namespace std;

// Функцияя для вычисления суммы четных чисел Фибоначчи, не превышающих лимит
unsigned long long sumEvenFibonacci(unsigned long long limit) {
    if (limit < 2) return 0;

    unsigned long long sum = 0;
    unsigned long long a = 1, b = 1, c = a + b;

    while (c <= limit) {
        if (c % 2 == 0) {
            sum += c;
        }
        a = b;
        b = c;
        c = a + b;
    }

    return sum;
}

bool readLimitFromFile(const string& filename, unsigned long long& limit) {
    ifstream inputFile(filename);
    if (!inputFile.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        cerr << "Проверьте:" << endl;
        cerr << "1. Существует ли файл" << endl;
        cerr << "2. Правильно ли указано имя и расширение файла" << endl;
        cerr << "3. Находится ли файл в правильной директории" << endl;
        return false;
    }

    if (!(inputFile >> limit)) {
        cerr << "Ошибка: файл не содержит корректное число" << endl;
        inputFile.close();
        return false;
    }

    // Проверка на отрицательное число в файле
    if (static_cast<long long>(limit) < 0) {
        cerr << "Ошибка: в файле содержится отрицательное число" << endl;
        inputFile.close();
        return false;
    }

    inputFile.close();
    return true;
}

int main() {
    setlocale(LC_ALL, "");

    int choice;
    unsigned long long limit;
    string filename;

    do {
        cout << "Выберите способ ввода:\n";
        cout << "1. Консоль\n";
        cout << "2. Файл\n";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число 1 или 2\n";
            continue;
        }

        if (choice == 1) {
            cout << "Введите максимальное значение (limit): ";
            while (!(cin >> limit) || static_cast<long long>(limit) < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (static_cast<long long>(limit) < 0) {
                    cout << "Ошибка: введите положительное число: ";
                }
                else {
                    cout << "Ошибка: введите корректное число: ";
                }
            }
            break;
        }
        else if (choice == 2) {
            cout << "Введите имя файла для ввода: ";
            cin >> filename;

            if (readLimitFromFile(filename, limit)) {
                break;
            }

            // Команда для повторного ввода при допущении ошибки
            cout << "Хотите попробовать другой файл? (1 - да, 0 - нет): ";
            int tryAgain;
            cin >> tryAgain;
            if (!tryAgain) {
                return 1;
            }
        }
        else {
            cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (true);

    unsigned long long sum = sumEvenFibonacci(limit);

    // Вывод результата
    cout << "Выберите способ вывода:\n";
    cout << "1. Консоль\n";
    cout << "2. Файл\n";
    cin >> choice;

    if (choice == 1) {
        cout << "Сумма всех чётных чисел Фибоначчи, не превышающих "
            << limit << ", равна: " << sum << endl;
    }
    else if (choice == 2) {
        cout << "Введите имя файла для вывода: ";
        cin >> filename;

        ofstream outputFile(filename);
        if (!outputFile.is_open()) {
            cerr << "Ошибка: не удалось создать/открыть файл для записи\n";
            return 1;
        }

        outputFile << "Сумма всех чётных чисел Фибоначчи, не превышающих "
            << limit << ", равна: " << sum << endl;
        outputFile.close();

        cout << "Результат успешно записан в файл '" << filename << "'\n";
    }
    else {
        cerr << "Неверный выбор вывода!\n";
        return 1;
    }

    return 0;
}