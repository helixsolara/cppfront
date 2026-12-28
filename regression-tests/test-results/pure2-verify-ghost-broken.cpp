
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-ghost-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-ghost-broken.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a) -> cpp2::i32;

#line 5 "pure2-verify-ghost-broken.cpp2"
auto wrong_ghost(cpp2::impl::in<cpp2::i32> a) -> void;

#line 13 "pure2-verify-ghost-broken.cpp2"
[[nodiscard]] auto over_limit() -> cpp2::i32;

#line 17 "pure2-verify-ghost-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-ghost-broken.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a) -> cpp2::i32 { 

#line 3 "pure2-verify-ghost-broken.cpp2"
return a;  }

#line 5 "pure2-verify-ghost-broken.cpp2"
auto wrong_ghost(cpp2::impl::in<cpp2::i32> a) -> void

{

#line 11 "pure2-verify-ghost-broken.cpp2"
}

#line 13 "pure2-verify-ghost-broken.cpp2"
[[nodiscard]] auto over_limit() -> cpp2::i32 { 

return add_cpp2_ghost(5);  }

#line 17 "pure2-verify-ghost-broken.cpp2"
auto main() -> int{}

