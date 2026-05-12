#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>

using namespace std;

struct Node {
    string data;
    Node* next;
};

struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
};

void enqueue(Queue& q, string value) {
    Node* newNode = new Node{ value, nullptr };
    if (q.tail == nullptr) {
        q.head = q.tail = newNode;
    }
    else {
        q.tail->next = newNode;
        q.tail = newNode;
    }
}

void printQueue(const Queue& q, string title) {
    cout << "--- " << title << " ---" << endl;
    Node* current = q.head;
    if (!current) {
        cout << "Queue is empty!" << endl;
    }
    else {
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
    cout << "------------------------" << endl;
}

void loadFromFile(Queue& q, string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        ofstream outFile(filename);
        outFile << "apple banana strawberry kiwi peach";
        outFile.close();
        file.open(filename);
    }
    string word;
    while (file >> word) {
        enqueue(q, word);
    }
    file.close();
}

void findMinMaxIndices(const Queue& q, int& minIdx, int& maxIdx) {
    if (!q.head) return;
    Node* current = q.head;
    int currentIdx = 0;
    size_t minLen = current->data.length();
    size_t maxLen = current->data.length();
    minIdx = 0; maxIdx = 0;

    while (current) {
        if (current->data.length() < minLen) {
            minLen = current->data.length();
            minIdx = currentIdx;
        }
        if (current->data.length() > maxLen) {
            maxLen = current->data.length();
            maxIdx = currentIdx;
        }
        current = current->next;
        currentIdx++;
    }
}

Queue copyBetween(const Queue& q, int idx1, int idx2) {
    Queue result;
    int start = (idx1 < idx2) ? idx1 : idx2;
    int end = (idx1 < idx2) ? idx2 : idx1;

    Node* current = q.head;
    int currentIdx = 0;
    while (current) {
        if (currentIdx >= start && currentIdx <= end) {
            enqueue(result, current->data);
        }
        current = current->next;
        currentIdx++;
    }
    return result;
}

void clearQueue(Queue& q) {
    while (q.head) {
        Node* temp = q.head;
        q.head = q.head->next;
        delete temp;
    }
    q.tail = nullptr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Queue mainQueue;
    loadFromFile(mainQueue, "input.txt");

    if (!mainQueue.head) {
        cout << "Error: No data found!" << endl;
        return 1;
    }

    printQueue(mainQueue, "Full Queue from File");

    int minIdx, maxIdx;
    findMinMaxIndices(mainQueue, minIdx, maxIdx);

    cout << "Min length word index: " << minIdx << endl;
    cout << "Max length word index: " << maxIdx << endl;

    Queue subQueue = copyBetween(mainQueue, minIdx, maxIdx);
    printQueue(subQueue, "Copied Sub-Queue");

    clearQueue(subQueue);
    clearQueue(mainQueue);

    system("pause");
    return 0;
}
