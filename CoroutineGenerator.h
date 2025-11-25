#pragma once
#include <coroutine>
#include <iostream>
#include <random>
#include <optional>
#include <cmath>

template <typename T>
struct Generator
{
    struct promise_type
    {
        T current_value;

        Generator get_return_object() {
            return Generator{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }

        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        
        std::suspend_always yield_value(T value) {
            current_value = value;
            return {};
        }
        void unhandled_exception() { throw; }
        void return_void() {}
    };

    using CoroHandle = std::coroutine_handle<promise_type>;

    CoroHandle handle;

    Generator(CoroHandle h) : handle(h) {}
    ~Generator() { if (handle) handle.destroy(); }
    Generator(const Generator&) = delete;
    Generator(Generator&& other) noexcept : handle(other.handle) { other.handle = nullptr; }

    std::optional<T> next() {
        if (!handle || handle.done()) {
            return std::nullopt;
        }
        handle.resume();
        if (handle.done()) {
            return std::nullopt;
        }
        return handle.promise().current_value;
    }
};

 struct SimpleResumeAwaiter {
     bool await_ready() const noexcept { return false; }
     void await_suspend(std::coroutine_handle<> h) noexcept {}
     void await_resume() const noexcept {}
 };

 Generator<int> random_sequence_generator(int min_val, int max_val, int diff_threshold)
 {
     std::random_device rd;
     std::mt19937 gen(rd());
     std::uniform_int_distribution<> distrib(min_val, max_val);
     
     int current_number = distrib(gen);
     int previous_number = max_val + diff_threshold + 1;
     while (true)
     {
         int difference = std::abs(current_number - previous_number);
         
         if (difference < diff_threshold)
         {
             std::cout << "|" << current_number << " - " << previous_number << "| = " << difference << " < " << diff_threshold << ". \n";
             co_return;
         }
         co_yield current_number;
         co_await SimpleResumeAwaiter{};
         
         previous_number = current_number;
         
         current_number = distrib(gen);
     }
 }
   