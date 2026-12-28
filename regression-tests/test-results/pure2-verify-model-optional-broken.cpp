
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-optional-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-optional-broken.cpp2"
[[nodiscard]] auto unchecked(cpp2::impl::in<std::optional<cpp2::u32>> o) -> cpp2::u32;
using small_ret = cpp2::u32;


#line 5 "pure2-verify-model-optional-broken.cpp2"
[[nodiscard]] auto small(cpp2::impl::in<std::optional<cpp2::u32>> o) -> small_ret;

#line 14 "pure2-verify-model-optional-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-optional-broken.cpp2"
[[nodiscard]] auto unchecked(cpp2::impl::in<std::optional<cpp2::u32>> o) -> cpp2::u32 { 

#line 3 "pure2-verify-model-optional-broken.cpp2"
return CPP2_UFCS(value)(o);  }

#line 5 "pure2-verify-model-optional-broken.cpp2"
[[nodiscard]] auto small(cpp2::impl::in<std::optional<cpp2::u32>> o) -> small_ret

{
    cpp2::u32 r {0};
#line 8 "pure2-verify-model-optional-broken.cpp2"
    if (CPP2_UFCS(has_value)(o)) {
        r = CPP2_UFCS(value)(o);
    }
    return r; 
}

#line 14 "pure2-verify-model-optional-broken.cpp2"
auto main() -> int{}

