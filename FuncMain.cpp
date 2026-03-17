#include "Header.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <string>


//              Вспомогательные функции
// Безопасный ввод целого числа с проверкой на ошибки
int safeInputInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: необходимо ввести целое число. Попробуйте снова.\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

// Генерация случайной строки заданной длины
std::string randomString(int minLen, int maxLen) {
    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int len = minLen + rand() % (maxLen - minLen + 1);
    std::string s;
    for (int i = 0; i < len; ++i) {
        s += alphabet[rand() % (sizeof(alphabet) - 1)];
    }
    return s;
}



//           CyclicLis 

CyclicList::CyclicList() : head(nullptr) {}

// Конструктор копирования
CyclicList::CyclicList(const CyclicList& other) : head(nullptr) {
    if (other.head) {
        CyclicNode* cur = other.head;
        do {
            pushBack(cur->data);
            cur = cur->next;
        } while (cur != other.head);
    }
}

CyclicList::~CyclicList() {
    clear();
}

// Очистка списка
void CyclicList::clear() {
    if (!head) return;   // Если список пуст, ничего не делаем
    CyclicNode* cur = head;
    do {
        CyclicNode* temp = cur;
        cur = cur->next;
        delete temp;
    } while (cur != head);
    head = nullptr;
}

// Добавление элемента в конец
void CyclicList::pushBack(int val) {
    CyclicNode* newNode = new CyclicNode{ val, nullptr }; // Создание нового узла
    if (!head) {     // Если список пуст
        head = newNode;    // Новый узел становится головой
        newNode->next = newNode;  // И замыкается сам на себя
    }
    else {
        CyclicNode* last = head;
        while (last->next != head) last = last->next;
        last->next = newNode;
        newNode->next = head;  // Новый указывает на голову
    }
}

// Удаление первого значения
bool CyclicList::removeFirst(int val) {
    if (!head) return false;
    CyclicNode* cur = head;
    do {
        if (cur->data == val) {
            if (cur->next == cur) { // Если это единственный элемент
                delete cur;         // Удаляем его
                head = nullptr;
            }
            else {
                CyclicNode* prev = head;
                while (prev->next != cur) prev = prev->next;
                prev->next = cur->next;
                if (cur == head) head = cur->next;   // Если удаляем голову, обновляем её
                delete cur;
            }
            return true;
        }
        cur = cur->next;
    } while (cur != head);
    return false;
}

// Поиск элемента по значению (возвращает указатель на узел)
CyclicNode* CyclicList::find(int val) const {
    if (!head) return nullptr;
    CyclicNode* cur = head;
    do {
        if (cur->data == val) return cur;
        cur = cur->next;
    } while (cur != head);
    return nullptr;
}

bool CyclicList::isEmpty() const {
    return head == nullptr;
}

// Вывод элементов с шагом step в файл, с удалением (решение задачи 1)
void CyclicList::Solving1(int step, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Ошибка: не удалось создать файл.\n";
        return;
    }
    if (!head) return;  // пустой список
    CyclicNode* cur = head;
    while (head != nullptr) {
        // выводим текущий элемент
        out << cur->data << " ";
        // если это единственный элемент
        if (cur->next == cur) {
            delete cur;
            head = nullptr;
            break;
        }
        // запоминаем следующий после удаляемого
        CyclicNode* next = cur->next;
        // находим предыдущий для удаляемого
        CyclicNode* prev = head;
        while (prev->next != cur) prev = prev->next;
        // перекидываем указатели
        prev->next = next;
        if (cur == head) head = next;  // если удаляем голову
        delete cur;
        // переходим к следующему и делаем step-1 шагов
        cur = next;
        if (head == nullptr) break;
        for (int i = 1; i < step; i++) {
            cur = cur->next;
        }
    }
    out.close();
}

// Вывод содержимого списка на экран
void CyclicList::print() const {
    if (!head) {
        std::cout << "Список пуст.\n";
        return;
    }
    CyclicNode* cur = head;
    do {
        std::cout << cur->data << " ";
        cur = cur->next;
    } while (cur != head);
    std::cout << std::endl;
}




