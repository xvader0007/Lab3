#ifndef LAB3_HANOI_H
#define LAB3_HANOI_H

#include <iostream>
#include <string>
#include "array_stack.h"
#include "list_stack.h"

struct Ring
{
    int size;
    std::string color;
    std::string shape;

    Ring() : size(0), color(""), shape("") {}

    Ring(int s, const std::string& c, const std::string& sh) : size(s), color(c), shape(sh) {}

    void print() const
    {
        std::cout << "[" << shape << " " << color << " r=" << size << "]";
    }
};

void printBase(int max_h, int max_w)
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < max_w; j++)
            std::cout << "-";
        std::cout << "  ";
    }
    std::cout << "\n";
    std::cout << "   A          B          C\n\n";
}

void printHanoiState(Stack<Ring>* rodA, Stack<Ring>* rodB, Stack<Ring>* rodC, int max_h)
{
    int max_w = max_h * 2 + 3;

    Ring* ringsA = new Ring[max_h];
    Ring* ringsB = new Ring[max_h];
    Ring* ringsC = new Ring[max_h];

    int countA = 0, countB = 0, countC = 0;

    Stack<Ring>* temp = new ArrayStack<Ring>();

    while(!rodA->IsEmpty()) temp->Push(rodA->Pop());
    while(!temp->IsEmpty())
    {
        ringsA[countA] = temp->Pop();
        rodA->Push(ringsA[countA]);
        countA++;
    }

    while(!rodB->IsEmpty()) temp->Push(rodB->Pop());
    while(!temp->IsEmpty())
    {
        ringsB[countB] = temp->Pop();
        rodB->Push(ringsB[countB]);
        countB++;
    }

    while(!rodC->IsEmpty()) temp->Push(rodC->Pop());
    while(!temp->IsEmpty())
    {
        ringsC[countC] = temp->Pop();
        rodC->Push(ringsC[countC]);
        countC++;
    }

    delete temp;

    for(int row = max_h - 1; row >= 0; row--)
    {
        // Стержень A
        if(row < countA)
        {
            int half = ringsA[row].size;
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
            for(int i = 0; i < half; i++) std::cout << "=";
            std::cout << "|";
            for(int i = 0; i < half; i++) std::cout << "=";
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
        }
        else
        {
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
            std::cout << "|";
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
        }
        std::cout << "  ";

        // Стержень B
        if(row < countB)
        {
            int half = ringsB[row].size;
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
            for(int i = 0; i < half; i++) std::cout << "=";
            std::cout << "|";
            for(int i = 0; i < half; i++) std::cout << "=";
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
        }
        else
        {
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
            std::cout << "|";
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
        }
        std::cout << "  ";

        // Стержень C
        if(row < countC)
        {
            int half = ringsC[row].size;
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
            for(int i = 0; i < half; i++) std::cout << "=";
            std::cout << "|";
            for(int i = 0; i < half; i++) std::cout << "=";
            for(int i = 0; i < (max_w / 2 - half); i++) std::cout << " ";
        }
        else
        {
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
            std::cout << "|";
            for(int i = 0; i < max_w / 2; i++) std::cout << " ";
        }
        std::cout << "\n";
    }
    printBase(max_h, max_w);

    delete[] ringsA;
    delete[] ringsB;
    delete[] ringsC;
}

std::string rodName(Stack<Ring>* rod, Stack<Ring>* a, Stack<Ring>* b, Stack<Ring>* c)
{
    if(rod == a) return "A";
    if(rod == b) return "B";
    if(rod == c) return "C";
    return "?";
}

void solveHanoi(int n, Stack<Ring>* from, Stack<Ring>* to, Stack<Ring>* aux,
                Stack<Ring>* rodA, Stack<Ring>* rodB, Stack<Ring>* rodC,
                int max_h, int& moveCount, bool visualize)
{
    if(n == 0) return;

    solveHanoi(n - 1, from, aux, to, rodA, rodB, rodC, max_h, moveCount, visualize);

    Ring ring = from->Pop();
    to->Push(ring);
    moveCount++;

    std::cout << "Ход " << moveCount << ": переместить кольцо "
              << ring.shape << " " << ring.color << " (размер " << ring.size << ") "
              << "со стержня " << rodName(from, rodA, rodB, rodC)
              << " на стержень " << rodName(to, rodA, rodB, rodC) << "\n";

    if(visualize) printHanoiState(rodA, rodB, rodC, max_h);

    solveHanoi(n - 1, aux, to, from, rodA, rodB, rodC, max_h, moveCount, visualize);
}

void runHanoi() {
    int n;
    std::cout << "Введите количество колец (1-8): ";
    std::cin >> n;

    if (n < 1 || n > 8) {
        std::cout << "Некорректное количество. Используем 3.\n";
        n = 3;
    }

    std::cout << "Показывать визуализацию? (1 - да, 0 - нет): ";
    int vis;
    std::cin >> vis;
    bool visualize = (vis == 1);

    Stack<Ring>* rodA = new ArrayStack<Ring>();
    Stack<Ring>* rodB = new ArrayStack<Ring>();
    Stack<Ring>* rodC = new ArrayStack<Ring>();

    std::string colors[] = {"Red", "Blue", "Green", "Yellow", "Purple", "Orange", "Cyan", "White"};
    std::string shapes[] = {"Circle", "Square", "Triangle", "Diamond", "Star", "Hex", "Oval", "Rect"};

    for (int i = n; i >= 1; i--) {
        rodA->Push(Ring(i, colors[i - 1], shapes[i - 1]));
    }

    std::cout << "\n===== НАЧАЛЬНОЕ СОСТОЯНИЕ =====\n";
    printHanoiState(rodA, rodB, rodC, n);

    int moveCount = 0;
    std::cout << "===== РЕШЕНИЕ =====\n";

    solveHanoi(n, rodA, rodC, rodB, rodA, rodB, rodC, n, moveCount, visualize);

    std::cout << "\n===== РЕЗУЛЬТАТ =====\n";
    std::cout << "Решено за " << moveCount << " ходов ";
    std::cout << "(теоретический минимум: " << ((1 << n) - 1) << ")\n";

    if (moveCount == (1 << n) - 1) {
        std::cout << "Решение оптимально!\n";
    }

    delete rodA;
    delete rodB;
    delete rodC;
}

#endif // LAB3_HANOI_H