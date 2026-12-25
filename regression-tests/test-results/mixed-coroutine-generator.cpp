#include <coroutine>
#include <exception>
#include <iostream>
#include <utility>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-coroutine-generator.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-coroutine-generator.cpp2"
#line 5 "mixed-coroutine-generator.cpp2"

//  A generator that can be sent a value back
struct numbers {
    struct promise_type {
        int value = 0;
        int sent = 0;
        numbers get_return_object() { return numbers{ std::coroutine_handle<promise_type>::from_promise(*this) }; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        auto yield_value(int v) {
            value = v;
            struct waiter {
                promise_type& promise;
                bool await_ready() noexcept { return false; }
                void await_suspend(std::coroutine_handle<>) noexcept {}
                int await_resume() noexcept { return promise.sent; }
            };
            return waiter{*this};
        }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };

    std::coroutine_handle<promise_type> handle;
    explicit numbers(std::coroutine_handle<promise_type> h) : handle{h} {}
    numbers(numbers&& that) noexcept : handle{std::exchange(that.handle, {})} {}
    ~numbers() { if (handle) { handle.destroy(); } }

    bool next(int send = 0) { handle.promise().sent = send; handle.resume(); return !handle.done(); }
    int value() const { return handle.promise().value; }
};

#line 37 "mixed-coroutine-generator.cpp2"
[[nodiscard]] auto squares(int const count) -> numbers;

#line 43 "mixed-coroutine-generator.cpp2"
[[nodiscard]] auto sums() -> numbers;

#line 51 "mixed-coroutine-generator.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-coroutine-generator.cpp2"

#line 37 "mixed-coroutine-generator.cpp2"
[[nodiscard]] auto squares(int const count) -> numbers{
{
auto i{1};
#line 38 "mixed-coroutine-generator.cpp2"
    for( ; cpp2::impl::cmp_less_eq(i,count); ++i ) {
        co_yield i * i;
    }
}
#line 41 "mixed-coroutine-generator.cpp2"
}

#line 43 "mixed-coroutine-generator.cpp2"
[[nodiscard]] auto sums() -> numbers{
    auto total {0}; 
    while( cpp2::impl::cmp_less(total,30) ) {
        auto sent {co_yield total + 1}; 
        total += cpp2::move(sent);
    }
}

#line 51 "mixed-coroutine-generator.cpp2"
auto main() -> int{
    auto s {squares(4)}; 
    while( CPP2_UFCS(next)(s) ) {
        std::cout << CPP2_UFCS(value)(s) << " ";
    }
    std::cout << "\n";
    auto t {sums()}; 
    while( CPP2_UFCS(next)(t, 10) ) {
        std::cout << CPP2_UFCS(value)(t) << " ";
    }
    std::cout << "\n";
}

