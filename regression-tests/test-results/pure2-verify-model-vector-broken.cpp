
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-vector-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-vector-broken.cpp2"
[[nodiscard]] auto past(cpp2::impl::in<std::vector<cpp2::i32>> v) -> cpp2::i32;

#line 5 "pure2-verify-model-vector-broken.cpp2"
auto add(std::vector<cpp2::i32>& v, cpp2::impl::in<cpp2::i32> x) -> void;

#line 12 "pure2-verify-model-vector-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-vector-broken.cpp2"
[[nodiscard]] auto past(cpp2::impl::in<std::vector<cpp2::i32>> v) -> cpp2::i32 { 

#line 3 "pure2-verify-model-vector-broken.cpp2"
return CPP2_ASSERT_IN_BOUNDS((v), CPP2_UFCS(size)(v));  }

#line 5 "pure2-verify-model-vector-broken.cpp2"
auto add(std::vector<cpp2::i32>& v, cpp2::impl::in<cpp2::i32> x) -> void

#line 8 "pure2-verify-model-vector-broken.cpp2"
{
    CPP2_UFCS(push_back)(v, x);
}

#line 12 "pure2-verify-model-vector-broken.cpp2"
auto main() -> int{}

