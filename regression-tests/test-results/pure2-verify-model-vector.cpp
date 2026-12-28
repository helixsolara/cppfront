
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-vector.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-vector.cpp2"
auto add(std::vector<cpp2::i32>& v, cpp2::impl::in<cpp2::i32> x) -> void;
using zeros_ret = std::vector<cpp2::i32>;


#line 8 "pure2-verify-model-vector.cpp2"
[[nodiscard]] auto zeros(cpp2::impl::in<cpp2::i32> n) -> zeros_ret;

#line 23 "pure2-verify-model-vector.cpp2"
auto names(std::vector<std::string>& v, cpp2::impl::in<std::string> name) -> void;

#line 30 "pure2-verify-model-vector.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-vector.cpp2"
auto add(std::vector<cpp2::i32>& v, cpp2::impl::in<cpp2::i32> x) -> void

#line 4 "pure2-verify-model-vector.cpp2"
{
    CPP2_UFCS(push_back)(v, x);
}

#line 8 "pure2-verify-model-vector.cpp2"
[[nodiscard]] auto zeros(cpp2::impl::in<cpp2::i32> n) -> zeros_ret

#line 12 "pure2-verify-model-vector.cpp2"
{
    std::vector<cpp2::i32> v {};
    if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 100]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
#line 13 "pure2-verify-model-vector.cpp2"
    cpp2::i32 i {0}; 
    for( ; cpp2::impl::cmp_less(i,n); ++i ) 

#line 17 "pure2-verify-model-vector.cpp2"
    {
        CPP2_UFCS(push_back)(v, 0);
    }
    return v; 
}

#line 23 "pure2-verify-model-vector.cpp2"
auto names(std::vector<std::string>& v, cpp2::impl::in<std::string> name) -> void

#line 26 "pure2-verify-model-vector.cpp2"
{
    CPP2_UFCS(push_back)(v, name);
}

#line 30 "pure2-verify-model-vector.cpp2"
auto main() -> int{
    std::vector<cpp2::i32> v {}; 
    add(v, 5);
    std::cout << CPP2_UFCS(size)(cpp2::move(v)) << " " << CPP2_UFCS(size)(zeros(3)) << "\n";
}

