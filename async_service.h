#pragma once
#include <future>
#include <atomic>
#include <memory>
#include <chrono>
#include <thread>
#include <vector>
#include <mutex>
#include <functional>
#include <stdexcept>

template <typename T>
class AsyncService {
public:
    using CancelToken = std::shared_ptr<std::atomic<bool>>;

    template <typename Fn>
    std::future<T> run(Fn fn, CancelToken token = nullptr) {
        return std::async(std::launch::async, [fn, token]() mutable {
            if (token && token->load()) throw std::runtime_error("cancelled");
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            if (token && token->load()) throw std::runtime_error("cancelled");
            return fn();
            });
    }
};

class SequencedWriter {
public:
    void enqueue(std::function<void()> job) {
        std::lock_guard<std::mutex> lg(m_);
        queue_.push_back(std::move(job));
    }
    void flush() {
        std::lock_guard<std::mutex> lg(m_);
        for (auto& j : queue_) j();
        queue_.clear();
    }
private:
    std::mutex m_;
    std::vector<std::function<void()>> queue_;
};