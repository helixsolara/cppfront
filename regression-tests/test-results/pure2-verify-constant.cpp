
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-constant.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-constant.cpp2"
std::size_t inline constexpr limit{ 128u };
#line 2 "pure2-verify-constant.cpp2"
std::size_t inline constexpr twice_limit{ limit * 2u };

using deeper_ret = std::size_t;
#line 4 "pure2-verify-constant.cpp2"
[[nodiscard]] auto deeper(cpp2::impl::in<std::size_t> depth) -> deeper_ret;

#line 12 "pure2-verify-constant.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-constant.cpp2"

#line 4 "pure2-verify-constant.cpp2"
[[nodiscard]] auto deeper(cpp2::impl::in<std::size_t> depth) -> deeper_ret

#line 7 "pure2-verify-constant.cpp2"
{
    std::size_t r {0};
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(depth,limit)) ) { cpp2::proof.report_violation(""); }
#line 8 "pure2-verify-constant.cpp2"
    r = depth + 1u;
    return r; 
}

#line 12 "pure2-verify-constant.cpp2"
auto main() -> int { std::cout << deeper(3) << "\n";  }

