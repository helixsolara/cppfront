#include <coroutine>
#include <exception>
#include <iostream>
#include <string>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-coroutine-body-parameters.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-coroutine-body-parameters.cpp2"
#line 6 "mixed-coroutine-body-parameters.cpp2"

//  A coroutine that runs at once and frees itself
struct job {
    struct promise_type {
        job get_return_object() { return {}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };
};

struct base {
    virtual std::string who() const { return "base"; }
    virtual ~base() = default;
};
struct derived : base {
    std::string who() const override { return "derived"; }
};

//  Counts how often it is copied
struct counted {
    inline static int copies = 0;
    counted() = default;
    counted(counted const&) { ++copies; }
};

//  In a coroutine, only its own parameters are its copies: a handler's
//  parameter and a loop's still refer to the object, as anywhere else
#line 35 "mixed-coroutine-body-parameters.cpp2"
[[nodiscard]] auto run() -> job;

#line 53 "mixed-coroutine-body-parameters.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-coroutine-body-parameters.cpp2"

#line 35 "mixed-coroutine-body-parameters.cpp2"
[[nodiscard]] auto run() -> job
{
    try {
        throw(derived());
    } catch (
    cpp2::impl::in<base> thrown) {
        std::cout << "caught " + cpp2::to_string(CPP2_UFCS(who)(thrown)) + "\n";
    }

    std::vector<counted> values {counted(), counted()}; 
    counted::copies = 0;
    for ( auto const& each : cpp2::move(values) ) {
        static_cast<void>(each);
    }
    std::cout << "copies " + cpp2::to_string(counted::copies) + "\n";
    co_return ; 
}

#line 53 "mixed-coroutine-body-parameters.cpp2"
auto main() -> int{static_cast<void>(run()); }

