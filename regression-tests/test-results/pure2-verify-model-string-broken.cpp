
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-string-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-string-broken.cpp2"
auto append(std::string& s, cpp2::impl::in<char> c) -> void;

#line 7 "pure2-verify-model-string-broken.cpp2"
[[nodiscard]] constexpr auto same() -> bool;

#line 13 "pure2-verify-model-string-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-string-broken.cpp2"
auto append(std::string& s, cpp2::impl::in<char> c) -> void

#line 3 "pure2-verify-model-string-broken.cpp2"
{
    CPP2_UFCS(push_back)(s, c);
}

#line 7 "pure2-verify-model-string-broken.cpp2"
[[nodiscard]] constexpr auto same() -> bool

{
    return std::string("ab") == "abc"; 
}

#line 13 "pure2-verify-model-string-broken.cpp2"
auto main() -> int{}

