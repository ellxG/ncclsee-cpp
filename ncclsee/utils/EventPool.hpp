#pragma once

#include <functional>
#include <iostream>
#include <mutex>
#include <ranges>
#include <unordered_map>
#include <utility>

enum class FlushDecision { Keep, Remove };

template <typename T> class EventPool {
  public:
    using FlushCallback = std::function<FlushDecision(size_t, const T &)>;

  private:
    std::unordered_map<size_t, T> data_;
    std::size_t max_size_;
    size_t next_id_ = 0;
    FlushCallback flush_cb_;
    mutable std::recursive_mutex mtx_;

  public:
    explicit EventPool(const std::size_t maxSize,
                       FlushCallback cb = default_callback)
        : max_size_(maxSize), flush_cb_(std::move(cb)) {}

    ~EventPool() { flush_internal(); }

    auto begin() { return data_.begin(); }

    auto begin() const { return data_.begin(); }

    auto end() { return data_.end(); }

    auto end() const { return data_.end(); }

    template <typename... Args> auto emplace(Args &&...args) {
        std::lock_guard lock(mtx_);

        if (data_.size() >= max_size_) {
            flush_internal();
        }
        if (data_.size() >= max_size_) {
            throw std::runtime_error(
                "EventPool is still full after flushing. Consider increasing "
                "the pool size.");
        }

        const size_t key = next_id_++;
        const auto &[it, success] =
            data_.emplace(std::piecewise_construct, std::forward_as_tuple(key),
                          std::forward_as_tuple(std::forward<Args>(args)...));

        return std::make_tuple(key, it, success);
    }

    auto insert(const T &value) { return emplace(value); }

    auto insert(T &&value) { return emplace(std::move(value)); }

    auto &at(size_t key) {
        std::lock_guard lock(mtx_);
        return data_.at(key);
    }

    auto &at(size_t key) const {
        std::lock_guard lock(mtx_);
        return data_.at(key);
    }

    void flush() {
        std::lock_guard lock(mtx_);
        flush_internal();
    }

    auto remove(size_t key) {
        std::lock_guard lock(mtx_);
        return data_.erase(key) > 0;
    }

    auto size() const {
        std::lock_guard lock(mtx_);
        return data_.size();
    }

  private:
    static FlushDecision default_callback(size_t, const T &) {
        return FlushDecision::Remove; // Default: always remove
    }

    void flush_internal() {
        std::erase_if(data_, [&](auto &kv) {
            return flush_cb_(kv.first, kv.second) == FlushDecision::Remove;
        });
    }
};
