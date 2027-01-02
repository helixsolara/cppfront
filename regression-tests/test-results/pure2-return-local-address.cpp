

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-return-local-address.cpp2"

#line 38 "pure2-return-local-address.cpp2"
class box;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-return-local-address.cpp2"
//  Returning these addresses is fine: the object outlives the function

#line 3 "pure2-return-local-address.cpp2"
extern std::atomic<int> counter;

[[nodiscard]] auto from_inout(int& x) -> int*;

#line 9 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_in_ref(int const& x) -> int const*;

#line 13 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_large_in(cpp2::impl::in<std::string> x) -> std::string const*;

#line 17 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_static() -> int*;

#line 22 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_global() -> std::atomic<int>*;

#line 26 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_reference(int& x) -> int*;

#line 31 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_loop(cpp2::impl::in<std::vector<std::string>> names) -> std::string const*;

#line 38 "pure2-return-local-address.cpp2"
class box {
    public: int value {4}; 
    public: [[nodiscard]] auto get() & -> int*;
    public: [[nodiscard]] auto me() & -> box*;
    public: box() = default;
    public: box(box const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(box const&) -> void = delete;

#line 42 "pure2-return-local-address.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-return-local-address.cpp2"

#line 3 "pure2-return-local-address.cpp2"
std::atomic<int> counter {0}; static_assert(cpp2::impl::is_allowed_global_v<decltype(counter)>, "global 'counter' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 

#line 5 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_inout(int& x) -> int*{
    return &x; 
}

#line 9 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_in_ref(int const& x) -> int const*{
    return &x; 
}

#line 13 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_large_in(cpp2::impl::in<std::string> x) -> std::string const*{
    static_assert(std::is_lvalue_reference_v<decltype(x)>, "the address of 'x' is returned, but 'x' is this function's own object"); return &x; 
}

#line 17 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_static() -> int*{
    static int kept {3}; 
    return &kept; 
}

#line 22 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_global() -> std::atomic<int>*{
    return &counter; 
}

#line 26 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_reference(int& x) -> int*{
    std::add_lvalue_reference_t<int> r {x}; 
    static_assert(std::is_lvalue_reference_v<decltype(r)>, "the address of 'r' is returned, but 'r' is this function's own object"); return &r; 
}

#line 31 "pure2-return-local-address.cpp2"
[[nodiscard]] auto from_loop(cpp2::impl::in<std::vector<std::string>> names) -> std::string const*{
    for ( auto const& name : names ) {
        static_assert(std::is_lvalue_reference_v<decltype(name)>, "the address of 'name' is returned, but 'name' is this function's own object"); return &name; 
    }
    return nullptr; 
}

#line 40 "pure2-return-local-address.cpp2"
    [[nodiscard]] auto box::get() & -> int* { return &value;  }
#line 41 "pure2-return-local-address.cpp2"
    [[nodiscard]] auto box::me() & -> box* { return &(*this);  }

#line 44 "pure2-return-local-address.cpp2"
auto main() -> int{
    auto n {5}; 
    std::string s {"text"}; 
    std::vector<std::string> names {"one"}; 
    box b {}; 
    std::cout << *cpp2::impl::assert_not_null(from_inout(n)) << *cpp2::impl::assert_not_null(from_in_ref(n)) << *cpp2::impl::assert_not_null(from_large_in(cpp2::move(s))) << "\n";
    std::cout << *cpp2::impl::assert_not_null(from_static()) << CPP2_UFCS(load)((*cpp2::impl::assert_not_null(from_global()))) << *cpp2::impl::assert_not_null(from_reference(n)) << "\n";
    std::cout << *cpp2::impl::assert_not_null(from_loop(cpp2::move(names))) << *cpp2::impl::assert_not_null(CPP2_UFCS(get)(b)) << (*cpp2::impl::assert_not_null(CPP2_UFCS(me)(b))).value << "\n";
    static_cast<void>(cpp2::move(n));
}

