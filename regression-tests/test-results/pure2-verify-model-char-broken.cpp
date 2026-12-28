
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-char-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-char-broken.cpp2"

using as_int_ret = cpp2::i32;
//  'char' may be signed
#line 2 "pure2-verify-model-char-broken.cpp2"
[[nodiscard]] auto as_int(cpp2::impl::in<char> c) -> as_int_ret;

#line 9 "pure2-verify-model-char-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-char-broken.cpp2"

#line 2 "pure2-verify-model-char-broken.cpp2"
[[nodiscard]] auto as_int(cpp2::impl::in<char> c) -> as_int_ret

{
    cpp2::i32 r {0};
#line 5 "pure2-verify-model-char-broken.cpp2"
    r = c;
    return r; 
}

#line 9 "pure2-verify-model-char-broken.cpp2"
auto main() -> int{}

