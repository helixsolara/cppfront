
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-invariant-broken.cpp2"
class cursor;
#line 2 "pure2-verify-invariant-broken.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-invariant-broken.cpp2"
class cursor {
#line 2 "pure2-verify-invariant-broken.cpp2"
    private: cpp2::i32 size {3}; 
    private: cpp2::i32 at {0}; 

#line 7 "pure2-verify-invariant-broken.cpp2"
    public: auto overrun() & -> void;

#line 13 "pure2-verify-invariant-broken.cpp2"
    public: auto bad_start() & -> void;

#line 20 "pure2-verify-invariant-broken.cpp2"
    public: auto helper() & -> void;
    public: cursor() = default;
    public: cursor(cursor const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(cursor const&) -> void = delete;


#line 23 "pure2-verify-invariant-broken.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-invariant-broken.cpp2"

#line 7 "pure2-verify-invariant-broken.cpp2"
    auto cursor::overrun() & -> void

    {
        at = size + 1;
    }

#line 13 "pure2-verify-invariant-broken.cpp2"
    auto cursor::bad_start() & -> void

    {
        at = -1;
        helper();
    }

#line 20 "pure2-verify-invariant-broken.cpp2"
    auto cursor::helper() & -> void

    {}

#line 25 "pure2-verify-invariant-broken.cpp2"
auto main() -> int{}

