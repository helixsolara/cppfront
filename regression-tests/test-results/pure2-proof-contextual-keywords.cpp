
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-contextual-keywords.cpp2"

#line 4 "pure2-proof-contextual-keywords.cpp2"
class holder;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-contextual-keywords.cpp2"
//  The words of the proof grammar stay usable as names
#line 2 "pure2-proof-contextual-keywords.cpp2"
[[nodiscard]] auto old(cpp2::impl::in<int> x) -> int;

class holder {
    public: int ghost {1}; 
    public: int trusted {2}; 

    public: [[nodiscard]] auto invariant() const& -> int;
    public: holder(auto&& ghost_, auto&& trusted_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(ghost_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(trusted_), std::add_const_t<int>&>) ;
public: holder();

#line 9 "pure2-proof-contextual-keywords.cpp2"
};

[[nodiscard]] auto decreases(cpp2::impl::in<int> x) -> int;

[[nodiscard]] auto proof(cpp2::impl::in<int> x) -> int;

#line 21 "pure2-proof-contextual-keywords.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-contextual-keywords.cpp2"

#line 2 "pure2-proof-contextual-keywords.cpp2"
[[nodiscard]] auto old(cpp2::impl::in<int> x) -> int { return x - 1;  }

#line 8 "pure2-proof-contextual-keywords.cpp2"
    [[nodiscard]] auto holder::invariant() const& -> int { return ghost + trusted;  }

    holder::holder(auto&& ghost_, auto&& trusted_)
requires (std::is_convertible_v<CPP2_TYPEOF(ghost_), std::add_const_t<int>&> && std::is_convertible_v<CPP2_TYPEOF(trusted_), std::add_const_t<int>&>) 
                                                                                       : ghost{ CPP2_FORWARD(ghost_) }
                                                                                       , trusted{ CPP2_FORWARD(trusted_) }{}
holder::holder(){}

#line 11 "pure2-proof-contextual-keywords.cpp2"
[[nodiscard]] auto decreases(cpp2::impl::in<int> x) -> int { return x + 1;  }

#line 13 "pure2-proof-contextual-keywords.cpp2"
[[nodiscard]] auto proof(cpp2::impl::in<int> x) -> int{
    int invariant {x}; 
    auto ghost {cpp2::move(invariant)}; 
    ghost = decreases(ghost);
    auto trusted {old(cpp2::move(ghost))}; 
    return trusted; 
}

#line 21 "pure2-proof-contextual-keywords.cpp2"
auto main() -> int{
    holder h {}; 
    h.ghost = 3;
    std::cout << proof(1) << " " + cpp2::to_string(CPP2_UFCS(invariant)(h)) + " " + cpp2::to_string(h.ghost) + "\n";
}

