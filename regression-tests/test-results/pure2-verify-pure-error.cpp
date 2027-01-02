

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-pure-error.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto looping(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 8 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto changing(cpp2::i32& x) -> cpp2::i32;

#line 12 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto recursing(cpp2::impl::in<cpp2::i32> x) -> bool;

#line 16 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto pathless(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

#line 24 "pure2-verify-pure-error.cpp2"
auto use(cpp2::impl::in<cpp2::i32> x) -> void;

#line 28 "pure2-verify-pure-error.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto looping(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32

#line 3 "pure2-verify-pure-error.cpp2"
{
    while( cpp2::impl::cmp_greater(x,0) ) {}
    return x; 
}

#line 8 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto changing(cpp2::i32& x) -> cpp2::i32 { 

return x;  }

#line 12 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto recursing(cpp2::impl::in<cpp2::i32> x) -> bool { 
   cpp2::finally_presuccess cpp2_finally_presuccess;
   cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(recursing(x)) ) { cpp2::cpp2_default.report_violation(""); }} );

#line 14 "pure2-verify-pure-error.cpp2"
return true;  }

#line 16 "pure2-verify-pure-error.cpp2"
[[nodiscard]] constexpr auto pathless(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32

{
    if (cpp2::impl::cmp_greater(x,0)) {
        return x; 
    }
}

#line 24 "pure2-verify-pure-error.cpp2"
auto use(cpp2::impl::in<cpp2::i32> x) -> void

{}

#line 28 "pure2-verify-pure-error.cpp2"
auto main() -> int{}

