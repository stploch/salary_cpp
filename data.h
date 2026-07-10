#pragma once
#include <string>

using namespace std;

// ============================================================
// Структура данных: Работник
// ============================================================
struct Workers {
    string name = "";    // ФИО
    string tn = "";      // Табельный номер
    int hours = 0;       // Количество отработанных часов
    float salary = 0.0f; // Почасовой тариф
};

// ============================================================
// Узел двусвязного списка
// ============================================================
struct DLNode {
    Workers data;
    DLNode* next = nullptr;
    DLNode* prev = nullptr;
};

// ============================================================
// Двусвязный список
// ============================================================
struct DLList {
    DLNode* head = nullptr;
};

// ============================================================
// Динамический массив (вспомогательный для конвертации)
// ============================================================
struct DynArray {
    Workers* data = nullptr;
    int size = 0;
    int capacity = 0;
};

// ============================================================
// Функции работы с двусвязным списком
// ============================================================

// Получить узел по индексу (nullptr если не найден)
inline DLNode* getNodeAt(DLList* list, int index) {
    if (index < 0) return nullptr;
    DLNode* curr = list->head;
    int count = 0;
    while (curr != nullptr && count < index) {
        curr = curr->next;
        count++;
    }
    return curr;
}

// Количество элементов в списке
inline int listSize(DLList* list) {
    int count = 0;
    DLNode* curr = list->head;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Проверка, пуст ли список
inline bool isEmpty(DLList* list) {
    return list->head == nullptr;
}

// Очистка списка (удаление всех узлов)
inline void clear(DLList* list) {
    if (!list->head) return;
    DLNode* curr = list->head;
    while (curr != nullptr) {
        DLNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list->head = nullptr;
}

// Добавление в начало списка
inline void push_front(DLList* list, Workers val) {
    DLNode* newNode = new DLNode;
    newNode->data = val;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (!list->head) {
        list->head = newNode;
    }
    else {
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
}

// Добавление в конец списка
inline void push_back(DLList* list, Workers val) {
    DLNode* newNode = new DLNode;
    newNode->data = val;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (!list->head) {
        list->head = newNode;
    }
    else {
        DLNode* curr = list->head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
        newNode->prev = curr;
    }
}

// Вставка перед узлом по индексу
inline bool insert_before(DLList* list, int index, Workers val) {
    if (index == 0) {
        push_front(list, val);
        return true;
    }
    DLNode* curr = getNodeAt(list, index);
    if (!curr) return false;

    DLNode* newNode = new DLNode;
    newNode->data = val;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    DLNode* prevNode = curr->prev;

    prevNode->next = newNode;
    newNode->prev = prevNode;
    newNode->next = curr;
    curr->prev = newNode;
    return true;
}

// Вставка после узла по индексу
inline bool insert_after(DLList* list, int index, Workers val) {
    DLNode* curr = getNodeAt(list, index);
    if (!curr) return false;

    if (curr->next == nullptr) {
        push_back(list, val);
        return true;
    }

    DLNode* newNode = new DLNode;
    newNode->data = val;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    DLNode* nextNode = curr->next;

    curr->next = newNode;
    newNode->prev = curr;
    newNode->next = nextNode;
    nextNode->prev = newNode;
    return true;
}

// Удаление узла по индексу
inline bool remove_at(DLList* list, int index) {
    DLNode* curr = getNodeAt(list, index);
    if (!curr) return false;

    DLNode* prevNode = curr->prev;
    DLNode* nextNode = curr->next;

    if (prevNode) {
        prevNode->next = nextNode;
    }
    else {
        list->head = nextNode;
    }

    if (nextNode) {
        nextNode->prev = prevNode;
    }

    delete curr;
    return true;
}

// Обмен двух элементов по индексам
inline bool swap_elements(DLList* list, int k, int g) {
    if (k == g) return true;

    if (k > g) {
        int temp = k;
        k = g;
        g = temp;
    }

    DLNode* nodeK = getNodeAt(list, k);
    DLNode* nodeG = getNodeAt(list, g);

    if (!nodeK || !nodeG) return false;

    DLNode* kPrev = nodeK->prev;
    DLNode* kNext = nodeK->next;
    DLNode* gPrev = nodeG->prev;
    DLNode* gNext = nodeG->next;

    if (kNext == nodeG) {
        // Соседние элементы
        if (kPrev) kPrev->next = nodeG;
        else list->head = nodeG;

        nodeG->prev = kPrev;
        nodeG->next = nodeK;

        nodeK->prev = nodeG;
        nodeK->next = gNext;

        if (gNext) gNext->prev = nodeK;
        else nodeK->prev = nullptr;
    }
    else {
        // Раздельные элементы
        if (kPrev) kPrev->next = nodeG;
        else list->head = nodeG;

        if (kNext) kNext->prev = nodeG;

        gPrev->next = nodeK;
        if (gNext) gNext->prev = nodeK;
        else nodeK->prev = nullptr;

        nodeK->prev = gPrev;
        nodeK->next = gNext;

        nodeG->prev = kPrev;
        nodeG->next = kNext;
    }

    return true;
}

// Проверка уникальности табельного номера (true = уникален)
inline bool isUniqueTN(DLList* list, const string& tn) {
    DLNode* curr = list->head;
    while (curr != nullptr) {
        if (curr->data.tn == tn) return false;
        curr = curr->next;
    }
    return true;
}

// Проверка уникальности табельного номера, исключая элемент по индексу
inline bool isUniqueTNExcept(DLList* list, const string& tn, int exceptIndex) {
    DLNode* curr = list->head;
    int idx = 0;
    while (curr != nullptr) {
        if (idx != exceptIndex && curr->data.tn == tn) return false;
        curr = curr->next;
        idx++;
    }
    return true;
}

// Редактирование данных узла по индексу
inline bool editNodeAt(DLList* list, int index, const Workers& val) {
    DLNode* curr = getNodeAt(list, index);
    if (!curr) return false;
    curr->data = val;
    return true;
}

// ============================================================
// Функции работы с динамическим массивом
// ============================================================

inline void initArray(DynArray* arr, int capacity) {
    arr->data = new Workers[capacity];
    arr->size = 0;
    arr->capacity = capacity;
}

inline void freeArray(DynArray* arr) {
    delete[] arr->data;
    arr->data = nullptr;
    arr->size = 0;
    arr->capacity = 0;
}

// Копирование списка в массив
inline void listToArray(DLList* list, DynArray* arr) {
    int count = 0;
    DLNode* curr = list->head;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    initArray(arr, count);
    arr->size = count;

    curr = list->head;
    for (int i = 0; i < count; i++) {
        arr->data[i] = curr->data;
        curr = curr->next;
    }
}

// Копирование массива в список
inline void arrayToList(DynArray* arr, DLList* list) {
    clear(list);
    for (int i = 0; i < arr->size; i++) {
        push_back(list, arr->data[i]);
    }
}
