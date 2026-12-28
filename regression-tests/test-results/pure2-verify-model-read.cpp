
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-read.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-read.cpp2"
//  Four hexadecimal digits, read as Ena's JSON reader reads them
#line 2 "pure2-verify-model-read.cpp2"
[[nodiscard]] constexpr auto digit(cpp2::impl::in<char> c) -> std::optional<cpp2::u32>;

#line 24 "pure2-verify-model-read.cpp2"
[[nodiscard]] auto read_hex4(cpp2::impl::in<std::string_view> text, std::size_t& at) -> std::optional<cpp2::u32>;

#line 46 "pure2-verify-model-read.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-read.cpp2"

#line 2 "pure2-verify-model-read.cpp2"
[[nodiscard]] constexpr auto digit(cpp2::impl::in<char> c) -> std::optional<cpp2::u32>

{
    if ([_0 = '0', _1 = c, _2 = '9']{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) {
        return c - '0'; 
    }
    if ([_0 = 'a', _1 = c, _2 = 'f']{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) {
        return c - 'a' + 10; 
    }
    return std::nullopt; 
}

#line 24 "pure2-verify-model-read.cpp2"
[[nodiscard]] auto read_hex4(cpp2::impl::in<std::string_view> text, std::size_t& at) -> std::optional<cpp2::u32>

#line 27 "pure2-verify-model-read.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(at,CPP2_UFCS(size)(text))) ) { cpp2::proof.report_violation(""); }
#line 28 "pure2-verify-model-read.cpp2"
    if (cpp2::impl::cmp_greater(at + 4u,CPP2_UFCS(size)(text))) {
        return std::nullopt; 
    }
    cpp2::u32 code {0}; 
    cpp2::u32 i {0}; 
    for( ; cpp2::impl::cmp_less(i,4u); ++i ) 

    {
        std::optional<cpp2::u32> d {digit(CPP2_ASSERT_IN_BOUNDS((text), at))}; 
        if (!(CPP2_UFCS(has_value)(d))) {
            return std::nullopt; 
        }
        code = code * 16u + CPP2_UFCS(value)(cpp2::move(d));
        ++at;
    }
    return code; 
}

#line 46 "pure2-verify-model-read.cpp2"
auto main() -> int{
    std::size_t at {0}; 
    std::optional<cpp2::u32> r {read_hex4("01afz", at)}; 
    std::cout << CPP2_UFCS(value)(cpp2::move(r)) << " " << cpp2::move(at) << "\n";
}

