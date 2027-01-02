#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-send-function.cpp2"

#line 16 "mixed-send-function.cpp2"
class counter;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-send-function.cpp2"

#line 7 "mixed-send-function.cpp2"
//  'send :() = ...' is a function whose captures may go to another thread

#line 9 "mixed-send-function.cpp2"
template<typename F> auto run(F work) -> void;

#line 16 "mixed-send-function.cpp2"
class counter
 {
    private: int total {40}; 

    public: explicit counter();

    public: auto report() const& -> void;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;


#line 27 "mixed-send-function.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-send-function.cpp2"

#line 9 "mixed-send-function.cpp2"
template<typename F> auto run(F work) -> void
{
    static_assert(cpp2::is_sendable_work_v<F>);
    std::thread thread {cpp2::move(work)}; 
    CPP2_UFCS(join)(cpp2::move(thread));
}

#line 20 "mixed-send-function.cpp2"
    counter::counter(){}

#line 22 "mixed-send-function.cpp2"
    auto counter::report() const& -> void
    {
        auto copied {total}; 
        run(cpp2::impl::make_sent([_0 = cpp2::impl::sent_capture(cpp2::move(copied))]() mutable -> void{std::cout << "member copy " + cpp2::to_string(_0) + "\n"; }));
    }

#line 29 "mixed-send-function.cpp2"
auto main() -> int{
    std::string name {"worker"}; 
    std::vector<int> values {1, 2, 3}; 
    auto shared {std::make_shared<std::string>("fixed")}; 
    std::shared_ptr<std::string const> constant {cpp2::move(shared)}; 

    run(cpp2::impl::make_sent([_0 = cpp2::impl::sent_capture(cpp2::move(name)), _1 = cpp2::impl::sent_capture(cpp2::move(values))]() mutable -> void{std::cout << "" + cpp2::to_string(_0) + " has " + cpp2::to_string(CPP2_UFCS(size)(_1)) + " values\n"; }));
    run(cpp2::impl::make_sent([_0 = cpp2::impl::sent_capture(cpp2::move(constant))]() mutable -> void{std::cout << "shared " + cpp2::to_string(*cpp2::impl::assert_not_null(_0)) + "\n"; }));
    run(cpp2::impl::make_sent([]() -> void{std::cout << "no captures\n"; }));

    //  'send' is still an ordinary name elsewhere
    auto send {3}; 
    std::cout << "send is " + cpp2::to_string(cpp2::move(send)) + "\n";

    counter c {}; 
    CPP2_UFCS(report)(cpp2::move(c));
}

