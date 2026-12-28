
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-bits-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-bits-broken.cpp2"
[[nodiscard]] constexpr auto lose(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32;

#line 5 "pure2-verify-bits-broken.cpp2"
[[nodiscard]] constexpr auto small(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32;

#line 9 "pure2-verify-bits-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-bits-broken.cpp2"
[[nodiscard]] constexpr auto lose(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32 { 

#line 3 "pure2-verify-bits-broken.cpp2"
return x << 4u;  }

#line 5 "pure2-verify-bits-broken.cpp2"
[[nodiscard]] constexpr auto small(cpp2::impl::in<cpp2::u32> x) -> cpp2::u32 { 

return x & 0x0Fu;  }

#line 9 "pure2-verify-bits-broken.cpp2"
auto main() -> int{}

