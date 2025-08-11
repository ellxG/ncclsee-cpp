#pragma once

#include <mutex>
#include <unordered_map>

template <typename T> class EventPool : public std::unordered_map<size_t, T> {
    using iterator = typename std::unordered_map<size_t, T>::iterator;

    std::size_t max_size;
    std::size_t idx;

    std::mutex mtx;

  public:
    explicit EventPool(std::size_t size) : max_size(size), idx(0) {
        this->reserve(size);
    }

    template <typename... Args> auto emplace(Args &&...args) {
        std::lock_guard<std::mutex> lock(mtx);
        size_t key = idx++;
        if (this->size() >= max_size) {
            // If the pool is full, remove the oldest element
            this->erase(key - max_size);
        }
        auto result = std::unordered_map<size_t, T>::emplace(
            std::piecewise_construct,
            std::forward_as_tuple(key),
            std::forward_as_tuple(args...));
        return std::make_tuple(key, result.first, result.second);
    }

    auto insert(const T &value) { return emplace(value); }

    auto insert(T &&value) { return emplace(std::move(value)); }

    T &operator[](size_t key) {
        std::lock_guard<std::mutex> lock(mtx);
        return std::unordered_map<size_t, T>::at(key);
    }
};
