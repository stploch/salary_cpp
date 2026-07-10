#include "command_processor.h"
#include "console_io.h"
#include "file_io.h"
#include "algorithms.h"
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <Windows.h>

using namespace std;

// ============================================================
// Главное меню
// ============================================================
int selectMenu() {
    int select;
    system("cls");
    cout << "================================================" << endl;
    cout << "         Заработная плата v. 1.0.0              " << endl;
    cout << "================================================" << endl;
    cout << " 1.  Добавить запись" << endl;
    cout << " 2.  Редактировать запись по номеру" << endl;
    cout << " 3.  Удалить запись по номеру" << endl;
    cout << "------------------------------------------------" << endl;
    cout << " 4.  Вывести базу по полям" << endl;
    cout << " 5.  Вывести базу в виде таблицы" << endl;
    cout << "------------------------------------------------" << endl;
    cout << " 6.  Взаимодействие с базой" << endl;
    cout << "------------------------------------------------" << endl;
    cout << " 7.  Сортировка записей" << endl;
    cout << " 8.  Поиск записи" << endl;
    cout << " 9.  Фильтрация записей" << endl;
    cout << "------------------------------------------------" << endl;
    cout << " 0.  Выход из программы" << endl;
    cout << "================================================" << endl << endl;
    cout << "Ваш выбор: ";

    string input;
    getline(cin, input);
    if (input.empty()) return -2;
    for (char c : input) if (!isdigit(c)) return -1;
    select = stoi(input);
    return select;
}

// ============================================================
// Подменю: Взаимодействие с базой
// ============================================================
int selectDatabaseMenu() {
    int select;
    system("cls");
    cout << "================================================" << endl;
    cout << "         Взаимодействие с базой                 " << endl;
    cout << "================================================" << endl;
    cout << " 1.  Сохранить базу в файл" << endl;
    cout << " 2.  Загрузить базу из файла" << endl;
    cout << " 3.  Удалить файл базы данных" << endl;
    cout << " 4.  Очистить базу данных в памяти" << endl;
    cout << "------------------------------------------------" << endl;
    cout << " 0.  Назад в главное меню" << endl;
    cout << "================================================" << endl << endl;
    cout << "Ваш выбор: ";

    string input;
    getline(cin, input);
    if (input.empty()) return 0;
    for (char c : input) if (!isdigit(c)) return -1;
    select = stoi(input);
    return select;
}

// ============================================================
// Сохранение результатов в файл
// ============================================================
static bool saveResultsToFile(DLList* results) {
    string filename = getFileName();
    if (filename.empty()) return false;

    bool isBinary;
    if (hasExtension(filename)) {
        isBinary = isBinaryExtension(filename);
    } else {
        int formatChoice = chooseFormat();
        if (formatChoice == 0) { cout << "Операция отменена.\n"; return false; }
        isBinary = (formatChoice == 2);
    }

    ofstream outFile = new_DB(filename, isBinary);
    if (!outFile.fail()) {
        save_DB(outFile, results, isBinary);
        outFile.close();
        if (!outFile.fail()) {
            cout << "Данные успешно сохранены в файл \"" << filename << "\".\n";
            return true;
        }
        else cerr << "Ошибка при записи в файл.\n";
    }
    return false;
}

// ============================================================
// Перезапись базы и запись в файл
// ============================================================
static void overwriteAndSave(DLList* list, DLList* results, int found, const string& label) {
    clear(list);
    DLNode* curr = results->head;
    while (curr) {
        push_back(list, curr->data);
        curr = curr->next;
    }
    cout << "База данных перезаписана результатами " << label << " (" << found << " записей).\n";

    string filename = getFileName();
    if (filename.empty()) { cout << "Сохранение в файл отменено.\n"; return; }

    bool isBinary;
    if (hasExtension(filename)) {
        isBinary = isBinaryExtension(filename);
    } else {
        int formatChoice = chooseFormat();
        if (formatChoice == 0) { cout << "Операция отменена.\n"; return; }
        isBinary = (formatChoice == 2);
    }

    ofstream outFile = new_DB(filename, isBinary);
    if (!outFile.fail()) {
        save_DB(outFile, list, isBinary);
        outFile.close();
        if (!outFile.fail()) cout << "База сохранена в файл \"" << filename << "\".\n";
        else cerr << "Ошибка при записи в файл.\n";
    }
}

