#include "algorithms.h"
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>

using namespace std;

// ============================================================
// Расчёт заработной платы
// ============================================================

// Начисленная (брутто) зарплата
// Часы > 144: обычные часы * тариф + сверхурочные * тариф * 2
float calculateGrossSalary(const Workers& w) {
    if (w.hours > 144) {
        return 144 * w.salary + (w.hours - 144) * 2 * w.salary;
    }
    return w.hours * w.salary;
}

// Зарплата за вычетом НДФЛ 13%
float calculateNetSalary(const Workers& w) {
    return calculateGrossSalary(w) * 0.87f;
}

// Сумма сверхурочных (брутто)
float calculateOvertime(const Workers& w) {
    if (w.hours > 144) {
        return (w.hours - 144) * 2 * w.salary;
    }
    return 0.0f;
}

// ============================================================
// Сравнение строк (посимвольное, для кодировки Windows-1251)
// ============================================================
int compareStrings(const string& s1, const string& s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] < s2[i]) return -1;
        if (s1[i] > s2[i]) return 1;
        i++;
    }
    if (s1.length() < s2.length()) return -1;
    if (s1.length() > s2.length()) return 1;
    return 0;
}

// ============================================================
// Сравнение двух работников по полю
// ============================================================
int compareWorkers(const Workers& a, const Workers& b, SortField field) {
    switch (field) {
    case FIELD_NAME:
        return compareStrings(a.name, b.name);
    case FIELD_TN:
        return compareStrings(a.tn, b.tn);
    case FIELD_HOURS:
        if (a.hours < b.hours) return -1;
        if (a.hours > b.hours) return 1;
        return 0;
    case FIELD_SALARY:
        if (a.salary < b.salary) return -1;
        if (a.salary > b.salary) return 1;
        return 0;
    case FIELD_GROSS_SALARY: {
        float ga = calculateNetSalary(a);
        float gb = calculateNetSalary(b);
        if (ga < gb) return -1;
        if (ga > gb) return 1;
        return 0;
    }
    case FIELD_OVERTIME: {
        float oa = calculateOvertime(a) * 0.87f;
        float ob = calculateOvertime(b) * 0.87f;
        if (oa < ob) return -1;
        if (oa > ob) return 1;
        return 0;
    }
    }
    return 0;
}

// ============================================================
// Быстрая сортировка Хоара (на динамическом массиве, по любому полю)
// Список конвертируется в массив, сортируется, результат
// записывается обратно в список.
// ============================================================

