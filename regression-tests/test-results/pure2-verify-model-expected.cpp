
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-expected.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-expected.cpp2"
[[nodiscard]] constexpr auto checked_div(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> std::expected<cpp2::u32,std::string>;
using use_ret = cpp2::u32;


#line 10 "pure2-verify-model-expected.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> use_ret;

#line 24 "pure2-verify-model-expected.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-expected.cpp2"
[[nodiscard]] constexpr auto checked_div(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> std::expected<cpp2::u32,std::string>

#line 3 "pure2-verify-model-expected.cpp2"
{
    if (b == 0u) {
        return std::unexpected(std::string("division by zero")); 
    }
    return a / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b); 
}

#line 10 "pure2-verify-model-expected.cpp2"
[[nodiscard]] auto use(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> use_ret

{
    cpp2::u32 r {0};
#line 13 "pure2-verify-model-expected.cpp2"
    std::expected<cpp2::u32,std::string> q {checked_div(a, b)}; 
    if (CPP2_UFCS(has_value)(q)) {
        r = CPP2_UFCS(value)(cpp2::move(q));
    }
    else {
        std::string e {CPP2_UFCS(error)(cpp2::move(q))}; 
        r = 0u;
    }
    return r; 
}

#line 24 "pure2-verify-model-expected.cpp2"
auto main() -> int { std::cout << use(7u, 2u) << " " << use(7u, 0u) << "\n";  }

