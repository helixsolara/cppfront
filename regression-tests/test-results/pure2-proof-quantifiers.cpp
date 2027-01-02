
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-quantifiers.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-quantifiers.cpp2"
[[nodiscard]] auto all_below(cpp2::impl::in<int> n) -> bool;

#line 5 "pure2-proof-quantifiers.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-quantifiers.cpp2"
[[nodiscard]] auto all_below(cpp2::impl::in<int> n) -> bool { 

#line 3 "pure2-proof-quantifiers.cpp2"
return cpp2::impl::cmp_greater_eq(n,0);  }

#line 5 "pure2-proof-quantifiers.cpp2"
auto main() -> int{
    int count {5}; 
    if (cpp2::cpp2_default.is_active() && !(cpp2::forall(0, count, cpp2::impl::tag_captures<std::decay_t<decltype(count)>>([]<typename T1>{ static_assert(cpp2::is_sendable_v<T1>, "'count', captured at pure2-proof-quantifiers.cpp2(7,46), may not cross threads: capture a copy that owns its data, or use cpp2::unchecked_send"); }, [_0 = count](auto const& i) mutable -> decltype(auto) { return cpp2::impl::cmp_less(i,_0); }))) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("every index is below the count")); }
    std::cout << cpp2::forall(0, count, [](auto const& i) -> decltype(auto) { return cpp2::impl::cmp_less(i,3);  }) << " ";
    std::cout << cpp2::exists(0, count, [](auto const& i) -> decltype(auto) { return i == 3;  }) << " ";
    std::cout << cpp2::exists(3, 3, [](auto const& i) -> decltype(auto) { return i == 3;  }) << " ";
    std::cout << all_below(cpp2::move(count)) << "\n";
}

