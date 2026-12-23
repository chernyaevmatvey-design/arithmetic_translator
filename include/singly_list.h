#pragma once

#include <stdexcept>

template <typename T>
class SinglyList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    int size;

public:
    SinglyList() : head(nullptr), size(0) {}

    ~SinglyList() {
        clear();
    }

    SinglyList(const SinglyList& other) : head(nullptr), size(0) {
        Node* current = other.head;
        while (current) {
            pushBack(current->data);
            current = current->next;
        }
    }

    SinglyList& operator=(const SinglyList& other) {
        if (this != &other) {
            clear();
            Node* current = other.head;
            while (current) {
                pushBack(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void pushBack(const T& value) {
        Node* newNode = new Node(value);
        if (!head) {
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }

    void pushFront(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        size++;
    }

    T popFront() {
        if (!head) {
            throw std::runtime_error("List is empty");
        }
        Node* temp = head;
        T value = temp->data;
        head = head->next;
        delete temp;
        size--;
        return value;
    }

    T front() const {
        if (!head) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    int getSize() const {
        return size;
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }
};