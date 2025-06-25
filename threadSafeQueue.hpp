// ThreadSafeQueue.h
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

template <typename T>
class ThreadSafeQueue
{
private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cond_var_;

public:
    ThreadSafeQueue() = default;
    ~ThreadSafeQueue() = default;

    // Disable copying
    ThreadSafeQueue(const ThreadSafeQueue &) = delete;
    ThreadSafeQueue &operator=(const ThreadSafeQueue &) = delete;

    // Push an item into the queue
    void push(const T &item)
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(item);
        }
        cond_var_.notify_one();
    }

    // Try to pop an item; blocks if empty
    T wait_and_pop()
    {
        std::unique_lock<std::mutex> lock(mutex_);
        cond_var_.wait(lock, [this]()
                       { return !queue_.empty(); });

        T item = queue_.front();
        queue_.pop();
        return item;
    }

    // Try to pop with timeout
    std::optional<T> try_pop_for(std::chrono::milliseconds timeout)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        if (!cond_var_.wait_for(lock, timeout, [this]()
                                { return !queue_.empty(); }))
        {
            return std::nullopt;
        }
        T item = queue_.front();
        queue_.pop();
        return item;
    }

    // Non-blocking try_pop
    std::optional<T> try_pop()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.empty())
            return std::nullopt;

        T item = queue_.front();
        queue_.pop();
        return item;
    }

    bool empty() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

    size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }
};