// Разделение Хоара: выбирает опорный элемент (середина),
// переставляет элементы так, что слева — меньше/равны,
// справа — больше/равны (для возрастания).
// Возвращает индекс разделения.
static int hoarePartition(DynArray* arr, int low, int high, SortField field, bool ascending) {
    // Опорный элемент — середина диапазона
    int pivotIdx = (low + high) / 2;
    Workers pivot = arr->data[pivotIdx];

    int i = low - 1;
    int j = high + 1;

    while (true) {
        // Ищем элемент слева, который больше/равен опорному (для возрастания)
        do {
            i++;
        } while (i <= high && compareWorkers(arr->data[i], pivot, field) < 0 && ascending ||
                 compareWorkers(arr->data[i], pivot, field) > 0 && !ascending);

        // Ищем элемент справа, который меньше/равен опорному (для возрастания)
        do {
            j--;
        } while (j >= low && compareWorkers(arr->data[j], pivot, field) > 0 && ascending ||
                 compareWorkers(arr->data[j], pivot, field) < 0 && !ascending);

        if (i >= j) return j;

        // Обмен элементов
        Workers temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

// Рекурсивная реализация быстрой сортировки Хоара
static void quickSortHoareImpl(DynArray* arr, int low, int high, SortField field, bool ascending) {
    if (low < high) {
        int pi = hoarePartition(arr, low, high, field, ascending);
        quickSortHoareImpl(arr, low, pi, field, ascending);
        quickSortHoareImpl(arr, pi + 1, high, field, ascending);
    }
}

// Обёртка: сортировка списка через конвертацию в массив
void quickSortHoare(DLList* list, SortField field, bool ascending) {
    // Конвертируем список в динамический массив
    DynArray arr;
    listToArray(list, &arr);

    // Сортируем массив алгоритмом Хоара
    quickSortHoareImpl(&arr, 0, arr.size - 1, field, ascending);

    // Записываем отсортированные данные обратно в список
    arrayToList(&arr, list);

    // Освобождаем память массива
    freeArray(&arr);
}

// ============================================================
// Вспомогательные функции валидации строк
// (для ручного разбора без STL)
// ============================================================

// Проверка: строка состоит только из цифр
static bool isDigitsOnly(const string& s) {
    if (s.empty()) return false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// Проверка: строка является числом (целым или дробным)
static bool isNumeric(const string& s) {
    if (s.empty()) return false;
    bool dotSeen = false;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '.') {
            if (dotSeen) return false;
            dotSeen = true;
        }
        else if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// Регистронезависимый поиск подстроки (для Windows-1251 кириллицы)
static bool containsSubstring(const string& haystack, const string& needle) {
    if (needle.empty() || haystack.empty()) return false;
    int hLen = (int)haystack.length();
    int nLen = (int)needle.length();
    for (int i = 0; i <= hLen - nLen; i++) {
        bool match = true;
        for (int j = 0; j < nLen; j++) {
            char c1 = tolower((unsigned char)haystack[i + j]);
            char c2 = tolower((unsigned char)needle[j]);
            if (c1 != c2) { match = false; break; }
        }
        if (match) return true;
    }
    return false;
}

// ============================================================
// Линейный поиск по списку
// ============================================================
int linearSearch(DLList* list, SortField field, const string& value, DLList* results) {
    DLNode* curr = list->head;
    int index = 0;
    int foundCount = 0;

    // Ширина столбцов таблицы
    int wNo = 5, wName = 100, wTn = 15, wHours = 8, wRate = 10, wSalary = 12, wOver = 12;
    int totalWidth = wNo + wName + wTn + wHours + wRate + wSalary + wOver + 15;

    // --- Ручная подготовка строк шапки ---
    string hNo = "№"; while (hNo.length() < wNo) hNo += ' ';
    string hName = "ФИО"; int hNameLen = 0;
    for (int i = 0; i < hName.length(); i++) hNameLen += (hName[i] >= 128) ? 2 : 1;
    while (hNameLen < wName) { hName += ' '; hNameLen++; }
    string hTn = "Таб. №"; while (hTn.length() < wTn) hTn += ' ';
    string hHours = "Часы"; while (hHours.length() < wHours) hHours = ' ' + hHours;
    string hRate = "Тариф"; while (hRate.length() < wRate) hRate = ' ' + hRate;
    string hSalary = "Зарплата"; while (hSalary.length() < wSalary) hSalary = ' ' + hSalary;
    string hOver = "Сверхур."; while (hOver.length() < wOver) hOver = ' ' + hOver;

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

    while (curr != nullptr) {
        bool match = false;

        switch (field) {
        case FIELD_NAME:
            match = containsSubstring(curr->data.name, value);
            break;
        case FIELD_TN:
            match = containsSubstring(curr->data.tn, value);
            break;
        case FIELD_HOURS: {
            if (isDigitsOnly(value)) {
                int targetHours = atoi(value.c_str());
                match = (curr->data.hours == targetHours);
            }
            break;
        }
        case FIELD_SALARY: {
            if (isNumeric(value)) {
                float targetSalary = (float)atof(value.c_str());
                match = (curr->data.salary == targetSalary);
            }
            break;
        }
        case FIELD_GROSS_SALARY: {
            if (isNumeric(value)) {
                float targetGross = (float)atof(value.c_str());
                float gross = calculateNetSalary(curr->data);
                match = (gross == targetGross);
            }
            break;
        }
        case FIELD_OVERTIME: {
            if (isNumeric(value)) {
                float targetOvertime = (float)atof(value.c_str());
                float overtime = calculateOvertime(curr->data) * 0.87f;
                match = (overtime == targetOvertime);
            }
            break;
        }
        }

        if (match) {
            foundCount++;
            push_back(results, curr->data);

            float overtimeSalary = 0, totalSalary = 0;
            if (curr->data.hours > 144) {
                overtimeSalary = (curr->data.hours - 144) * 2 * curr->data.salary * 0.87f;
                totalSalary = (144 * curr->data.salary + (curr->data.hours - 144) * 2 * curr->data.salary) * 0.87f;
            }
            else {
                totalSalary = curr->data.hours * curr->data.salary * 0.87f;
            }

            string indexStr = to_string(foundCount - 1);
            while (indexStr.length() < wNo) indexStr += ' ';

            string nameStr = curr->data.name;
            int nameVisualLen = 0;
            for (int i = 0; i < nameStr.length(); i++) {
                nameVisualLen += (nameStr[i] >= 128) ? 2 : 1;
            }
            while (nameVisualLen < wName) { nameStr += ' '; nameVisualLen++; }

            string tnStr = curr->data.tn;
            while (tnStr.length() < wTn) tnStr += ' ';

            string hoursStr = to_string(curr->data.hours);
            while (hoursStr.length() < wHours) hoursStr = ' ' + hoursStr;

            stringstream ssRate; ssRate << fixed << setprecision(2) << curr->data.salary;
            string rateStr = ssRate.str();
            while (rateStr.length() < wRate) rateStr = ' ' + rateStr;

            stringstream ssSalary; ssSalary << fixed << setprecision(2) << totalSalary;
            string salaryStr = ssSalary.str();
            while (salaryStr.length() < wSalary) salaryStr = ' ' + salaryStr;

            string overStr;
            if (curr->data.hours > 144) {
                stringstream ssOver; ssOver << fixed << setprecision(2) << overtimeSalary;
                overStr = ssOver.str();
            }
            else overStr = "-";
            while (overStr.length() < wOver) overStr = ' ' + overStr;

            cout << "| " << indexStr
                << "| " << nameStr
                << "| " << tnStr
                << "| " << hoursStr
                << "| " << rateStr
                << "| " << salaryStr
                << "| " << overStr
                << "|" << endl;
        }

        curr = curr->next;
        index++;
    }

    cout << string(totalWidth, '-') << endl;

    return foundCount;
}

// ============================================================
// Фильтрация записей по полю с режимом сравнения
// filterMode: 0-подстрока, 1->144, 2-<=144, 3->N, 4-<N, 5->тариф, 6-<тариф, 7->=N, 8-<=N, 9->=тариф, 10-<=тариф
// ============================================================
int filterByField(DLList* list, SortField field, const string& value, int filterMode, DLList* results) {
    DLNode* curr = list->head;
    int foundCount = 0;

    // Ширина столбцов таблицы
    int wNo = 5, wName = 100, wTn = 15, wHours = 8, wRate = 10, wSalary = 12, wOver = 12;
    int totalWidth = wNo + wName + wTn + wHours + wRate + wSalary + wOver + 15;

    // --- Шапка таблицы ---
    string hNo = "№"; while (hNo.length() < wNo) hNo += ' ';
    string hName = "ФИО"; int hNameLen = 0;
    for (int i = 0; i < hName.length(); i++) hNameLen += (hName[i] >= 128) ? 2 : 1;
    while (hNameLen < wName) { hName += ' '; hNameLen++; }
    string hTn = "Таб. №"; while (hTn.length() < wTn) hTn += ' ';
    string hHours = "Часы"; while (hHours.length() < wHours) hHours = ' ' + hHours;
    string hRate = "Тариф"; while (hRate.length() < wRate) hRate = ' ' + hRate;
    string hSalary = "Зарплата"; while (hSalary.length() < wSalary) hSalary = ' ' + hSalary;
    string hOver = "Сверхур."; while (hOver.length() < wOver) hOver = ' ' + hOver;

    cout << "| " << hNo
        << "| " << hName
        << "| " << hTn
        << "| " << hHours
        << "| " << hRate
        << "| " << hSalary
        << "| " << hOver
        << "|" << endl;
    cout << string(totalWidth, '-') << endl;

    while (curr != nullptr) {
        bool match = false;

        switch (filterMode) {
        case 0: // Подстрока (ФИО, таб. номер)
            if (field == FIELD_NAME)
                match = containsSubstring(curr->data.name, value);
            else if (field == FIELD_TN)
                match = containsSubstring(curr->data.tn, value);
            break;
        case 1: // Часы > 144 (сверхурочные)
            match = (curr->data.hours > 144);
            break;
        case 2: // Часы <= 144 (без сверхурочных)
            match = (curr->data.hours <= 144);
            break;
        case 3: // Часы > value
            if (isDigitsOnly(value))
                match = (curr->data.hours > atoi(value.c_str()));
            break;
        case 4: // Часы < value
            if (isDigitsOnly(value))
                match = (curr->data.hours < atoi(value.c_str()));
            break;
        case 5: // Тариф > value
            if (isNumeric(value))
                match = (curr->data.salary > (float)atof(value.c_str()));
            break;
        case 6: // Тариф < value
            if (isNumeric(value))
                match = (curr->data.salary < (float)atof(value.c_str()));
            break;
        case 7: // Часы >= value
            if (isDigitsOnly(value))
                match = (curr->data.hours >= atoi(value.c_str()));
            break;
        case 8: // Часы <= value
            if (isDigitsOnly(value))
                match = (curr->data.hours <= atoi(value.c_str()));
            break;
        case 9: // Тариф >= value
            if (isNumeric(value))
                match = (curr->data.salary >= (float)atof(value.c_str()));
            break;
        case 10: // Тариф <= value
            if (isNumeric(value))
                match = (curr->data.salary <= (float)atof(value.c_str()));
            break;
        case 11: // Зарплата > value
            if (isNumeric(value))
                match = (calculateNetSalary(curr->data) > (float)atof(value.c_str()));
            break;
        case 12: // Зарплата < value
            if (isNumeric(value))
                match = (calculateNetSalary(curr->data) < (float)atof(value.c_str()));
            break;
        case 13: // Зарплата >= value
            if (isNumeric(value))
                match = (calculateNetSalary(curr->data) >= (float)atof(value.c_str()));
            break;
        case 14: // Зарплата <= value
            if (isNumeric(value))
                match = (calculateNetSalary(curr->data) <= (float)atof(value.c_str()));
            break;
        case 15: // Сверхурочные > value
            if (isNumeric(value))
                match = (calculateOvertime(curr->data) * 0.87f > (float)atof(value.c_str()));
            break;
        case 16: // Сверхурочные < value
            if (isNumeric(value))
                match = (calculateOvertime(curr->data) * 0.87f < (float)atof(value.c_str()));
            break;
        case 17: // Сверхурочные >= value
            if (isNumeric(value))
                match = (calculateOvertime(curr->data) * 0.87f >= (float)atof(value.c_str()));
            break;
        case 18: // Сверхурочные <= value
            if (isNumeric(value))
                match = (calculateOvertime(curr->data) * 0.87f <= (float)atof(value.c_str()));
            break;
        case 19: // Наличие сверхурочных
            match = (curr->data.hours > 144);
            break;
        case 20: // Отсутствие сверхурочных
            match = (curr->data.hours <= 144);
            break;
        }

        if (match) {
            foundCount++;
            push_back(results, curr->data);

            float overtimeSalary = 0, totalSalary = 0;
            if (curr->data.hours > 144) {
                overtimeSalary = (curr->data.hours - 144) * 2 * curr->data.salary * 0.87f;
                totalSalary = (144 * curr->data.salary + (curr->data.hours - 144) * 2 * curr->data.salary) * 0.87f;
            }
            else {
                totalSalary = curr->data.hours * curr->data.salary * 0.87f;
            }

            string indexStr = to_string(foundCount - 1);
            while (indexStr.length() < wNo) indexStr += ' ';

            string nameStr = curr->data.name;
            int nameVisualLen = 0;
            for (int i = 0; i < nameStr.length(); i++) {
                nameVisualLen += (nameStr[i] >= 128) ? 2 : 1;
            }
            while (nameVisualLen < wName) { nameStr += ' '; nameVisualLen++; }

            string tnStr = curr->data.tn;
            while (tnStr.length() < wTn) tnStr += ' ';

            string hoursStr = to_string(curr->data.hours);
            while (hoursStr.length() < wHours) hoursStr = ' ' + hoursStr;

            stringstream ssRate; ssRate << fixed << setprecision(2) << curr->data.salary;
            string rateStr = ssRate.str();
            while (rateStr.length() < wRate) rateStr = ' ' + rateStr;

            stringstream ssSalary; ssSalary << fixed << setprecision(2) << totalSalary;
            string salaryStr = ssSalary.str();
            while (salaryStr.length() < wSalary) salaryStr = ' ' + salaryStr;

            string overStr;
            if (curr->data.hours > 144) {
                stringstream ssOver; ssOver << fixed << setprecision(2) << overtimeSalary;
                overStr = ssOver.str();
            }
            else overStr = "-";
            while (overStr.length() < wOver) overStr = ' ' + overStr;

            cout << "| " << indexStr
                << "| " << nameStr
                << "| " << tnStr
                << "| " << hoursStr
                << "| " << rateStr
                << "| " << salaryStr
                << "| " << overStr
                << "|" << endl;
        }

        curr = curr->next;
    }

    cout << string(totalWidth, '-') << endl;
    return foundCount;
}
