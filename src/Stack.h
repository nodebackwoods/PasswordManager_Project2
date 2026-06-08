#ifndef PASSMAN_STACK_H
#define PASSMAN_STACK_H

#include "Exception.h"

#include <memory>
#include <utility>

namespace passman {

template <typename T>
class Stack {
private:
    struct Node {
        T value;
        std::unique_ptr<Node> next;

        explicit Node(T&& value, std::unique_ptr<Node> nextNode = nullptr)
            : value(std::move(value)), next(std::move(nextNode)) {}
    };

    std::unique_ptr<Node> topNode;
    std::size_t count;

public:
    Stack() : topNode(nullptr), count(0) {}

    void push(T value) {
        topNode = std::make_unique<Node>(std::move(value), std::move(topNode));
        ++count;
    }

    T pop() {
        if (isEmpty()) {
            throw PasswordManagerException("Стек пуст: отменять нечего");
        }
        T value = std::move(topNode->value);
        topNode = std::move(topNode->next);
        --count;
        return value;
    }

    bool isEmpty() const {
        return count == 0;
    }

    std::size_t size() const {
        return count;
    }
};

} // namespace passman

#endif
