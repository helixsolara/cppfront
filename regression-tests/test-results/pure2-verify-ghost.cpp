
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-ghost.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto note_cpp2_ghost() -> cpp2::i32;

#line 3 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32;

#line 8 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto caller() -> cpp2::i32;

#line 20 "pure2-verify-ghost.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto note_cpp2_ghost() -> cpp2::i32 { return 0;  }

#line 3 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto add_cpp2_ghost(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> cpp2::i32 { 

#line 6 "pure2-verify-ghost.cpp2"
return a + b;  }

#line 8 "pure2-verify-ghost.cpp2"
[[nodiscard]] auto caller() -> cpp2::i32

{

#line 16 "pure2-verify-ghost.cpp2"
    cpp2::i32 sum {add_cpp2_ghost(1, 2)}; 
    return sum; 
}

#line 20 "pure2-verify-ghost.cpp2"
auto main() -> int { std::cout << caller() << "\n";  }

