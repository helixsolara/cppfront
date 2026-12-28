
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-namespace-broken.cpp2"
namespace app
#line 2 "pure2-verify-namespace-broken.cpp2"
 {

#line 5 "pure2-verify-namespace-broken.cpp2"
    class checker;
        

#line 16 "pure2-verify-namespace-broken.cpp2"
}


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-namespace-broken.cpp2"
namespace app
#line 2 "pure2-verify-namespace-broken.cpp2"
 {
    cpp2::i32 inline constexpr limit{ 10 };

    class checker {
        private: cpp2::i32 at {0}; 

#line 10 "pure2-verify-namespace-broken.cpp2"
        public: auto next() & -> void;
        public: checker() = default;
        public: checker(checker const&) = delete; /* No 'that' constructor, suppress copy */
        public: auto operator=(checker const&) -> void = delete;


#line 15 "pure2-verify-namespace-broken.cpp2"
    };
}

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-namespace-broken.cpp2"
namespace app
#line 2 "pure2-verify-namespace-broken.cpp2"
 {

#line 10 "pure2-verify-namespace-broken.cpp2"
        auto checker::next() & -> void

        {
            ++at;
        }

}

#line 18 "pure2-verify-namespace-broken.cpp2"
auto main() -> int{}

