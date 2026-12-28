
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-ghost-statements.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-ghost-statements.cpp2"
//  Ghost assignments, steps and calls are left out of the C++

#line 4 "pure2-proof-ghost-statements.cpp2"
[[nodiscard]] auto run(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 19 "pure2-proof-ghost-statements.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-ghost-statements.cpp2"

#line 4 "pure2-proof-ghost-statements.cpp2"
[[nodiscard]] auto run(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32

#line 7 "pure2-proof-ghost-statements.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(x,1000)) ) { cpp2::proof.report_violation(""); }

#line 14 "pure2-proof-ghost-statements.cpp2"
    return x + 1; 
}

#line 19 "pure2-proof-ghost-statements.cpp2"
auto main() -> int { std::cout << run(1) << "\n";  }

