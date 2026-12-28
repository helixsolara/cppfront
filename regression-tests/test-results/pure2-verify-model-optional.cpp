
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-optional.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-optional.cpp2"
[[nodiscard]] constexpr auto hex(cpp2::impl::in<char> c) -> std::optional<cpp2::u32>;
using use_ret = cpp2::u32;


#line 10 "pure2-verify-model-optional.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<char> c) -> use_ret;

#line 20 "pure2-verify-model-optional.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-optional.cpp2"
[[nodiscard]] constexpr auto hex(cpp2::impl::in<char> c) -> std::optional<cpp2::u32>

#line 3 "pure2-verify-model-optional.cpp2"
{
    if ([_0 = '0', _1 = c, _2 = '9']{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) {
        return c - '0'; 
    }
    return std::nullopt; 
}

#line 10 "pure2-verify-model-optional.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<char> c) -> use_ret

{
    cpp2::u32 r {0};
#line 13 "pure2-verify-model-optional.cpp2"
    std::optional<cpp2::u32> h {hex(c)}; 
    if (CPP2_UFCS(has_value)(h)) {
        r = CPP2_UFCS(value)(cpp2::move(h));
    }
    return r; 
}

#line 20 "pure2-verify-model-optional.cpp2"
auto main() -> int { std::cout << use('7') << " " << use('z') << "\n";  }

