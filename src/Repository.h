#ifndef PASSMAN_REPOSITORY_H
#define PASSMAN_REPOSITORY_H

#include "Exception.h"

#include <memory>
#include <vector>

namespace passman {

template <typename T>
class Repository {
private:
    std::vector<std::unique_ptr<T>> items;

public:
    Repository() : items() {}

    void add(std::unique_ptr<T> item) {
        if (!item) {
            throw PasswordManagerException("Нельзя добавить пустой объект");
        }
        items.push_back(std::move(item));
    }

    std::unique_ptr<T> removeAt(std::size_t index) {
        if (index >= items.size()) {
            throw PasswordManagerException("Индекс записи вне диапазона");
        }
        auto it = items.begin() + static_cast<std::ptrdiff_t>(index);
        std::unique_ptr<T> removed = std::move(*it);
        items.erase(it);
        return removed;
    }

    T& operator[](std::size_t index) {
        if (index >= items.size()) {
            throw PasswordManagerException("Индекс записи вне диапазона");
        }
        return *items[index];
    }

    const T& operator[](std::size_t index) const {
        if (index >= items.size()) {
            throw PasswordManagerException("Индекс записи вне диапазона");
        }
        return *items[index];
    }

    std::size_t size() const {
        return items.size();
    }

    bool empty() const {
        return items.empty();
    }

    auto begin() { return items.begin(); }
    auto end() { return items.end(); }
    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }

    std::vector<std::unique_ptr<T>>& getItems() {
        return items;
    }

    const std::vector<std::unique_ptr<T>>& getItems() const {
        return items;
    }

    void clear() {
        items.clear();
    }
};

} // namespace passman

#endif
