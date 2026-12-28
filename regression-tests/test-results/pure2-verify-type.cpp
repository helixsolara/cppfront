
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-type.cpp2"
class counter;
#line 2 "pure2-verify-type.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-type.cpp2"
class counter {
#line 2 "pure2-verify-type.cpp2"
    private: cpp2::i32 value {0}; 

    public: [[nodiscard]] constexpr auto get() const& -> cpp2::i32;

    public: auto bump() & -> void;

#line 13 "pure2-verify-type.cpp2"
    public: auto reset() & -> void;
    public: counter() = default;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;


#line 18 "pure2-verify-type.cpp2"
};

using pair_up_ret = cpp2::i32;
#line 20 "pure2-verify-type.cpp2"
[[nodiscard]] auto pair_up() -> pair_up_ret;

#line 31 "pure2-verify-type.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-type.cpp2"

#line 4 "pure2-verify-type.cpp2"
    [[nodiscard]] constexpr auto counter::get() const& -> cpp2::i32 { return value;  }

#line 6 "pure2-verify-type.cpp2"
    auto counter::bump() & -> void

#line 9 "pure2-verify-type.cpp2"
    {
        if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(value,1000)) ) { cpp2::proof.report_violation(""); }
#line 10 "pure2-verify-type.cpp2"
        ++value;
    }

#line 13 "pure2-verify-type.cpp2"
    auto counter::reset() & -> void

    {
        value = 0;
    }

#line 20 "pure2-verify-type.cpp2"
[[nodiscard]] auto pair_up() -> pair_up_ret

{
    cpp2::i32 r {0};
#line 23 "pure2-verify-type.cpp2"
    counter c {}; 
    CPP2_UFCS(reset)(c);
    CPP2_UFCS(bump)(c);
    CPP2_UFCS(bump)(c);
    r = CPP2_UFCS(get)(cpp2::move(c));
    return r; 
}

#line 31 "pure2-verify-type.cpp2"
auto main() -> int { std::cout << pair_up() << "\n";  }

