
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-char.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-char.cpp2"

using digit_value_ret = cpp2::i32;
[[nodiscard]] auto digit_value(cpp2::impl::in<char> c) -> digit_value_ret;
using round_trip_ret = char;


#line 9 "pure2-verify-model-char.cpp2"
[[nodiscard]] auto round_trip(cpp2::impl::in<char> c) -> round_trip_ret;

#line 17 "pure2-verify-model-char.cpp2"
[[nodiscard]] constexpr auto is_quote(cpp2::impl::in<char> c) -> bool;

#line 21 "pure2-verify-model-char.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-char.cpp2"
[[nodiscard]] auto digit_value(cpp2::impl::in<char> c) -> digit_value_ret

#line 4 "pure2-verify-model-char.cpp2"
{
    cpp2::i32 r {0};
    if (cpp2::proof.is_active() && !([_0 = '0', _1 = c, _2 = '9']{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 5 "pure2-verify-model-char.cpp2"
    r = c - '0';
    return r; 
}

#line 9 "pure2-verify-model-char.cpp2"
[[nodiscard]] auto round_trip(cpp2::impl::in<char> c) -> round_trip_ret

{
    char r {'a'};
#line 12 "pure2-verify-model-char.cpp2"
    cpp2::u8 b {std::bit_cast<cpp2::u8>(c)}; 
    r = std::bit_cast<char>(cpp2::move(b));
    return r; 
}

#line 17 "pure2-verify-model-char.cpp2"
[[nodiscard]] constexpr auto is_quote(cpp2::impl::in<char> c) -> bool { 

return c == '"' || c == '\'';  }

#line 21 "pure2-verify-model-char.cpp2"
auto main() -> int { std::cout << digit_value('7') << " " << round_trip('x') << " " << is_quote('"') << "\n";  }