//          DoubleLinkedList 
// Реализация методов класса двусвязного линейного списка

DoubleLinkedList::DoubleLinkedList() : first(nullptr), last(nullptr) {}

// Конструктор копирования
DoubleLinkedList::DoubleLinkedList(const DoubleLinkedList& other) : first(nullptr), last(nullptr) {
    DoubleNode* cur = other.first;
    while (cur) {   // Пока есть элементы
        pushBack(cur->data);
        cur = cur->next;
    }
}

DoubleLinkedList::~DoubleLinkedList() {
    clear();
}

// Очистка списка
void DoubleLinkedList::clear() {
    DoubleNode* cur = first;
    while (cur) {
        DoubleNode* temp = cur;
        cur = cur->next;
        delete temp;
    }
    first = last = nullptr;
}

// Добавление в конец
void DoubleLinkedList::pushBack(int val) {
    DoubleNode* newNode = new DoubleNode{ val, last, nullptr };
    if (!first) {      // Если список пуст
        first = last = newNode;    // Новый узел становится первым и последним
    }
    else {
        last->next = newNode;
        last = newNode;
    }
}

// Добавление в начало
void DoubleLinkedList::pushFront(int val) {
    DoubleNode* newNode = new DoubleNode{ val, nullptr, first };
    if (!first) {
        first = last = newNode;
    }
    else {
        first->prev = newNode;
        first = newNode;
    }
}

// Удаление первого вхождения значения
bool DoubleLinkedList::removeFirst(int val) {
    DoubleNode* cur = first;
    while (cur) {                           // Пока есть элементы
        if (cur->data == val) {
            if (cur->prev) cur->prev->next = cur->next; // Если есть предыдущий, его next перенаправляем
            else first = cur->next;           // Иначе удаляем голову, обновляем first
            if (cur->next) cur->next->prev = cur->prev; // Если есть следующий, его prev перенаправляем
            else last = cur->prev;             // Иначе удаляем последний, обновляем last
            delete cur;
            return true;
        }
        cur = cur->next;                      // Переход к следующему
    }
    return false;                           // Если не нашли, возвращаем false
}

