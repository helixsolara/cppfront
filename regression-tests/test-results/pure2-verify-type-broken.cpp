
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-type-broken.cpp2"
class counter;
#line 2 "pure2-verify-type-broken.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-type-broken.cpp2"
class counter {
#line 2 "pure2-verify-type-broken.cpp2"
    private: cpp2::i32 value {0}; 

    public: [[nodiscard]] constexpr auto get() const& -> cpp2::i32;

    public: auto bump() & -> void;
    public: counter() = default;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;


#line 11 "pure2-verify-type-broken.cpp2"
};

auto forgets(counter& c) -> void;

#line 20 "pure2-verify-type-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-type-broken.cpp2"

#line 4 "pure2-verify-type-broken.cpp2"
    [[nodiscard]] constexpr auto counter::get() const& -> cpp2::i32 { return value;  }

#line 6 "pure2-verify-type-broken.cpp2"
    auto counter::bump() & -> void

    {
        ++value;
    }

#line 13 "pure2-verify-type-broken.cpp2"
auto forgets(counter& c) -> void

#line 16 "pure2-verify-type-broken.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(CPP2_UFCS(get)(c),100)) ) { cpp2::proof.report_violation(""); }
#line 17 "pure2-verify-type-broken.cpp2"
    CPP2_UFCS(bump)(c);
}

#line 20 "pure2-verify-type-broken.cpp2"
auto main() -> int{}

