#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-sendable-function.cpp2"

#line 24 "mixed-sendable-function.cpp2"
class counter;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-sendable-function.cpp2"

#line 8 "mixed-sendable-function.cpp2"
//  A function expression whose captures may all go to another thread may go
//  there itself

#line 11 "mixed-sendable-function.cpp2"
template<typename F> auto run(F work) -> void;

#line 18 "mixed-sendable-function.cpp2"
//  Work for this thread takes any function
template<typename F> auto here(F work) -> void;

#line 24 "mixed-sendable-function.cpp2"
class counter
 {
    private: int total {40}; 

    public: explicit counter();

    public: auto report() const& -> void;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;


#line 39 "mixed-sendable-function.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-sendable-function.cpp2"

#line 11 "mixed-sendable-function.cpp2"
template<typename F> auto run(F work) -> void
{
    static_assert(cpp2::shows_sendable_work<F>());
    std::thread thread {cpp2::move(work)}; 
    CPP2_UFCS(join)(cpp2::move(thread));
}

#line 19 "mixed-sendable-function.cpp2"
template<typename F> auto here(F work) -> void{
    std::cout << "sendable: " + cpp2::to_string(cpp2::is_sendable_work_v<F>) + "\n";
    cpp2::move(work)();
}

#line 28 "mixed-sendable-function.cpp2"
    counter::counter(){}

#line 30 "mixed-sendable-function.cpp2"
    auto counter::report() const& -> void
    {
        auto copied {total}; 
        run(cpp2::impl::tag_captures<std::decay_t<decltype(copied)>>([]<typename T1>{ static_assert(cpp2::is_sendable_v<T1>, "'copied', captured at mixed-sendable-function.cpp2(33,67), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); }, [_0 = cpp2::move(copied)]() mutable -> void{std::cout << "member copy " + cpp2::to_string(_0) + "\n"; }));

        //  One that names a member refers to the object, so it stays here
        std::string name {"total"}; 
        here([&, _1 = cpp2::move(name)]() mutable -> void{std::cout << "member " + cpp2::to_string(_1) + " " + cpp2::to_string(total) + "\n"; });
    }

#line 41 "mixed-sendable-function.cpp2"
auto main() -> int{
    std::string name {"worker"}; 
    std::vector<int> values {1, 2, 3}; 
    auto shared {std::make_shared<std::string>("fixed")}; 
    std::shared_ptr<std::string const> constant {cpp2::move(shared)}; 

    run(cpp2::impl::tag_captures<std::decay_t<decltype(name)>, std::decay_t<decltype(values)>>([]<typename T1, typename T2>{ static_assert(cpp2::is_sendable_v<T1>, "'name', captured at mixed-sendable-function.cpp2(47,51), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); static_assert(cpp2::is_sendable_v<T2>, "'values', captured at mixed-sendable-function.cpp2(47,86), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); }, [_0 = name, _1 = cpp2::move(values)]() mutable -> void{std::cout << "" + cpp2::to_string(_0) + " has " + cpp2::to_string(CPP2_UFCS(size)(_1)) + " values\n"; }));
    run(cpp2::impl::tag_captures<std::decay_t<decltype(constant)>>([]<typename T1>{ static_assert(cpp2::is_sendable_v<T1>, "'constant', captured at mixed-sendable-function.cpp2(48,58), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); }, [_0 = cpp2::move(constant)]() mutable -> void{std::cout << "shared " + cpp2::to_string(*cpp2::impl::assert_not_null(_0)) + "\n"; }));
    run([]() -> void{std::cout << "no captures\n"; });

    //  A view is of what this thread owns
    std::string_view view {cpp2::move(name)}; 
    here(cpp2::impl::tag_captures<std::decay_t<decltype(view)>>([]<typename T1>{ static_assert(cpp2::is_sendable_v<T1>, "'view', captured at mixed-sendable-function.cpp2(53,57), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); }, [_0 = cpp2::move(view)]() mutable -> void{std::cout << "view " + cpp2::to_string(_0) + "\n"; }));

    counter c {}; 
    CPP2_UFCS(report)(cpp2::move(c));
}

