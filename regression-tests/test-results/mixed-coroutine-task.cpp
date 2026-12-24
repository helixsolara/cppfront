#include <coroutine>
#include <exception>
#include <iostream>
#include <string>
#include <utility>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-coroutine-task.cpp2"

#line 76 "mixed-coroutine-task.cpp2"
class counter;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-coroutine-task.cpp2"
#line 6 "mixed-coroutine-task.cpp2"

//  A lazy task, awaited once and only as an rvalue
template<typename T>
struct task {
    struct promise_type {
        T value{};
        std::coroutine_handle<> then = std::noop_coroutine();
        task get_return_object() { return task{ std::coroutine_handle<promise_type>::from_promise(*this) }; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        struct last {
            bool await_ready() noexcept { return false; }
            std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept { return h.promise().then; }
            void await_resume() noexcept {}
        };
        last final_suspend() noexcept { return {}; }
        void return_value(T v) { value = std::move(v); }
        void unhandled_exception() { std::terminate(); }
    };

    std::coroutine_handle<promise_type> handle;
    explicit task(std::coroutine_handle<promise_type> h) : handle{h} {}
    task(task&& that) noexcept : handle{std::exchange(that.handle, {})} {}
    ~task() { if (handle) { handle.destroy(); } }

    auto operator co_await() && {
        struct waiter {
            std::coroutine_handle<promise_type> handle;
            bool await_ready() noexcept { return false; }
            std::coroutine_handle<> await_suspend(std::coroutine_handle<> then) noexcept { handle.promise().then = then; return handle; }
            T await_resume() { return std::move(handle.promise().value); }
        };
        return waiter{handle};
    }
};

template<typename T>
T get(task<T> t) { t.handle.resume(); return std::move(t.handle.promise().value); }

//  A coroutine that runs at once and frees itself, and the point it waits at
struct job {
    struct promise_type {
        job get_return_object() { return {}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };
};
inline std::coroutine_handle<> paused;
struct suspend_here {
    bool await_ready() noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h) noexcept { paused = h; }
    void await_resume() noexcept {}
};

#line 61 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto one() -> task<int>;

[[nodiscard]] auto add(int const a) -> task<int>;

#line 68 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto twice(task<int> t) -> task<int>;

[[nodiscard]] auto checks() -> task<bool>;

#line 76 "mixed-coroutine-task.cpp2"
class counter {
    public: int start {40}; 
    public: explicit counter();
    public: [[nodiscard]] auto total() const& -> task<int>;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;

#line 80 "mixed-coroutine-task.cpp2"
};

[[nodiscard]] auto lambdas() -> task<int>;

#line 87 "mixed-coroutine-task.cpp2"
//  What the caller passes is gone before the coroutine reads it
[[nodiscard]] auto show(std::string const copied, std::string moved, auto const generic) -> job;

#line 93 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto made() -> std::string;

auto main() -> int;

#line 106 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto co_await_free() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-coroutine-task.cpp2"

#line 61 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto one() -> task<int>{co_return 1; }

#line 63 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto add(int const a) -> task<int>{
    auto b {co_await one()}; 
    co_return a + cpp2::move(b); 
}

#line 68 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto twice(task<int> t) -> task<int>{co_return 2 * co_await cpp2::move(t); }

#line 70 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto checks() -> task<bool>{
    auto between {[_0 = 0, _1 = co_await one(), _2 = 3]{ return cpp2::impl::cmp_less(_0,_1) && cpp2::impl::cmp_less(_1,_2); }()}; 
    auto none {!((co_await one() == 2))}; 
    co_return cpp2::move(between) && cpp2::move(none); 
}

#line 78 "mixed-coroutine-task.cpp2"
    counter::counter(){}
#line 79 "mixed-coroutine-task.cpp2"
    [[nodiscard]] auto counter::total() const& -> task<int>{co_return start + co_await one(); }

#line 82 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto lambdas() -> task<int>{
    auto five {[]() -> task<int>{co_return 5; }}; 
    co_return co_await cpp2::move(five)(); 
}

#line 88 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto show(std::string const copied, std::string moved, auto const generic) -> job{
    co_await suspend_here();
    std::cout << copied << ", " << cpp2::move(moved) << ", " << generic << "\n";
}

#line 93 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto made() -> std::string { return "a string long enough to be on the heap";  }

#line 95 "mixed-coroutine-task.cpp2"
auto main() -> int{
    std::cout << get(add(co_await_free())) << "\n";
    std::cout << get(CPP2_UFCS(twice)(one())) << "\n";
    std::cout << std::boolalpha << get(checks()) << "\n";
    counter c {}; 
    std::cout << get(CPP2_UFCS(total)(cpp2::move(c))) << "\n";
    std::cout << get(lambdas()) << "\n";
    static_cast<void>(show(made(), made(), made()));
    CPP2_UFCS(resume)(paused);
}

#line 106 "mixed-coroutine-task.cpp2"
[[nodiscard]] auto co_await_free() -> int { return 41;  }

