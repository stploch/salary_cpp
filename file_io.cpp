#include "file_io.h"
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cstdio>
#include <cstdlib>

using namespace std;

// Подтверждение перезаписи файла
bool confirmOverwrite(const string& filename) {
    string choice;
    while (true) {
        cout << "Файл \"" << filename << "\" уже существует. Перезаписать? (y/n): ";
        getline(cin, choice);
        if (choice == "y" || choice == "Y" || choice == "д" || choice == "Д") return true;
        if (choice == "n" || choice == "N" || choice == "н" || choice == "Н") return false;
        cout << "Пожалуйста, введите 'y' (да) или 'n' (нет).\n";
    }
}

// Проверка существования файла
bool fileExists(const string& filename) {
    ifstream check(filename);
    bool exists = check.good();
    check.close();
    return exists;
}

string addExtension(const string& filename, bool isBinary) {
    if (hasExtension(filename)) return filename;
    return filename + (isBinary ? ".bin" : ".txt");
}

bool hasExtension(const string& filename) {
    size_t pos = filename.rfind('.');
    if (pos == string::npos || pos == filename.length() - 1) return false;
    string ext = filename.substr(pos);
    return ext == ".txt" || ext == ".bin";
}

bool isBinaryExtension(const string& filename) {
    size_t pos = filename.rfind('.');
    if (pos == string::npos) return false;
    string ext = filename.substr(pos);
    return ext == ".bin";
}

ofstream new_DB(const string& filename, bool isBinary) {
    string fullFilename = addExtension(filename, isBinary);
    if (fileExists(fullFilename)) {
        if (!confirmOverwrite(fullFilename)) {
            ofstream failStream;
            failStream.setstate(ios::failbit);
            return failStream;
        }
    }

    ofstream file;
    if (isBinary) file.open(fullFilename, ios::out | ios::binary | ios::trunc);
    else file.open(fullFilename, ios::out | ios::trunc);

    if (file.fail()) cerr << "Ошибка: не удалось создать/открыть файл \"" << fullFilename << "\"." << endl;
    return file;
}

// Удаление файла базы данных
bool remove_DB(const string& filename) {
    if (remove(filename.c_str()) == 0) {
        cout << "Файл \"" << filename << "\" успешно удален." << endl;
        return true;
    }
    cerr << "Ошибка: не удалось удалить файл \"" << filename << "\" (возможно, он не существует)." << endl;
    return false;
}

// Сохранение базы данных в файл (поэлементно)
void save_DB(ofstream& out, DLList* List, bool isBinary) {
    if (out.fail() || !out.is_open()) {
        cerr << "Ошибка: поток записи не открыт или ошибочен." << endl;
        return;
    }
    if (!List->head) {
        cout << "База данных пуста, сохранять нечего." << endl;
        return;
    }

    DLNode* curr = List->head;
    while (curr != nullptr) {
        if (isBinary) {
            // Двоичный формат: длина_строки + строка для каждого текстового поля
            size_t len = curr->data.name.length();
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            out.write(curr->data.name.c_str(), len);

            len = curr->data.tn.length();
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            out.write(curr->data.tn.c_str(), len);

            out.write(reinterpret_cast<const char*>(&curr->data.hours), sizeof(curr->data.hours));
            out.write(reinterpret_cast<const char*>(&curr->data.salary), sizeof(curr->data.salary));
        }
        else {
            // Текстовый формат: CSV с разделителем ';'
            out << curr->data.name << ";" << curr->data.tn << ";"
                << curr->data.hours << ";" << curr->data.salary << "\n";
        }
        curr = curr->next;
    }
}

// Загрузка базы данных из файла (поэлементно)
void load_DB(const string& filename, DLList* List, bool isBinary, bool silent) {
    string fullFilename = addExtension(filename, isBinary);
    ifstream file;
    if (isBinary) file.open(fullFilename, ios::in | ios::binary);
    else file.open(fullFilename, ios::in);

    if (file.fail() || !file.is_open()) {
        if (!silent) cerr << "Ошибка: не удалось открыть файл \"" << fullFilename << "\" для чтения." << endl;
        return;
    }

    clear(List);
    int loadedCount = 0;

    if (isBinary) {
        while (!file.fail() && !file.eof()) {
            Workers w;
            size_t len = 0;

            file.read(reinterpret_cast<char*>(&len), sizeof(len));
            if (file.eof() || file.fail()) break;

            char* buf = new char[len + 1];
            file.read(buf, len);
            buf[len] = '\0';
            if (file.fail()) { delete[] buf; break; }
            w.name = buf;
            delete[] buf;

            file.read(reinterpret_cast<char*>(&len), sizeof(len));
            if (file.fail()) break;
            buf = new char[len + 1];
            file.read(buf, len);
            buf[len] = '\0';
            if (file.fail()) { delete[] buf; break; }
            w.tn = buf;
            delete[] buf;

            file.read(reinterpret_cast<char*>(&w.hours), sizeof(w.hours));
            file.read(reinterpret_cast<char*>(&w.salary), sizeof(w.salary));

            if (!file.fail()) {
                if (isUniqueTN(List, w.tn)) {
                    push_back(List, w);
                    loadedCount++;
                }
                else {
                    if (!silent) cerr << "Предупреждение: табельный номер \"" << w.tn
                        << "\" дублируется. Запись пропущена." << endl;
                }
            }
        }
    }
    else {
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string nameStr, tnStr, hoursStr, salaryStr;

            getline(ss, nameStr, ';');
            getline(ss, tnStr, ';');
            getline(ss, hoursStr, ';');
            getline(ss, salaryStr, ';');

            if (!hoursStr.empty() && !salaryStr.empty()) {
                Workers w;
                bool parseSuccess = true;

                if (hoursStr.find_first_not_of("0123456789") != string::npos) parseSuccess = false;

                if (parseSuccess) {
                    w.name = nameStr;
                    w.tn = tnStr;
                    w.hours = stoi(hoursStr);
                    w.salary = stof(salaryStr);

                    if (isUniqueTN(List, w.tn)) {
                        push_back(List, w);
                        loadedCount++;
                    }
                    else {
                        if (!silent) cerr << "Предупреждение: табельный номер \"" << tnStr
                            << "\" уже есть в базе. Строка пропущена: " << line << endl;
                    }
                }
                else {
                    if (!silent) cerr << "Ошибка чтения строки: " << line << endl;
                }
            }
        }
    }
    file.close();
    if (!silent) cout << "Успешно загружено записей: " << loadedCount
        << " из файла \"" << fullFilename << "\"." << endl;
}

// Запрос имени файла у пользователя
string getFileName() {
    string fn;
    cout << "Введите название файла (можно с расширением .txt/.bin, Enter - отмена): ";
    getline(cin, fn);
    return fn;
}

// Выбор формата файла
int chooseFormat() {
    string fmt;
    while (true) {
        cout << "Выберите формат файла (1 - Текстовый, 2 - Двоичный, Enter - Отмена): ";
        getline(cin, fmt);
        if (fmt.empty()) return 0;
        if (fmt == "1") return 1;
        if (fmt == "2") return 2;
        cout << "Ошибка: неверный ввод. Пожалуйста, введите 1 или 2.\n";
    }
}
