#pragma once

#include "singly_list.h"
#include <stdexcept>

template <typename T>
class MyQueue {
private:
    SinglyList<T> list;

public:
    MyQueue() = default;

    void push(const T& value) {
        list.pushBack(value);
    }

    T pop() {
        if (list.empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return list.popFront();
    }

    T front() const {
        if (list.empty()) {
            throw std::runtime_error("Queue is empty");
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