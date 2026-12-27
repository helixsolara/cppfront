
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-loop-contracts.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-loop-contracts.cpp2"
[[nodiscard]] auto sum_to(cpp2::impl::in<int> n) -> int;

#line 46 "pure2-proof-loop-contracts.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-loop-contracts.cpp2"
[[nodiscard]] auto sum_to(cpp2::impl::in<int> n) -> int

#line 4 "pure2-proof-loop-contracts.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(n,0)) ) { cpp2::proof.report_violation(""); }
#line 5 "pure2-proof-loop-contracts.cpp2"
    auto total {0}; 
    auto i {0}; 
    for( ; [&]{ 
        if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less_eq(i,n)) ) { cpp2::cpp2_default.report_violation(""); } return true; }() && cpp2::impl::cmp_less(i,n); i += 1 ) 

#line 11 "pure2-proof-loop-contracts.cpp2"
    {
        total += i;
    }

    auto j {0}; 
    do {
        j += 1;
    } while ( [&]{ if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less_eq(j,n)) ) { cpp2::cpp2_default.report_violation(""); } return true; }() && 
    cpp2::impl::cmp_less(j,n));

    auto k {0}; 
    while( [&]{ if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less_eq(k,n)) ) { cpp2::cpp2_default.report_violation(""); } return true; }() && cpp2::impl::cmp_less(k,n) ) {
        k += 1;
    }

    std::vector values {1, 2, 3}; 
    for ( 

    auto const& v : values )  { if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(total,0)) ) { cpp2::cpp2_default.report_violation(""); }{
        total += v;
    } }

    auto m {0}; 
    for ( 

    auto const& v : cpp2::move(values) )  { if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less(m,3)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("m stays in range")); } { bool cpp2_broke_1 = true; do {
        if (v == 2) {
            continue;
        }
        total += v;
    } while ((cpp2_broke_1 = false, false)); if (cpp2_broke_1) { break; } m += 1; } }

    return cpp2::move(total) + cpp2::move(j) + cpp2::move(k) + cpp2::move(m); 
}

#line 46 "pure2-proof-loop-contracts.cpp2"
auto main() -> int { std::cout << sum_to(5) << "\n";  }

