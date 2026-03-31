#include <iostream>
#include <fstream>
#include <string>

struct Node {
    int data;
    Node* next;
};

void push(Node*& top, int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = top;
    top = newNode; 
}

void createFromKeyboard(Node*& top) {
    int count, value;
    std::cout << "Введіть кількість елементів для додавання з клавіатури: ";
    std::cin >> count;

    for (int i = 0; i < count; ++i) {
        std::cout << "Введіть число " << (i + 1) << ": ";
        std::cin >> value;
        push(top, value);
    }
}

void createFromFile(Node*& top, const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Помилка: не вдалося відкрити файл '" << filename << "'." << std::endl;
        return;
    }

    int value;
    int addedCount = 0;
    while (file >> value) {
        push(top, value);
        addedCount++;
    }

    file.close();
    std::cout << "З файлу успішно зчитано " << addedCount << " елементів." << std::endl;
}

void analyzeStack(Node* top, int& positives, int& negatives, int& zeros, int& length) {
    positives = 0;
    negatives = 0;
    zeros = 0;
    length = 0;

    Node* current = top;
    while (current != nullptr) {
        if (current->data > 0) {
            positives++;
        }
        else if (current->data < 0) {
            negatives++;
        }
        else {
            zeros++;
        }

        length++;
        current = current->next;
    }
}

void printStack(Node* top) {
    if (top == nullptr) {
        std::cout << "Стек порожній." << std::endl;
        return;
    }

    std::cout << "Вміст стеку (від вершини до дна): ";
    Node* current = top;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

void deleteStack(Node*& top) {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next; 
        delete temp;     
    }
}

int main() {

    Node* stackTop = nullptr;

    std::string filename = "numbers.txt";
    std::cout << "--- Зчитування з файлу ---" << std::endl;
    createFromFile(stackTop, filename);

    std::cout << "\n--- Введення з клавіатури ---" << std::endl;
    createFromKeyboard(stackTop);

    std::cout << "\n--- Виведення стеку ---" << std::endl;
    printStack(stackTop);

    std::cout << "\n--- Аналіз даних ---" << std::endl;
    int posCount, negCount, zeroCount, totalLength;

    analyzeStack(stackTop, posCount, negCount, zeroCount, totalLength);

    std::cout << "Довжина стеку: " << totalLength << std::endl;
    std::cout << "Кількість додатних чисел: " << posCount << std::endl;
    std::cout << "Кількість від'ємних чисел: " << negCount << std::endl;
    std::cout << "Кількість нулів: " << zeroCount << std::endl;

    deleteStack(stackTop);

    return 0;
}