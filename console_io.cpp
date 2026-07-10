#include "console_io.h"
#include "algorithms.h"
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <Windows.h>

using namespace std;

// ============================================================
// Вспомогательные функции
// ============================================================

void exitMenu() {
    string d;
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.clear();
    getline(cin, d);
}

bool isInteger(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit(c)) return false;
    return true;
}

bool isFloat(const string& s) {
    if (s.empty()) return false;
    bool dotSeen = false;
    for (char c : s) {
        if (c == '.') {
            if (dotSeen) return false;
            dotSeen = true;
        }
        else if (!isdigit(c)) return false;
    }
    return true;
}

bool isValidName(const string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (isalpha(c) || c == ' ' || c == '-') continue;
        return false;
    }
    return true;
}

bool safeIntParse(const string& s, int minVal, int maxVal, int& out) {
    if (!isInteger(s)) return false;
    if (s.length() > 9) return false;
    out = stoi(s);
    if (out < minVal || out > maxVal) return false;
    return true;
}

bool safeFloatParse(const string& s, float minVal, float maxVal, float& out) {
    if (!isFloat(s)) return false;
    out = stof(s);
    if (out < minVal || out > maxVal) return false;
    return true;
}

// ============================================================
// Ввод данных работника (для добавления новой записи)
// ============================================================
bool inputWorkerData(DLList* List, Workers& w, int editIndex) {
    string name, tn, hours, salary;
    int hoursValue;
    float salaryValue;
    int RunRepeatCycle = 1;

    w.name = "";
    w.tn = "";
    w.hours = 0;
    w.salary = 0.0;

    while (RunRepeatCycle) {
        cout << "Введите ФИО: ";
        getline(cin, name);
        if (name.empty()) return false;
        if (name.size() >= 76) { cout << "Ошибка: длина ФИО превышает 75 символов.\n"; continue; }
        if (isValidName(name)) RunRepeatCycle = 0;
        else cout << "Ошибка: только буквы, пробел и дефис\n";
    }
    w.name = name;

    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите табельный номер: ";
        getline(cin, tn);
        if (tn.empty()) return false;
        if (tn.size() >= 10) { cout << "Ошибка: длина табельного номера превышает 9 символов.\n"; continue; }
        if (editIndex >= 0) {
            if (!isUniqueTNExcept(List, tn, editIndex)) {
                cout << "Ошибка: табельный номер \"" << tn << "\" уже существует. Введите другой.\n";
                continue;
            }
        }
        else {
            if (!isUniqueTN(List, tn)) {
                cout << "Ошибка: табельный номер \"" << tn << "\" уже существует. Введите другой.\n";
                continue;
            }
        }
        RunRepeatCycle = 0;
    }
    w.tn = tn;

    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите количество часов: ";
        getline(cin, hours);
        if (hours.empty()) return false;
        if (!safeIntParse(hours, 0, 744, hoursValue)) {
            cout << "Ошибка: введите целое число от 0 до 744.\n";
            continue;
        }
        RunRepeatCycle = 0;
    }
    w.hours = hoursValue;

    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите почасовой тариф: ";
        getline(cin, salary);
        if (salary.empty()) return false;
        if (!isFloat(salary)) { cout << "Ошибка: введите число (например, 15.50).\n"; continue; }
        salaryValue = stof(salary);
        if (salaryValue <= 0 || salaryValue > 10000) { cout << "Ошибка: введите число от 0 до 10000.\n"; continue; }
        RunRepeatCycle = 0;
    }
    w.salary = salaryValue;
    return true;
}