// ============================================================
// Обработка команд подменю взаимодействия с базой
// ============================================================
bool processDatabaseCommand(int sel, DLList* list) {

    // --- 1. Сохранить базу в файл ---
    if (sel == 1) {
        system("cls");
        cout << "=== Сохранение базы в файл ===\n\n";
        string filename = getFileName();
        if (filename.empty()) { exitMenu(); return true; }

        bool isBinary;
        if (hasExtension(filename)) {
            isBinary = isBinaryExtension(filename);
        } else {
            int formatChoice = chooseFormat();
            if (formatChoice == 0) { cout << "Операция отменена.\n"; exitMenu(); return true; }
            isBinary = (formatChoice == 2);
        }

        ofstream outFile = new_DB(filename, isBinary);
        if (!outFile.fail()) {
            save_DB(outFile, list, isBinary);
            outFile.close();
            if (!outFile.fail()) cout << "Файл успешно создан и данные сохранены." << endl;
            else cerr << "Произошла ошибка при записи в файл." << endl;
        }
        else {
            cout << "Сохранение отменено." << endl;
        }
        exitMenu();
    }

    // --- 2. Загрузить базу из файла ---
    else if (sel == 2) {
        system("cls");
        cout << "=== Загрузка базы из файла ===\n\n";
        string filename = getFileName();
        if (filename.empty()) { exitMenu(); return true; }

        bool isBinary;
        if (hasExtension(filename)) {
            isBinary = isBinaryExtension(filename);
        } else {
            int formatChoice = chooseFormat();
            if (formatChoice == 0) { cout << "Операция отменена.\n"; exitMenu(); return true; }
            isBinary = (formatChoice == 2);
        }

        load_DB(filename, list, isBinary);
        exitMenu();
    }

    // --- 3. Удалить файл базы данных ---
    else if (sel == 3) {
        system("cls");
        cout << "=== Удаление файла базы данных ===\n\n";
        string filename = getFileName();
        if (filename.empty()) { exitMenu(); return true; }

        bool isBinary;
        if (hasExtension(filename)) {
            isBinary = isBinaryExtension(filename);
        } else {
            int formatChoice = chooseFormat();
            if (formatChoice == 0) { cout << "Операция отменена.\n"; exitMenu(); return true; }
            isBinary = (formatChoice == 2);
        }

        string fullFilename = addExtension(filename, isBinary);

        if (!fileExists(fullFilename)) {
            cout << "Файл \"" << fullFilename << "\" не найден.\n";
            exitMenu();
            return true;
        }

        if (confirmAction("Вы уверены, что хотите удалить файл \"" + fullFilename + "\"? (y - да, n - нет): ")) {
            remove_DB(fullFilename);
        }
        else {
            cout << "Удаление отменено.\n";
        }
        exitMenu();
    }

    // --- 4. Очистить базу в памяти ---
    else if (sel == 4) {
        system("cls");
        cout << "=== Очистка базы данных в памяти ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных уже пуста.\n";
            exitMenu();
            return true;
        }

        printTable(list);

        if (confirmAction("\nВы уверены, что хотите очистить всю базу данных в памяти? (y - да, n - нет): ")) {
            clear(list);
            cout << "База данных в памяти успешно очищена.\n";
        }
        else {
            cout << "Очистка отменена.\n";
        }
        exitMenu();
    }

    return true;
}

