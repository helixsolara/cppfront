
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-invariant.cpp2"
class cursor;
#line 2 "pure2-verify-invariant.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-invariant.cpp2"
class cursor {
#line 2 "pure2-verify-invariant.cpp2"
    private: cpp2::i32 size {0}; 
    private: cpp2::i32 at {0}; 

    public: explicit cursor(cpp2::impl::in<cpp2::i32> n);
#line 5 "pure2-verify-invariant.cpp2"
    public: auto operator=(cpp2::impl::in<cpp2::i32> n) -> cursor& ;

#line 15 "pure2-verify-invariant.cpp2"
    public: [[nodiscard]] constexpr auto done() const& -> bool;

    public: auto step() & -> void;

#line 25 "pure2-verify-invariant.cpp2"
    public: auto rest() & -> void;

#line 36 "pure2-verify-invariant.cpp2"
    public: auto step_once() & -> void;
    public: cursor(cursor const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(cursor const&) -> void = delete;


#line 42 "pure2-verify-invariant.cpp2"
};

[[nodiscard]] auto run() -> bool;

#line 53 "pure2-verify-invariant.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-invariant.cpp2"

#line 5 "pure2-verify-invariant.cpp2"
    cursor::cursor(cpp2::impl::in<cpp2::i32> n)
        : size{ n }
        , at{ 0 }

#line 8 "pure2-verify-invariant.cpp2"
    {
        if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }

#line 11 "pure2-verify-invariant.cpp2"
    }
#line 5 "pure2-verify-invariant.cpp2"
    auto cursor::operator=(cpp2::impl::in<cpp2::i32> n) -> cursor& 

#line 8 "pure2-verify-invariant.cpp2"
    {
        size = n;
        at = 0;
        if (cpp2::proof.is_active() && !([_0 = 0, _1 = n, _2 = 1000]{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) ) { cpp2::proof.report_violation(""); }
        return *this;

#line 11 "pure2-verify-invariant.cpp2"
    }

#line 15 "pure2-verify-invariant.cpp2"
    [[nodiscard]] constexpr auto cursor::done() const& -> bool { return at == size;  }

#line 17 "pure2-verify-invariant.cpp2"
    auto cursor::step() & -> void

    {
        if (cpp2::impl::cmp_less(at,size)) {
            ++at;
        }
    }

#line 25 "pure2-verify-invariant.cpp2"
    auto cursor::rest() & -> void

    {
        while( !(done()) ) 

#line 31 "pure2-verify-invariant.cpp2"
        {
            step_once();
        }
    }

#line 36 "pure2-verify-invariant.cpp2"
    auto cursor::step_once() & -> void

#line 39 "pure2-verify-invariant.cpp2"
    {
        if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(at,size)) ) { cpp2::proof.report_violation(""); }
#line 40 "pure2-verify-invariant.cpp2"
        ++at;
    }

#line 44 "pure2-verify-invariant.cpp2"
[[nodiscard]] auto run() -> bool

{
    cursor c {cursor(3)}; 
    CPP2_UFCS(step)(c);
    CPP2_UFCS(rest)(c);
    return CPP2_UFCS(done)(cpp2::move(c)); 
}

#line 53 "pure2-verify-invariant.cpp2"
auto main() -> int { std::cout << run() << "\n";  }