// ============================================================
// Редактирование данных работника
// ============================================================
bool inputEditWorkerData(DLList* list, Workers& w, int editIndex) {
    string name, tn, hours, salary;
    int hoursValue;
    float salaryValue;
    int RunRepeatCycle = 1;

    // --- Редактирование ФИО ---
    cout << "Текущее ФИО: " << w.name << endl;
    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите новое ФИО (Enter - оставить без изменений): ";
        getline(cin, name);
        if (name.empty()) {
            RunRepeatCycle = 0;
            continue;
        }
        if (name.size() >= 76) { cout << "Ошибка: длина ФИО превышает 75 символов.\n"; continue; }
        if (isValidName(name)) {
            w.name = name;
            RunRepeatCycle = 0;
        }
        else cout << "Ошибка: только буквы, пробел и дефис.\n";
    }

    // --- Редактирование табельного номера ---
    cout << "Текущий табельный номер: " << w.tn << endl;
    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите новый табельный номер (Enter - оставить без изменений): ";
        getline(cin, tn);
        if (tn.empty()) {
            RunRepeatCycle = 0;
            continue;
        }
        if (tn.size() >= 10) { cout << "Ошибка: длина табельного номера превышает 9 символов.\n"; continue; }
        if (!isUniqueTNExcept(list, tn, editIndex)) {
            cout << "Ошибка: табельный номер \"" << tn << "\" уже существует.\n";
            continue;
        }
        w.tn = tn;
        RunRepeatCycle = 0;
    }

    // --- Редактирование часов ---
    cout << "Текущее количество часов: " << w.hours << endl;
    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите новое количество часов (Enter - оставить без изменений): ";
        getline(cin, hours);
        if (hours.empty()) {
            RunRepeatCycle = 0;
            continue;
        }
        if (!safeIntParse(hours, 0, 744, hoursValue)) {
            cout << "Ошибка: введите целое число от 0 до 744.\n";
            continue;
        }
        w.hours = hoursValue;
        RunRepeatCycle = 0;
    }

    // --- Редактирование тарифа ---
    cout << "Текущий почасовой тариф: " << fixed << setprecision(2) << w.salary << endl;
    RunRepeatCycle = 1;
    while (RunRepeatCycle) {
        cout << "Введите новый тариф (Enter - оставить без изменений): ";
        getline(cin, salary);
        if (salary.empty()) {
            RunRepeatCycle = 0;
            continue;
        }
        if (!isFloat(salary)) { cout << "Ошибка: введите число (например, 15.50).\n"; continue; }
        salaryValue = stof(salary);
        if (salaryValue <= 0 || salaryValue > 10000) {
            cout << "Ошибка: введите число от 0 до 10000.\n";
            continue;
        }
        w.salary = salaryValue;
        RunRepeatCycle = 0;
    }

    return true;
}

// ============================================================
// Вывод базы данных по полям (с расчётом зарплаты)
// ============================================================
void printForward(DLList* List) {
    system("cls");
    if (!List->head) {
        cout << "База данных пуста." << endl;
        return;
    }
    DLNode* curr = List->head;
    int count = 0;
    while (curr != nullptr) {
        cout << "Работник №" << count << endl;
        cout << "ФИО: " << curr->data.name << endl;
        cout << "Табельный номер: " << curr->data.tn << endl;
        cout << "Часы работы: " << curr->data.hours << endl;
        cout << "Почасовой тариф: " << curr->data.salary << endl;
        if (curr->data.hours > 144)
            cout << "Заработная плата: "
            << 0.87 * (144 * (curr->data.salary) + (curr->data.hours - 144) * 2 * (curr->data.salary))
            << " рубля(-ей) (с учётом сверхурочной зарплаты равной "
            << (curr->data.hours - 144) * 2 * (curr->data.salary) * 0.87
            << " рубля(-ей)." << endl << endl;
        else
            cout << "Заработная плата: "
            << (curr->data.hours) * (curr->data.salary) * 0.87 << " рубля(-ей)." << endl << endl;
        count++;
        curr = curr->next;
    }
}

