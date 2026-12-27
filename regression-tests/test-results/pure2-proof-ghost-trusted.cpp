
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-ghost-trusted.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-ghost-trusted.cpp2"

#line 5 "pure2-proof-ghost-trusted.cpp2"
[[nodiscard]] auto clamp(cpp2::impl::in<int> x) -> int;

#line 16 "pure2-proof-ghost-trusted.cpp2"
[[nodiscard]] auto run(cpp2::impl::in<int> x) -> int;

#line 25 "pure2-proof-ghost-trusted.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-ghost-trusted.cpp2"

#line 5 "pure2-proof-ghost-trusted.cpp2"
[[nodiscard]] auto clamp(cpp2::impl::in<int> x) -> int

{
    if (cpp2::impl::cmp_greater_eq(x,9)) {
        return 9; 
    }
    return x; 
}

#line 16 "pure2-proof-ghost-trusted.cpp2"
[[nodiscard]] auto run(cpp2::impl::in<int> x) -> int

#line 19 "pure2-proof-ghost-trusted.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(x,0)) ) { cpp2::proof.report_violation(CPP2_CONTRACT_MSG("x is not negative")); }

#line 22 "pure2-proof-ghost-trusted.cpp2"
    return x + 1; 
}

#line 25 "pure2-proof-ghost-trusted.cpp2"
auto main() -> int { std::cout << run(1) << " " << clamp(20) << "\n";  }