// Поиск элемента по значению
DoubleNode* DoubleLinkedList::find(int val) const {
    DoubleNode* cur = first;
    while (cur) {
        if (cur->data == val) return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool DoubleLinkedList::isEmpty() const {
    return first == nullptr;
}



// Вывод элементов, расположенных между минимальным и максимальным (решение задачи 2)
void DoubleLinkedList::Solving2() const {
    if (!first) return;    // Если список пуст, ничего не делаем
    DoubleNode* minNode = first;    // Предполагаем, что первый минимальный
    DoubleNode* maxNode = first;      // и максимальный
    DoubleNode* cur = first;
    while (cur) {
        if (cur->data < minNode->data) minNode = cur;
        if (cur->data > maxNode->data) maxNode = cur;
        cur = cur->next;
    }
    std::cout << "Элементы между наименьшим (" << minNode->data << ") и наибольшим (" << maxNode->data << "):\n";
    cur = first;
    bool flag = false;    // Флаг "между"
    while (cur) {                                  // Пока есть элементы
        if (cur == minNode || cur == maxNode) {    // Если встретили один из крайних
            if (flag) break;                     // Если уже были в промежутке, то это второй выход
            flag = true;                          // Иначе включаем флаг
        }
        else if (flag) {                         // Если мы внутри промежутка
            std::cout << cur->data << " ";
        }
        cur = cur->next;
    }
    std::cout << std::endl;
}

// Вывод всего списка
void DoubleLinkedList::print() const {
    if (!first) {
        std::cout << "Список пуст.\n";
        return;
    }
    DoubleNode* cur = first;
    while (cur) {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
    std::cout << std::endl;
}




//            TList и функции для работы с ним
// Добавление элемента в конец с обновлением current
void Solving3(TList& L, int D) {
    auto* newNode = new DoubleNode{ D, L.last, nullptr };   // Создание нового узла
    if (!L.first) {
        L.first = L.last = newNode;
    }
    else {
        L.last->next = newNode;
        L.last = newNode;
    }
    L.current = newNode;
}

// Поиск в TList
DoubleNode* FindInTList(const TList& L, int val) {
    DoubleNode* cur = L.first;
    while (cur) {
        if (cur->data == val) return cur;
        cur = cur->next;
    }
    return nullptr;
}

// Удаление первого вхождения с корректировкой current
bool RemoveFromTList(TList& L, int val) {
    DoubleNode* cur = L.first;
    while (cur) {
        if (cur->data == val) {
            if (cur->prev) cur->prev->next = cur->next;
            else L.first = cur->next;                   // Если первый, обновляем first
            if (cur->next) cur->next->prev = cur->prev;
            else L.last = cur->prev;                    // Если последний, обновляем last
            if (cur == L.current) {                  // если удаляем текущий
                if (cur->next != nullptr) {          // если есть следующий
                    L.current = cur->next;             // текущим становится следующий
                }
                else {                                    // иначе предыдущий
                    L.current = cur->prev;
                }
            }
            delete cur;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

// Печать TList
void PrintTList(const TList& L) {
    if (!L.first) {
        std::cout << "Список пуст.\n";
        return;
    }
    DoubleNode* cur = L.first;
    while (cur) {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
    std::cout << std::endl;
}




//              ListWithBarrier
// Реализация класса двусвязного списка с барьерным элементом

// Конструктор: создаёт барьерный элемент, замыкающий сам на себя
ListWithBarrier::ListWithBarrier() {
    barrier = new BarrierNode{ 0, nullptr, nullptr };   // Создание барьера с данными 0
    barrier->prev = barrier;                            // замыкаем на себя
    barrier->next = barrier;                             // замыкаем на себя
    current = barrier;                                   // текущим становится барьер
}

// Конструктор копирования
ListWithBarrier::ListWithBarrier(const ListWithBarrier& other) : ListWithBarrier() {
    BarrierNode* cur = other.barrier->next;
    while (cur != other.barrier) {
        Solving4(cur->data);
        cur = cur->next;
    }
}

ListWithBarrier::~ListWithBarrier() {
    clear();
    delete barrier;
}

// Очистка списка (удаление всех элементов, кроме барьера)
void ListWithBarrier::clear() {
    BarrierNode* cur = barrier->next;           // начинаем с первого элемента после барьера
    while (cur != barrier) {                      // пока не вернемся к барьеру
        BarrierNode* temp = cur;
        cur = cur->next;
        delete temp;
    }
    barrier->prev = barrier;                      // восстанавливаем замыкание барьера
    barrier->next = barrier;                      // восстанавливаем замыкание барьера
    current = barrier;
}

// Добавление элемента в конец (перед барьером) новый становится текущим
void ListWithBarrier::Solving4(int val) {
    BarrierNode* newNode = new BarrierNode{ val, barrier->prev, barrier };
    barrier->prev->next = newNode;     // последний теперь указывает на новый
    barrier->prev = newNode;            // барьер теперь ссылается на новый как на последний
    current = newNode;
}

// Удаление текущего элемента (если это не барьер)
bool ListWithBarrier::removeCurrent() {
    // Если текущий элемент барьер, удалять его нельзя
    if (current == barrier) return false;

    // Запоминаем удаляемый узел
    BarrierNode* toDelete = current;

    // Перенаправляем указатели соседей исключая удаляемый узел
    toDelete->prev->next = toDelete->next;
    toDelete->next->prev = toDelete->prev;


    if (toDelete->next != barrier) {
        // Если есть следующий элемент (не барьер) он становится текущим
        current = toDelete->next;
    }
    else {
        // Иначе текущим становится предыдущий
        current = toDelete->prev;
    }

    // Удаляем узел
    delete toDelete;
    return true;
}

// Поиск элемента по значению
BarrierNode* ListWithBarrier::find(int val) const {
    BarrierNode* cur = barrier->next;
    while (cur != barrier) {
        if (cur->data == val) return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool ListWithBarrier::isEmpty() const {
    return barrier->next == barrier;
}

// Заполнение с клавиатуры
void ListWithBarrier::fillFromKeyboard() {
    int count = safeInputInt("Введите количество элементов: ");
    if (count <= 0) return;
    std::cout << "Введите " << count << " чисел:\n";
    for (int i = 0; i < count; ++i) {
        Solving4(safeInputInt(""));
    }
}

// Заполнение из файла
void ListWithBarrier::fillFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Ошибка открытия файла.\n";
        return;
    }
    int val;
    while (file >> val) {
        Solving4(val);
    }
    file.close();
}

// Заполнение случайными числами
void ListWithBarrier::fillRandom(int count, int minVal, int maxVal) {
    if (count <= 0) return;
    if (minVal > maxVal) std::swap(minVal, maxVal);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    for (int i = 0; i < count; ++i) {
        Solving4(minVal + rand() % (maxVal - minVal + 1));
    }
}

// Печать всех элементов (кроме барьера)
void ListWithBarrier::print() const {
    BarrierNode* cur = barrier->next;
    if (cur == barrier) {
        std::cout << "Список пуст (только барьер).\n";
        return;
    }
    while (cur != barrier) {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
    std::cout << std::endl;
}




//            StringList
// Реализация класса двусвязного списка строк

StringList::StringList() : first(nullptr), last(nullptr) {}

// Конструктор копирования
StringList::StringList(const StringList& other) : first(nullptr), last(nullptr) {
    StringNode* cur = other.first;
    while (cur) {
        pushBack(cur->data);
        cur = cur->next;
    }
}

StringList::~StringList() {
    clear();
}

void StringList::clear() {
    StringNode* cur = first;
    while (cur) {
        StringNode* temp = cur;
        cur = cur->next;
        delete temp;
    }
    first = last = nullptr;
}

// Добавление строки в конец
void StringList::pushBack(const std::string& s) {
    StringNode* newNode = new StringNode{ s, last, nullptr };
    if (!first) {                     // если список пуст
        first = last = newNode;
    }
    else {
        last->next = newNode;
        last = newNode;
    }
}

bool StringList::removeFirst(const std::string& val) {
    StringNode* cur = first;                     // начинаем с головы
    while (cur) {   
        if (cur->data == val) {                    // если нашли нужное слово
            if (cur->prev) 
                cur->prev->next = cur->next;         // его next перекидываем на следующий за удаляемым
            else                                     // иначе удаляем первый элемент
                first = cur->next;                

            if (cur->next)                          // если есть следующий узел
                cur->next->prev = cur->prev;         // его prev перекидываем на предыдущий
            else                                     // иначе удаляем последний элемент
                last = cur->prev;                    

            delete cur; 
            return true; 
        }
        cur = cur->next;
    }
    return false;                                  // элемент не найден
}

// Поиск строки
StringNode* StringList::find(const std::string& val) const {
    StringNode* cur = first;
    while (cur) {
        if (cur->data == val) return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool StringList::isEmpty() const {
    return first == nullptr;
}
// Вывод слов, сгруппированных по длине (решение задачи 5) с чередованием направлений
void StringList::Solving5() {
    if (!first) return;
    // Определяем максимальную длину
    size_t maxLen = 0;
    StringNode* cur = first;
    while (cur) {
        size_t len = cur->data.length();
        if (len > maxLen) maxLen = len;
        cur = cur->next;
    }
    // Для каждой длины от 1 до maxLen проходим, чередуя направления
    for (size_t len = 1; len <= maxLen; ++len) {
        if (len % 2 == 1) { // нечётная длина – прямой проход
            cur = first;
            while (cur) {
                if (cur->data.length() == len)
                    std::cout << cur->data << " ";
                cur = cur->next;
            }
        }
        else { // чётная длина – обратный проход
            cur = last;
            while (cur) {
                if (cur->data.length() == len)
                    std::cout << cur->data << " ";
                cur = cur->prev;
            }
        }
    }
    std::cout << std::endl;
}

// Печать всех слов
void StringList::print() const {
    if (!first) {
        std::cout << "Список пуст.\n";
        return;
    }
    StringNode* cur = first;
    while (cur) {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
    std::cout << std::endl;
}



//Задача 1 циклический список вывод с шагом k
void N_1() {
    std::setlocale(LC_ALL, "RU");
    CyclicList list;

    std::cout << "\nВыберите способ заполнения списка:\n";
    std::cout << "1 - С клавиатуры\n2 - Из файла\n3 - Случайными числами\n";
    int method = safeInputInt("Ваш выбор: ");

    if (method == 1) {
        int count = safeInputInt("Количество элементов: ");
        if (count <= 0) return;
        std::cout << "Введите " << count << " целых чисел:\n";
        for (int i = 0; i < count; ++i) list.pushBack(safeInputInt(""));
    }
    else if (method == 2) {
        std::string fn;
        std::cout << "Имя файла: ";
        std::getline(std::cin, fn);
        std::ifstream f(fn);
        if (!f) { std::cerr << "Ошибка.\n"; return; }
        int val;
        while (f >> val) list.pushBack(val);
        f.close();
    }
    else if (method == 3) {
        int cnt = safeInputInt("Количество элементов: ");
        int mn = safeInputInt("Минимум: ");
        int mx = safeInputInt("Максимум: ");
        if (mn > mx) std::swap(mn, mx);
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        for (int i = 0; i < cnt; ++i)
            list.pushBack(mn + rand() % (mx - mn + 1));
    }
    else {
        std::cout << "Неверный выбор.\n";
        return;
    }

    std::cout << "Текущий список: ";
    list.print();

    int choice;
    do {
        std::cout << "\n--- Меню (циклический список) ---\n";
        std::cout << "1 - Добавить элемент\n";
        std::cout << "2 - Удалить элемент по значению\n";
        std::cout << "3 - Найти элемент\n";
        std::cout << "4 - Решение задачи (вывести в файл с шагом k)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");

        switch (choice) {
        case 1: {
            int val = safeInputInt("Введите значение для добавления: ");
            list.pushBack(val);
            std::cout << "Элемент добавлен. Текущий список: ";
            list.print();
            break;
        }
        case 2: {
            int val = safeInputInt("Введите значение для удаления: ");
            if (list.removeFirst(val)) {
                std::cout << "Элемент удалён. Текущий список: ";
                list.print();
            }
            else {
                std::cout << "Элемент не найден.\n";
            }
            break;
        }
        case 3: {
            int val = safeInputInt("Введите значение для поиска: ");
            CyclicNode* found = list.find(val);
            if (found)
                std::cout << "Элемент найден, адрес: " << found << std::endl;
            else
                std::cout << "Элемент не найден.\n";
            break;
        }
        case 4: {
            int k = safeInputInt("Введите шаг k: ");
            std::string fname;
            std::cout << "Имя выходного файла: ";
            std::getline(std::cin, fname);
            CyclicList temp = list;
            temp.Solving1(k, fname);
            std::cout << "Результат записан в файл.\n";
            break;
        }
        case 0:
            std::cout << "Выход из задачи.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
}




//Задача 2 двусвязный список элементы между min и max
void N_2() {
    std::setlocale(LC_ALL, "RU");
    DoubleLinkedList list;

    std::cout << "\nВыберите способ заполнения списка:\n";
    std::cout << "1 - С клавиатуры\n2 - Из файла\n3 - Случайными числами\n";
    int method = safeInputInt("Ваш выбор: ");

    if (method == 1) {
        int cnt = safeInputInt("Количество элементов: ");
        if (cnt <= 0) return;
        std::cout << "Введите " << cnt << " различных целых чисел:\n";
        for (int i = 0; i < cnt; ) {
            int val = safeInputInt("");
            if (list.find(val) != nullptr) {
                std::cout << "Число " << val << " уже есть в списке. Введите другое.\n";
            }
            else {
                list.pushBack(val);
                i++;
            }
        }
    }
    else if (method == 2) {
        std::string fn;
        std::cout << "Имя файла: ";
        std::getline(std::cin, fn);
        std::ifstream f(fn);
        if (!f) { std::cerr << "Ошибка.\n"; return; }
        std::vector<int> values;
        int val;
        while (f >> val) {
            values.push_back(val);
        }
        f.close();
        // проверка на уникальность
        bool unique = true;
        for (size_t i = 0; i < values.size(); ++i) {
            for (size_t j = i + 1; j < values.size(); ++j) {
                if (values[i] == values[j]) {
                    unique = false;
                    break;
                }
            }
            if (!unique) break;
        }
        if (!unique) {
            std::cerr << "Ошибка: в файле есть повторяющиеся числа.\n";
            return;
        }
        for (int v : values) list.pushBack(v);
    }
    else if (method == 3) {
        int cnt = safeInputInt("Количество элементов: ");
        int mn = safeInputInt("Минимум: ");
        int mx = safeInputInt("Максимум: ");
        if (mn > mx) std::swap(mn, mx);
        if (mx - mn + 1 < cnt) {
            std::cout << "Невозможно сгенерировать " << cnt << " различных чисел в диапазоне [" << mn << ", " << mx << "].\n";
            return;
        }
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        for (int i = 0; i < cnt; ) {
            int val = mn + rand() % (mx - mn + 1);
            if (list.find(val) == nullptr) {
                list.pushBack(val);
                i++;
            }
        }
    }
    else return;

    std::cout << "Текущий список: ";
    list.print();

    int choice;
    do {
        std::cout << "\n--- Меню (двусвязный список) ---\n";
        std::cout << "1 - Добавить элемент\n";
        std::cout << "2 - Удалить элемент по значению\n";
        std::cout << "3 - Найти элемент\n";
        std::cout << "4 - Решение задачи (вывести элементы между min и max)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");

        switch (choice) {
        case 1: {
    int val = safeInputInt("Введите значение для добавления: ");
    if (list.find(val) != nullptr) {
        std::cout << "Ошибка: элемент с таким значением уже существует. Добавление невозможно.\n";
    } else {
        list.pushBack(val);
        std::cout << "Элемент добавлен. Текущий список: ";
        list.print();
    }
    break;
}
        case 2: {
            int val = safeInputInt("Введите значение для удаления: ");
            if (list.removeFirst(val)) {
                std::cout << "Элемент удалён. Текущий список: ";
                list.print();
            }
            else {
                std::cout << "Элемент не найден.\n";
            }
            break;
        }
        case 3: {
            int val = safeInputInt("Введите значение для поиска: ");
            DoubleNode* found = list.find(val);
            if (found)
                std::cout << "Элемент найден, адрес: " << found << std::endl;
            else
                std::cout << "Элемент не найден.\n";
            break;
        }
        case 4: {
            list.Solving2();
            break;
        }
        case 0:
            std::cout << "Выход из задачи.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
}


// Задача 3 TList добавление в конец с обновлением current
void N_3() {
    std::setlocale(LC_ALL, "RU");
    TList tlist = { nullptr, nullptr, nullptr };

    std::cout << "Заполните исходный список (можно оставить пустым).\n";
    std::cout << "Выберите способ:\n1 - С клавиатуры\n2 - Из файла\n3 - Случайными числами\n0 - Пропустить\n";
    int method = safeInputInt("Ваш выбор: ");
    if (method != 0) {
        DoubleLinkedList temp;
        if (method == 1) {
            int cnt = safeInputInt("Количество элементов: ");
            for (int i = 0; i < cnt; ++i) temp.pushBack(safeInputInt(""));
        }
        else if (method == 2) {
            std::string fn;
            std::cout << "Имя файла: ";
            std::getline(std::cin, fn);
            std::ifstream f(fn);
            int val;
            while (f >> val) temp.pushBack(val);
            f.close();
        }
        else if (method == 3) {
            int cnt = safeInputInt("Количество элементов: ");
            int mn = safeInputInt("Минимум: "), mx = safeInputInt("Максимум: ");
            if (mn > mx) std::swap(mn, mx);
            std::srand(static_cast<unsigned int>(std::time(nullptr)));
            for (int i = 0; i < cnt; ++i)
                temp.pushBack(mn + rand() % (mx - mn + 1));
        }
        DoubleNode* cur = temp.getFirst();
        while (cur) {
            Solving3(tlist, cur->data);
            cur = cur->next;
        }
    }

    std::cout << "Текущий список: ";
    PrintTList(tlist);

    int choice;
    do {
        std::cout << "\n--- Меню (TList) ---\n";
        std::cout << "1 - Добавить элемент в конец\n";
        std::cout << "2 - Удалить элемент по значению\n";
        std::cout << "3 - Найти элемент\n";
        std::cout << "4 - Решение задачи (добавить N чисел и вывести адреса)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");

        switch (choice) {
        case 1: {
            int val = safeInputInt("Введите значение для добавления: ");
            Solving3(tlist, val);
            std::cout << "Элемент добавлен, стал текущим. Текущий список: ";
            PrintTList(tlist);
            break;
        }
        case 2: {
            int val = safeInputInt("Введите значение для удаления: ");
            if (RemoveFromTList(tlist, val)) {
                std::cout << "Элемент удалён. Текущий список: ";
                PrintTList(tlist);
            }
            else {
                std::cout << "Элемент не найден.\n";
            }
            break;
        }
        case 3: {
            int val = safeInputInt("Введите значение для поиска: ");
            DoubleNode* found = FindInTList(tlist, val);
            if (found)
                std::cout << "Элемент найден, адрес: " << found << std::endl;
            else
                std::cout << "Элемент не найден.\n";
            break;
        }
        case 4: {
            int N = safeInputInt("Введите количество чисел для добавления (N>0): ");
            if (N <= 0) break;
            std::cout << "Введите " << N << " чисел:\n";
            for (int i = 0; i < N; ++i) {
                int val = safeInputInt("");
                Solving3(tlist, val);
            }
            std::cout << "Новые адреса:\n";
            std::cout << "First: " << tlist.first << "\nLast: " << tlist.last << "\nCurrent: " << tlist.current << std::endl;
            std::cout << "Текущий список: ";
            PrintTList(tlist);
            break;
        }
        case 0:
            std::cout << "Выход из задачи.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
}




//Задача 4 список с барьером добавление в конец
void N_4() {
    std::setlocale(LC_ALL, "RU");
    ListWithBarrier list;

    std::cout << "Исходный список содержит только барьерный элемент.\n";
    std::cout << "Выберите способ добавления начальных чисел:\n";
    std::cout << "1 - С клавиатуры\n2 - Из файла\n3 - Случайными\n0 - Пропустить (оставить пустым)\n";
    int method = safeInputInt("Ваш выбор: ");
    if (method == 1) {
        list.fillFromKeyboard();
    }
    else if (method == 2) {
        std::string fn;
        std::cout << "Имя файла: ";
        std::getline(std::cin, fn);
        list.fillFromFile(fn);
    }
    else if (method == 3) {
        int cnt = safeInputInt("Количество элементов: ");
        int mn = safeInputInt("Минимум: "), mx = safeInputInt("Максимум: ");
        list.fillRandom(cnt, mn, mx);
    }

    std::cout << "Текущий список: ";
    list.print();

    int choice;
    do {
        std::cout << "\n--- Меню (список с барьером) ---\n";
        std::cout << "1 - Добавить элемент в конец\n";
        std::cout << "2 - Удалить текущий элемент\n";
        std::cout << "3 - Найти элемент\n";
        std::cout << "4 - Решение задачи (добавить N чисел и вывести адрес текущего)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");

        switch (choice) {
        case 1: {
            int val = safeInputInt("Введите значение для добавления: ");
            list.Solving4(val);
            std::cout << "Элемент добавлен, стал текущим. Текущий список: ";
            list.print();
            break;
        }
        case 2: {
            if (list.removeCurrent()) {
                std::cout << "Текущий элемент удалён. Текущий список: ";
                list.print();
            }
            else {
                std::cout << "Нельзя удалить барьерный элемент или список пуст.\n";
            }
            break;
        }
        case 3: {
            int val = safeInputInt("Введите значение для поиска: ");
            BarrierNode* found = list.find(val);
            if (found)
                std::cout << "Элемент найден, адрес: " << found << std::endl;
            else
                std::cout << "Элемент не найден.\n";
            break;
        }
        case 4: {
            int N = safeInputInt("Введите количество чисел для добавления (N>0): ");
            if (N <= 0) break;
            std::cout << "Введите " << N << " чисел:\n";
            for (int i = 0; i < N; ++i) {
                int val = safeInputInt("");
                list.Solving4(val);
            }
            std::cout << "Адрес текущего элемента (последнего добавленного): " << list.getCurrent() << std::endl;
            std::cout << "Текущий список: ";
            list.print();
            break;
        }
        case 0:
            std::cout << "Выход из задачи.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
}





//Задача 5 список строк вывод по длине слов
void N_5() {
    std::setlocale(LC_ALL, "RU");
    StringList list;

    std::cout << "\nВыберите способ заполнения списка слов:\n";
    std::cout << "1 - С клавиатуры (окончание - пустая строка)\n";
    std::cout << "2 - Из файла\n";
    std::cout << "3 - Случайными строками\n";
    int method = safeInputInt("Ваш выбор: ");

    if (method == 1) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Вводите слова (пустая строка - конец):\n";
        std::string w;
        while (true) {
            std::getline(std::cin, w);
            if (w.empty()) break;
            list.pushBack(w);
        }
    }
    else if (method == 2) {
        std::string fn;
        std::cout << "Имя файла: ";
        std::getline(std::cin, fn);
        std::ifstream f(fn);
        if (!f) { std::cerr << "Ошибка.\n"; return; }
        std::string w;
        while (f >> w) list.pushBack(w);
        f.close();
    }
    else if (method == 3) {
        int cnt = safeInputInt("Количество слов: ");
        int minL = safeInputInt("Минимальная длина: ");
        int maxL = safeInputInt("Максимальная длина: ");
        if (minL > maxL) std::swap(minL, maxL);
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        for (int i = 0; i < cnt; ++i) {
            list.pushBack(randomString(minL, maxL));
        }
    }
    else return;

    std::cout << "Текущий список: ";
    list.print();

    int choice;
    do {
        std::cout << "\n--- Меню (список слов) ---\n";
        std::cout << "1 - Добавить слово\n";
        std::cout << "2 - Удалить слово\n";
        std::cout << "3 - Найти слово\n";
        std::cout << "4 - Решение задачи (напечатать слова по длине)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");

        switch (choice) {
        case 1: {
            std::cout << "Введите слово: ";
            std::string w;
            std::cin >> w;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            list.pushBack(w);
            std::cout << "Слово добавлено. Текущий список: ";
            list.print();
            break;
        }
        case 2: {
            std::cout << "Введите слово для удаления: ";
            std::string w;
            std::cin >> w;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (list.removeFirst(w)) {
                std::cout << "Слово удалено. Текущий список: ";
                list.print();
            }
            else {
                std::cout << "Слово не найдено.\n";
            }
            break;
        }
        case 3: {
            std::cout << "Введите слово для поиска: ";
            std::string w;
            std::cin >> w;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            StringNode* found = list.find(w);
            if (found)
                std::cout << "Слово найдено, адрес: " << found << std::endl;
            else
                std::cout << "Слово не найдено.\n";
            break;
        }
        case 4: {
            list.Solving5();
            break;
        }
        case 0:
            std::cout << "Выход из задачи.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
}