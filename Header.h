#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
#include <ctime>

// Отдельные классы для узлов
class CyclicNode {
public:
    int data;
    CyclicNode* next;
};

class DoubleNode {
public:
    int data;
    DoubleNode* prev;
    DoubleNode* next;
};

class BarrierNode {
public:
    int data;
    BarrierNode* prev;
    BarrierNode* next;
};

class StringNode {
public:
    std::string data;
    StringNode* prev;
    StringNode* next;
};

//  Класс для циклического односвязного списка (задача 1)
class CyclicList {
public:
    CyclicList();
    CyclicList(const CyclicList& other);
    ~CyclicList();
    void pushBack(int val);
    bool removeFirst(int val);
    CyclicNode* find(int val) const;
    bool isEmpty() const;
    void Solving1(int step, const std::string& filename);
    void print() const;
    void clear();
private:
    CyclicNode* head;
};

// Класс для двусвязного линейного списка  
class DoubleLinkedList {
public:
    DoubleLinkedList();
    DoubleLinkedList(const DoubleLinkedList& other);
    ~DoubleLinkedList();
    void pushBack(int val);
    void pushFront(int val);
    bool removeFirst(int val);
    DoubleNode* find(int val) const;
    bool isEmpty() const;
    DoubleNode* getFirst() const { return first; }
    DoubleNode* getLast() const { return last; }
    void clear();
    void Solving2() const;
    void print() const;
private:
    DoubleNode* first;
    DoubleNode* last;
};

//  Структура TList для задачи 3 (ListWork44) 
struct TList {
    DoubleNode* first;
    DoubleNode* last;
    DoubleNode* current;
};

void Solving3(TList& L, int D);
DoubleNode* FindInTList(const TList& L, int val);
bool RemoveFromTList(TList& L, int val);
void PrintTList(const TList& L);

// Класс для списка с барьером (задача 4, ListWork47) 
class ListWithBarrier {
public:
    ListWithBarrier();
    ListWithBarrier(const ListWithBarrier& other);
    ~ListWithBarrier();
    void Solving4(int val);
    bool removeCurrent();
    BarrierNode* find(int val) const;
    BarrierNode* getBarrier() const { return barrier; }
    BarrierNode* getCurrent() const { return current; }
    bool isEmpty() const;
    void clear();
    void fillFromKeyboard();
    void fillFromFile(const std::string& filename);
    void fillRandom(int count, int minVal, int maxVal);
    void print() const;
private:
    BarrierNode* barrier;
    BarrierNode* current;
};

//  Класс для двусвязного списка строк (задача 5) 
class StringList {
public:
    StringList();
    StringList(const StringList& other);
    ~StringList();
    void pushBack(const std::string& s);
    bool removeFirst(const std::string& val);
    StringNode* find(const std::string& val) const;
    bool isEmpty() const;
    void Solving5();
    void clear();
    void print() const;
private:
    StringNode* first;
    StringNode* last;
};

//  Прототипы функций задач 
void N_1();
void N_2();
void N_3();
void N_4();
void N_5();

int safeInputInt(const std::string& prompt);
std::string randomString(int minLen = 1, int maxLen = 10);

#endif