
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-string.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-string.cpp2"
auto append(std::string& s, cpp2::impl::in<char> c) -> void;

#line 8 "pure2-verify-model-string.cpp2"
auto null_word(std::string& s) -> void;

#line 14 "pure2-verify-model-string.cpp2"
[[nodiscard]] constexpr auto same() -> bool;
using dots_ret = std::string;


#line 20 "pure2-verify-model-string.cpp2"
[[nodiscard]] auto dots(cpp2::impl::in<cpp2::i32> n) -> dots_ret;

#line 35 "pure2-verify-model-string.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-string.cpp2"
auto append(std::string& s, cpp2::impl::in<char> c) -> void

#line 4 "pure2-verify-model-string.cpp2"
{
    CPP2_UFCS(push_back)(s, c);
}

#line 8 "pure2-verify-model-string.cpp2"
auto null_word(std::string& s) -> void

{
    s += "null";
}

#line 14 "pure2-verify-model-string.cpp2"
[[nodiscard]] constexpr auto same() -> bool

{
    return std::string("ab") == "ab"; 
}

#line 20 "pure2-verify-model-string.cpp2"
[[nodiscard]] auto dots(cpp2::impl::in<cpp2::i32> n) -> dots_ret

#line 24 "pure2-verify-model-string.cpp2"
{
    std::string s {};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 100]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 25 "pure2-verify-model-string.cpp2"
    cpp2::i32 i {0}; 
    for( ; cpp2::impl::cmp_less(i,n); ++i ) 

#line 29 "pure2-verify-model-string.cpp2"
    {
        CPP2_UFCS(push_back)(s, '.');
    }
    return s; 
}

#line 35 "pure2-verify-model-string.cpp2"
auto main() -> int{
    std::string s {"a"}; 
    append(s, 'b');
    null_word(s);
    std::cout << cpp2::move(s) << " " << same() << " " << dots(3) << "\n";
}

