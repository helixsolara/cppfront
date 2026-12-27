
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-reflect-proof.cpp2"

#line 2 "pure2-reflect-proof.cpp2"
class checks;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-reflect-proof.cpp2"
//  What a verifier reads: proof contracts, 'old', 'ghost' and 'trusted'
#line 2 "pure2-reflect-proof.cpp2"
class checks
 {
    private: int used {0}; 

#line 8 "pure2-reflect-proof.cpp2"
    public: auto add(cpp2::impl::in<int> count) & -> void;

#line 22 "pure2-reflect-proof.cpp2"
    public: [[nodiscard]] auto model(cpp2::impl::in<int> x) const& -> int;
    public: checks() = default;
    public: checks(checks const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(checks const&) -> void = delete;

#line 23 "pure2-reflect-proof.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-reflect-proof.cpp2"

#line 8 "pure2-reflect-proof.cpp2"
    auto checks::add(cpp2::impl::in<int> count) & -> void

#line 12 "pure2-reflect-proof.cpp2"
    {
        if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::proof.report_violation(""); }
#line 13 "pure2-reflect-proof.cpp2"
        auto i {0}; 
        for( ; [&]{ 
            if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less_eq(i,count)) ) { cpp2::cpp2_default.report_violation(""); } return true; }() && cpp2::impl::cmp_less(i,count); i += 1 ) 

        {
            used += 1;
        }
    }

#line 22 "pure2-reflect-proof.cpp2"
    [[nodiscard]] auto checks::model(cpp2::impl::in<int> x) const& -> int { return x;  }

#line 25 "pure2-reflect-proof.cpp2"
auto main() -> int{
    checks c {}; 
    CPP2_UFCS(add)(c, 3);
    std::cout << CPP2_UFCS(model)(cpp2::move(c), 1) << "\n";
}