// ============================================================
// Обработка команд пользователя (главное меню)
// ============================================================
bool processCommand(int sel, DLList* list) {

    // --- Выход ---
    if (sel == 0) {
        string confirm;
        while (true) {
            cout << "\nНапоминание: убедитесь, что вы сохранили все изменения в файл!\n";
            cout << "Вы уверены, что хотите завершить работу программы? (y - да, n - нет): ";
            getline(cin, confirm);
            if (confirm == "y" || confirm == "Y" || confirm == "н" || confirm == "Н") {
                return false;
            }
            cout << "Возврат в меню.\n";
            exitMenu();
            return true;
        }
    }

    // --- 1. Добавить запись ---
    else if (sel == 1) {
        system("cls");
        cout << "=== Добавление записи ===\n";
        cout << "(Введите пустую строку в ФИО для отмены)\n\n";
        Workers w;
        if (inputWorkerData(list, w, -1)) {
            push_back(list, w);
            cout << "\nЗапись успешно добавлена.\n";
        }
        else {
            cout << "Возврат в меню...\n";
        }
        exitMenu();
    }

    // --- 2. Редактировать запись по номеру ---
    else if (sel == 2) {
        system("cls");
        cout << "=== Редактирование записи ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных пуста.\n";
            exitMenu();
            return true;
        }

        // Цикл выбора работника
        while (true) {
            system("cls");
            cout << "=== Редактирование записи ===\n\n";
            printTable(list);

            string indexStr;
            cout << "Введите номер записи (от 0 до " << listSize(list) - 1 << ") (Enter - выход в меню): ";
            getline(cin, indexStr);
            if (indexStr.empty()) { break; } // В главное меню
            int index;
            if (!safeIntParse(indexStr, 0, listSize(list) - 1, index)) {
            cout << "Ошибка: неверный номер записи. Попробуйте снова.\n";
                exitMenu();
                continue;
            }

            DLNode* node = getNodeAt(list, index);
            if (!node) {
                cout << "Ошибка: запись не найдена.\n";
                exitMenu();
                continue;
            }

            // Цикл меню полей
            while (true) {
                cout << "\n--- Запись #" << index << " ---\n";
                cout << "ФИО: " << node->data.name << endl;
                cout << "Табельный номер: " << node->data.tn << endl;
                cout << "Часы: " << node->data.hours << endl;
                cout << "Тариф: " << fixed << setprecision(2) << node->data.salary << endl;

                int fieldChoice = askEditField();
                if (fieldChoice == -1) { return true; } // Enter - в главное меню
                if (fieldChoice == 0) { break; }        // Назад к списку работников

                // --- Редактирование выбранного поля ---
                if (fieldChoice == 1) {
                    // ФИО
                    string newName;
                    while (true) {
                        cout << "Введите новое ФИО: ";
                        getline(cin, newName);
                        if (newName.empty()) { cout << "Отмена.\n"; break; }
                        if (newName.size() >= 76) { cout << "Ошибка: длина ФИО превышает 75 символов.\n"; continue; }
                        if (isValidName(newName)) {
                            node->data.name = newName;
                            cout << "ФИО обновлено.\n";
                            break;
                        }
                        cout << "Ошибка: только буквы, пробел и дефис.\n";
                    }
                }
                else if (fieldChoice == 2) {
                    // Табельный номер
                    string newTn;
                    while (true) {
                        cout << "Введите новый табельный номер: ";
                        getline(cin, newTn);
                        if (newTn.empty()) { cout << "Отмена.\n"; break; }
                        if (newTn.size() >= 10) { cout << "Ошибка: длина табельного номера превышает 9 символов.\n"; continue; }
                        if (!isUniqueTNExcept(list, newTn, index)) {
                            cout << "Ошибка: табельный номер \"" << newTn << "\" уже существует.\n";
                            continue;
                        }
                        node->data.tn = newTn;
                        cout << "Табельный номер обновлён.\n";
                        break;
                    }
                }
                else if (fieldChoice == 3) {
                    // Часы
                    string hoursStr;
                    int hoursValue;
                    while (true) {
                        cout << "Введите новые часы: ";
                        getline(cin, hoursStr);
                        if (hoursStr.empty()) { cout << "Отмена.\n"; break; }
                        if (!safeIntParse(hoursStr, 0, 744, hoursValue)) {
                            cout << "Ошибка: введите целое число от 0 до 744.\n";
                            continue;
                        }
                        node->data.hours = hoursValue;
                        cout << "Часы обновлены.\n";
                        break;
                    }
                }
                else if (fieldChoice == 4) {
                    // Тариф
                    string salaryStr;
                    float salaryValue;
                    while (true) {
                        cout << "Введите новый тариф: ";
                        getline(cin, salaryStr);
                        if (salaryStr.empty()) { cout << "Отмена.\n"; break; }
                        if (!isFloat(salaryStr)) { cout << "Ошибка: введите число (например, 15.50).\n"; continue; }
                        salaryValue = stof(salaryStr);
                        if (salaryValue <= 0 || salaryValue > 10000) {
                            cout << "Ошибка: введите число от 0 до 10000.\n";
                            continue;
                        }
                        node->data.salary = salaryValue;
                        cout << "Тариф обновлён.\n";
                        break;
                    }
                }
            }
        }
    }

    // --- 3. Удалить запись по номеру ---
    else if (sel == 3) {
        system("cls");
        cout << "=== Удаление записи по номеру ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных пуста.\n";
            exitMenu();
            return true;
        }

        printTable(list);

        string indexStr;
        int index;
        while (true) {
            cout << "Введите номер записи (от 0 до " << listSize(list) - 1 << ") (Enter - отмена): ";
            getline(cin, indexStr);
            if (indexStr.empty()) { cout << "Операция отменена.\n"; break; }
            if (safeIntParse(indexStr, 0, listSize(list) - 1, index)) break;
            cout << "Ошибка: неверный номер записи. Попробуйте снова.\n";
        }
        if (indexStr.empty()) { exitMenu(); return true; }

        DLNode* node = getNodeAt(list, index);
        if (node) {
            cout << "\n--- Удаляемая запись #" << index << " ---\n";
            cout << "ФИО: " << node->data.name << endl;
            cout << "Табельный номер: " << node->data.tn << endl;
            cout << "Часы: " << node->data.hours << endl;
            cout << "Тариф: " << fixed << setprecision(2) << node->data.salary << endl;

            if (confirmAction("\nВы уверены, что хотите удалить эту запись? (y - да, n - нет): ")) {
                remove_at(list, index);
                cout << "Запись #" << index << " успешно удалена.\n";
            }
            else {
                cout << "Удаление отменено.\n";
            }
        }
        else {
            cout << "Ошибка: запись не найдена.\n";
        }
        exitMenu();
    }

    // --- 4. Вывести базу по полям ---
    else if (sel == 4) {
        system("cls");
        cout << "=== Вывод базы по полям ===\n\n";
        printForward(list);
        exitMenu();
    }

    // --- 5. Вывести базу в виде таблицы ---
    else if (sel == 5) {
        system("cls");
        cout << "=== Вывод базы в виде таблицы ===\n\n";
        printTable(list);
        exitMenu();
    }

    // --- 6. Взаимодействие с базой (подменю) ---
    else if (sel == 6) {
        while (true) {
            int dbSel = selectDatabaseMenu();
            if (dbSel == 0) break;          // Назад в главное меню
            if (dbSel == -1) continue;      // Некорректный ввод — повторить
            processDatabaseCommand(dbSel, list);
        }
    }

    // --- 7. Сортировка записей ---
    else if (sel == 7) {
        while (true) {
        system("cls");
        cout << "=== Сортировка записей ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных пуста.\n";
            exitMenu();
            break;
        }

        cout << "--- Текущие данные ---\n";
        printTable(list);

        SortField field = askSortField();
        if (field == FIELD_NONE) { cout << "Операция отменена.\n"; exitMenu(); break; }

        int order = askSortOrder();
        if (order == 0) { cout << "Операция отменена.\n"; exitMenu(); break; }
        bool ascending = (order == 1);

        // Создаём копию списка для сортировки
        DLList sorted;
        sorted.head = nullptr;
        DLNode* curr = list->head;
        while (curr) {
            push_back(&sorted, curr->data);
            curr = curr->next;
        }

        // Сортируем копию
        quickSortHoare(&sorted, field, ascending);

        cout << "\n--- Результат сортировки ---\n";
        printTable(&sorted);

        int action = askSaveResults();
        if (action == 0) {
            clear(&sorted); break;
        }
        else if (action == 1) {
            saveResultsToFile(&sorted);
            clear(&sorted); break;
        }
        else if (action == 2) {
            if (confirmAction("\nВы уверены, что хотите перезаписать динамическую базу данных результатами сортировки? (y - да, n - нет): ")) {
                clear(list);
                curr = sorted.head;
                while (curr) { push_back(list, curr->data); curr = curr->next; }
                cout << "Динамическая база данных перезаписана результатами сортировки.\n";
            }
            else { cout << "Перезапись отменена.\n"; }
            clear(&sorted); break;
        }
        else if (action == 3) {
            if (confirmAction("\nВы уверены, что хотите перезаписать динамическую базу данных результатами сортировки? (y - да, n - нет): ")) {
                clear(list);
                curr = sorted.head;
                while (curr) { push_back(list, curr->data); curr = curr->next; }
                cout << "Динамическая база данных перезаписана результатами сортировки.\n";
                string filename = getFileName();
                if (filename.empty()) { cout << "Сохранение в файл отменено.\n"; }
                else {
                    bool isBinary;
                    if (hasExtension(filename)) {
                        isBinary = isBinaryExtension(filename);
                    } else {
                        int formatChoice = chooseFormat();
                        if (formatChoice == 0) { cout << "Операция отменена.\n"; }
                        else { isBinary = (formatChoice == 2); }
                    }
                    ofstream outFile = new_DB(filename, isBinary);
                    if (!outFile.fail()) {
                        save_DB(outFile, list, isBinary);
                        outFile.close();
                        if (!outFile.fail()) cout << "База сохранена в файл \"" << filename << "\".\n";
                        else cerr << "Ошибка при записи в файл.\n";
                    }
                }
            }
            else { cout << "Перезапись отменена.\n"; }
            clear(&sorted); break;
        }
        else if (action == 4) {
            clear(&sorted); continue;
        }
        }
    }

    // --- 8. Поиск записи ---
    else if (sel == 8) {
        while (true) {
        system("cls");
        cout << "=== Поиск записи ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных пуста.\n";
            exitMenu();
            break;
        }

        cout << "--- Текущие данные ---\n";
        printTable(list);

        SortField field = askSearchField();
        if (field == FIELD_NONE) { cout << "Операция отменена.\n"; exitMenu(); break; }

        string value;
        cout << "Введите значение для поиска (Enter - отмена): ";
        getline(cin, value);
        if (value.empty()) { cout << "Операция отменена.\n"; exitMenu(); break; }

        DLList results;
        results.head = nullptr;
        cout << "\n--- Результаты поиска ---\n";
        int found = linearSearch(list, field, value, &results);
        if (found == 0) {
            cout << "Записи не найдены.\n";
            clear(&results); continue;
        }

        cout << "Найдено записей: " << found << endl;
        int action = askSaveResults();
        if (action == 0) {
            clear(&results); break;
        }
        else if (action == 1) {
            saveResultsToFile(&results);
            clear(&results); break;
        }
        else if (action == 2) {
            if (confirmAction("\nВы уверены, что хотите перезаписать базу данных результатами поиска? (y - да, n - нет): ")) {
                clear(list);
                DLNode* curr = results.head;
                while (curr) { push_back(list, curr->data); curr = curr->next; }
                cout << "База данных перезаписана результатами поиска (" << found << " записей).\n";
            }
            else { cout << "Перезапись отменена.\n"; }
            clear(&results); break;
        }
        else if (action == 3) {
            if (confirmAction("\nВы уверены, что хотите перезаписать базу данных результатами поиска? (y - да, n - нет): ")) {
                overwriteAndSave(list, &results, found, "поиска");
            }
            else { cout << "Операция отменена.\n"; }
            clear(&results); break;
        }
        else if (action == 4) {
            clear(&results); continue;
        }
        }
    }

    // --- 9. Фильтрация записей ---
    else if (sel == 9) {
        system("cls");
        cout << "=== Фильтрация записей ===\n\n";
        if (isEmpty(list)) {
            cout << "База данных пуста.\n";
            exitMenu();
            return true;
        }

        DLList results;
        results.head = nullptr;
        DLList* source = list;
        int found = 0;
        bool hasResults = false;

        while (true) {
            cout << "--- Текущие данные ---\n";
            printTable(source);

            SortField field = askFilterField();
            if (field == FIELD_NONE) { cout << "Операция отменена.\n"; break; }

            int filterMode = 0;
            string value = "";

            if (field == FIELD_HOURS) {
                int hoursChoice = askFilterHoursMode();
                if (hoursChoice == 0) continue;

                if (hoursChoice >= 3) {
                    cout << "Введите количество часов (Enter - отмена): ";
                    getline(cin, value);
                    if (value.empty()) continue;
                }
                filterMode = hoursChoice;
            }
            else if (field == FIELD_SALARY) {
                int salaryChoice = askFilterSalaryMode();
                if (salaryChoice == 0) continue;

                cout << "Введите тариф (Enter - отмена): ";
                getline(cin, value);
                if (value.empty()) continue;
                if (salaryChoice <= 2) filterMode = salaryChoice + 4;
                else filterMode = salaryChoice + 6;
            }
            else if (field == FIELD_GROSS_SALARY) {
                int grossChoice = askFilterGrossSalaryMode();
                if (grossChoice == 0) continue;

                cout << "Введите зарплату (Enter - отмена): ";
                getline(cin, value);
                if (value.empty()) continue;
                filterMode = grossChoice + 10;
            }
            else if (field == FIELD_OVERTIME) {
                int overtimeChoice = askFilterOvertimeMode();
                if (overtimeChoice == 0) continue;

                if (overtimeChoice == 1) {
                    filterMode = 19;
                }
                else if (overtimeChoice == 2) {
                    filterMode = 20;
                }
                else {
                    cout << "Введите сумму сверхурочных (Enter - отмена): ";
                    getline(cin, value);
                    if (value.empty()) continue;
                    filterMode = overtimeChoice + 12;
                }
            }
            else {
                // ФИО или табельный номер — подстрока
                cout << "Введите значение для фильтрации (Enter - отмена): ";
                getline(cin, value);
                if (value.empty()) continue;
                filterMode = 0;
            }

            // Если уже были результаты — фильтруем их
            DLList tempResults;
            tempResults.head = nullptr;

            cout << "\n--- Результаты фильтрации ---\n";
            found = filterByField(source, field, value, filterMode, &tempResults);

            if (found == 0) {
                cout << "Записи не найдены.\n";
                if (hasResults) clear(&results);
                hasResults = false;
                exitMenu();
                break;
            }

            cout << "Найдено записей: " << found << endl;

            // Переносим tempResults в results
            if (hasResults) clear(&results);
            results.head = tempResults.head;
            tempResults.head = nullptr;
            hasResults = true;

            source = &results;

            int action = askAfterFilter();
            if (action == 0) break;
            if (action == 1) {
                saveResultsToFile(&results);
                break;
            }
            else if (action == 2) {
                if (confirmAction("\nВы уверены, что хотите перезаписать базу данных результатами фильтрации? (y - да, n - нет): ")) {
                    clear(list);
                    DLNode* curr = results.head;
                    while (curr) { push_back(list, curr->data); curr = curr->next; }
                    cout << "База данных перезаписана результатами фильтрации (" << found << " записей).\n";
                }
                else { cout << "Перезапись отменена.\n"; }
                break;
            }
            else if (action == 3) {
                if (confirmAction("\nВы уверены, что хотите перезаписать базу данных результатами фильтрации? (y - да, n - нет): ")) {
                    overwriteAndSave(list, &results, found, "фильтрации");
                }
                else { cout << "Операция отменена.\n"; }
                break;
            }
            else if (action == 4) {
                continue;
            }
            else if (action == 5) {
                if (hasResults) { clear(&results); hasResults = false; }
                source = list;
                continue;
            }
        }

        if (hasResults) clear(&results);
        exitMenu();
    }

    else {
        cout << "\nОшибка ввода. Пожалуйста, введите число от 0 до 9." << endl;
        exitMenu();
    }

    return true;
}