// ============================================================
// Вывод базы данных в виде таблицы
// ============================================================
void printTable(DLList* List) {
    system("cls");
    if (!List->head) {
        cout << "База данных пуста." << endl;
        return;
    }

    // Задаем ширину каждого столбца
    int wNo = 5;
    int wName = 100;
    int wTn = 15;
    int wHours = 8;
    int wRate = 10;
    int wSalary = 12;
    int wOver = 12;

    // Считаем общую ширину таблицы (столбцы + пробелы + палочки |)
    int totalWidth = wNo + wName + wTn + wHours + wRate + wSalary + wOver + 15;

    // --- Ручная подготовка строк шапки ---
    string hNo = "№";
    while (hNo.length() < wNo) hNo += ' ';

    string hName = "ФИО";
    int hNameLen = 0;
    for (int i = 0; i < hName.length(); i++) {
        hNameLen += (hName[i] >= 128) ? 2 : 1;
    }
    while (hNameLen < wName) { hName += ' '; hNameLen++; }

    string hTn = "Таб. №";
    while (hTn.length() < wTn) hTn += ' ';

    string hHours = "Часы";
    while (hHours.length() < wHours) hHours = ' ' + hHours;

    string hRate = "Тариф";
    while (hRate.length() < wRate) hRate = ' ' + hRate;

    string hSalary = "Зарплата";
    while (hSalary.length() < wSalary) hSalary = ' ' + hSalary;

    string hOver = "Сверхур.";
    while (hOver.length() < wOver) hOver = ' ' + hOver;

    // --- Вывод шапки ---
    cout << "| " << hNo
        << "| " << hName
        << "| " << hTn
        << "| " << hHours
        << "| " << hRate
        << "| " << hSalary
        << "| " << hOver
        << "|" << endl;

    cout << string(totalWidth, '-') << endl;

    DLNode* curr = List->head;
    int count = 0;

    while (curr != nullptr) {
        float overtimeSalary = 0, totalSalary = 0;

        if (curr->data.hours > 144) {
            overtimeSalary = (curr->data.hours - 144) * 2 * curr->data.salary * 0.87f;
            totalSalary = (144 * curr->data.salary + (curr->data.hours - 144) * 2 * curr->data.salary) * 0.87f;
        }
        else {
            totalSalary = curr->data.hours * curr->data.salary * 0.87f;
        }

        // --- Ручное выравнивание данных ---
        string indexStr = to_string(count);
        while (indexStr.length() < wNo) indexStr += ' ';

        string nameStr = curr->data.name;
        int nameVisualLen = 0;
        for (int i = 0; i < nameStr.length(); i++) {
            if (nameStr[i] >= 128) {
                nameVisualLen += 2;
            }
            else {
                nameVisualLen += 1;
            }
        }
        while (nameVisualLen < wName) {
            nameStr += ' ';
            nameVisualLen++;
        }

        string tnStr = curr->data.tn;
        while (tnStr.length() < wTn) tnStr += ' ';

        string hoursStr = to_string(curr->data.hours);
        while (hoursStr.length() < wHours) hoursStr = ' ' + hoursStr;

        string rateStr;
        stringstream ssRate;
        ssRate << fixed << setprecision(2) << curr->data.salary;
        rateStr = ssRate.str();
        while (rateStr.length() < wRate) rateStr = ' ' + rateStr;

        string salaryStr;
        stringstream ssSalary;
        ssSalary << fixed << setprecision(2) << totalSalary;
        salaryStr = ssSalary.str();
        while (salaryStr.length() < wSalary) salaryStr = ' ' + salaryStr;

        string overStr;
        if (curr->data.hours > 144) {
            stringstream ssOver;
            ssOver << fixed << setprecision(2) << overtimeSalary;
            overStr = ssOver.str();
        }
        else {
            overStr = "-";
        }
        while (overStr.length() < wOver) overStr = ' ' + overStr;

        // --- Вывод строки данных ---
        cout << "| " << indexStr
            << "| " << nameStr
            << "| " << tnStr
            << "| " << hoursStr
            << "| " << rateStr
            << "| " << salaryStr
            << "| " << overStr
            << "|" << endl;

        curr = curr->next;
        count++;
    }

    cout << string(totalWidth, '-') << endl;
}

// ============================================================
// Интерактивные запросы (выбор поля/порядка)
// ============================================================

// Возвращает: 0 - отмена, 1 - по возрастанию, 2 - по убыванию
int askSortOrder() {
    string input;
    while (true) {
        cout << "Выберите порядок сортировки:\n";
        cout << "1. По возрастанию\n";
        cout << "2. По убыванию\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        cout << "Ошибка ввода. Введите 0-2.\n";
    }
}

SortField askSortField() {
    string input;
    while (true) {
        cout << "Выберите поле для сортировки:\n";
        cout << "1. ФИО\n";
        cout << "2. Табельный номер\n";
        cout << "3. Часы работы\n";
        cout << "4. Почасовой тариф\n";
        cout << "5. Заработная плата\n";
        cout << "6. Сверхурочные\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return FIELD_NONE;
        if (input == "1") return FIELD_NAME;
        if (input == "2") return FIELD_TN;
        if (input == "3") return FIELD_HOURS;
        if (input == "4") return FIELD_SALARY;
        if (input == "5") return FIELD_GROSS_SALARY;
        if (input == "6") return FIELD_OVERTIME;
        cout << "Ошибка ввода. Введите 0-6.\n";
    }
}

SortField askSearchField() {
    string input;
    while (true) {
        cout << "Выберите поле для поиска:\n";
        cout << "1. ФИО\n";
        cout << "2. Табельный номер\n";
        cout << "3. Часы работы\n";
        cout << "4. Почасовой тариф\n";
        cout << "5. Заработная плата\n";
        cout << "6. Сверхурочные\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return FIELD_NONE;
        if (input == "1") return FIELD_NAME;
        if (input == "2") return FIELD_TN;
        if (input == "3") return FIELD_HOURS;
        if (input == "4") return FIELD_SALARY;
        if (input == "5") return FIELD_GROSS_SALARY;
        if (input == "6") return FIELD_OVERTIME;
        cout << "Ошибка ввода. Введите 0-6.\n";
    }
}

