#pragma once

#include "singly_list.h"
#include <stdexcept>

template <typename T>
class MyStack {
private:
    SinglyList<T> list;

public:
    MyStack() = default;

    void push(const T& value) {
        list.pushFront(value);
    }

    T pop() {
        if (list.empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return list.popFront();
    }

    T top() const {
        if (list.empty()) {
            throw std::runtime_error("Stack is empty");
        }
        return list.front();
    }

    bool empty() const {
        return list.empty();
    }

    int size() const {
        return list.getSize();
    }
};