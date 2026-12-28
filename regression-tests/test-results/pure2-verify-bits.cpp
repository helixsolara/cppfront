
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-bits.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto low(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32;

#line 5 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto high(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32;

#line 9 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto join(cpp2::impl::in<cpp2::u32> a) -> cpp2::u32;

#line 14 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto narrow(cpp2::impl::in<cpp2::u32> code) -> cpp2::u8;

#line 18 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto mixed(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> cpp2::u32;

#line 22 "pure2-verify-bits.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto low(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32 { 

#line 3 "pure2-verify-bits.cpp2"
return x & 0x0Fu;  }

#line 5 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto high(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32 { 

return x >> 4u;  }

#line 9 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto join(cpp2::impl::in<cpp2::u32> a) -> cpp2::u32 { 
   if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(a,16u)) ) { cpp2::proof.report_violation(""); }

#line 12 "pure2-verify-bits.cpp2"
return a << 4u;  }

#line 14 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto narrow(cpp2::impl::in<cpp2::u32> code) -> cpp2::u8 { 

return cpp2::unchecked_narrow<cpp2::u8>(code);  }

#line 18 "pure2-verify-bits.cpp2"
[[nodiscard]] constexpr auto mixed(cpp2::impl::in<cpp2::u32> a, cpp2::impl::in<cpp2::u32> b) -> cpp2::u32 { 

return (a | b) ^ (a & b) | ~a;  }

#line 22 "pure2-verify-bits.cpp2"
auto main() -> int { std::cout << low(0x35u) << " " << high(0x35u) << " " << join(3u) << "\n";  }