SortField askFilterField() {
    string input;
    while (true) {
        cout << "Выберите поле для фильтрации:\n";
        cout << "1. ФИО\n";
        cout << "2. Табельный номер\n";
        cout << "3. Часы работы\n";
        cout << "4. Почасовой тариф\n";
        cout << "5. Заработная плата\n";
        cout << "6. Сверхурочные\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return FIELD_NONE;
        if (input == "1") return FIELD_NAME;
        if (input == "2") return FIELD_TN;
        if (input == "3") return FIELD_HOURS;
        if (input == "4") return FIELD_SALARY;
        if (input == "5") return FIELD_GROSS_SALARY;
        if (input == "6") return FIELD_OVERTIME;
        cout << "Ошибка ввода. Введите 0-6.\n";
    }
}

int askSaveResults() {
    string input;
    while (true) {
        cout << "\nЧто сделать с результатами?\n";
        cout << "1. Сохранить в файл\n";
        cout << "2. Перезаписать динамическую базу данных\n";
        cout << "3. Перезаписать базу и сохранить в файл\n";
        cout << "4. Вернуться назад\n";
        cout << "0. Выйти в меню\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        cout << "Ошибка ввода. Введите 0-4.\n";
    }
}

int askAfterFilter() {
    string input;
    while (true) {
        cout << "\nЧто сделать с результатами?\n";
        cout << "1. Сохранить в файл\n";
        cout << "2. Перезаписать динамическую базу данных\n";
        cout << "3. Перезаписать базу и сохранить в файл\n";
        cout << "4. Дополнительная фильтрация\n";
        cout << "5. Начать фильтрацию заново\n";
        cout << "0. Выйти в меню\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        if (input == "5") return 5;
        cout << "Ошибка ввода. Введите 0-5.\n";
    }
}

int askFilterHoursMode() {
    string input;
    while (true) {
        cout << "\nВыберите критерий фильтрации по часам:\n";
        cout << "1. Больше 144 часов (сверхурочные)\n";
        cout << "2. Меньше или равно 144 часов\n";
        cout << "3. Больше указанного количества часов\n";
        cout << "4. Меньше указанного количества часов\n";
        cout << "5. Больше или равно указанного количества часов\n";
        cout << "6. Меньше или равно указанного количества часов\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        if (input == "5") return 5;
        if (input == "6") return 6;
        cout << "Ошибка ввода. Введите 0-6.\n";
    }
}

int askFilterSalaryMode() {
    string input;
    while (true) {
        cout << "\nВыберите критерий фильтрации по тарифу:\n";
        cout << "1. Больше указанного тарифа\n";
        cout << "2. Меньше указанного тарифа\n";
        cout << "3. Больше или равно указанного тарифа\n";
        cout << "4. Меньше или равно указанного тарифа\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        cout << "Ошибка ввода. Введите 0-4.\n";
    }
}

int askFilterGrossSalaryMode() {
    string input;
    while (true) {
        cout << "\nВыберите критерий фильтрации по заработной плате:\n";
        cout << "1. Больше указанной зарплаты\n";
        cout << "2. Меньше указанной зарплаты\n";
        cout << "3. Больше или равно указанной зарплаты\n";
        cout << "4. Меньше или равно указанной зарплаты\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        cout << "Ошибка ввода. Введите 0-4.\n";
    }
}

int askFilterOvertimeMode() {
    string input;
    while (true) {
        cout << "\nВыберите критерий фильтрации по сверхурочным:\n";
        cout << "1. Наличие сверхурочных\n";
        cout << "2. Отсутствие сверхурочных\n";
        cout << "3. Больше указанной суммы\n";
        cout << "4. Меньше указанной суммы\n";
        cout << "5. Больше или равно указанной суммы\n";
        cout << "6. Меньше или равно указанной суммы\n";
        cout << "0. Отмена\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty() || input == "0") return 0;
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        if (input == "5") return 5;
        if (input == "6") return 6;
        cout << "Ошибка ввода. Введите 0-6.\n";
    }
}

bool confirmAction(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    if (input == "y" || input == "Y" || input == "н" || input == "Н") return true;
    return false;
}

int askEditField() {
    string input;
    while (true) {
        cout << "\nВыберите поле для редактирования:\n";
        cout << "1. ФИО\n";
        cout << "2. Табельный номер\n";
        cout << "3. Часы\n";
        cout << "4. Тариф\n";
        cout << "0. Назад к списку работников\n";
        cout << "(Enter - выйти в главное меню)\n";
        cout << "Ваш выбор: ";
        getline(cin, input);
        if (input.empty()) return -1;  // В главное меню
        if (input == "0") return 0;   // Назад к списку
        if (input == "1") return 1;
        if (input == "2") return 2;
        if (input == "3") return 3;
        if (input == "4") return 4;
        cout << "Ошибка ввода. Введите 0-4.\n";
    }
}
