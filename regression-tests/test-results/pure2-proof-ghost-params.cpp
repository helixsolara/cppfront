
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-ghost-params.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-ghost-params.cpp2"
//  Ghost parameters and arguments leave no trace in the C++ but the name
#line 2 "pure2-proof-ghost-params.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;

#line 7 "pure2-proof-ghost-params.cpp2"
[[nodiscard]] auto only_cpp2_ghost() -> cpp2::i32;

[[nodiscard]] auto caller() -> cpp2::i32;

#line 17 "pure2-proof-ghost-params.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-ghost-params.cpp2"

#line 2 "pure2-proof-ghost-params.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32 { 

#line 5 "pure2-proof-ghost-params.cpp2"
return a + b;  }

#line 7 "pure2-proof-ghost-params.cpp2"
[[nodiscard]] auto only_cpp2_ghost() -> cpp2::i32 { return 7;  }

#line 9 "pure2-proof-ghost-params.cpp2"
[[nodiscard]] auto caller() -> cpp2::i32

{

    cpp2::i32 sum {add_cpp2_ghost(1, 2)}; 
    return cpp2::move(sum) + only_cpp2_ghost(); 
}

#line 17 "pure2-proof-ghost-params.cpp2"
auto main() -> int { std::cout << caller() << "\n";  }

