#include <iostream>
#include <locale>
#include <Windows.h>

#include "data.h"
#include "console_io.h"
#include "command_processor.h"

using namespace std;

int main() {
    // Настройка консоли для корректного отображения кириллицы
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Инициализация базы данных (пустой двусвязный список)
    DLList w;
    w.head = nullptr;

    // Главный цикл программы
    int sel;
    bool running = true;
    while (running) {
        sel = selectMenu();

        if (sel == -2) continue;   // Пустой ввод - повторить
        if (sel == -1) {           // Некорректный ввод
            cout << "\nОшибка ввода. Введите число от 0 до 9." << endl;
            exitMenu();
            continue;
        }

        running = processCommand(sel, &w);
    }

    // Очистка памяти и завершение работы
    system("cls");
    cout << "Убедитесь, что вы сохранили все изменения в файл!" << endl;
    clear(&w);
    cout << "Завершение работы программы." << endl;

    return 0;
}
