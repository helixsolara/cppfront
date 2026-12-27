
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-reflect-contracts.cpp2"
class checks;
#line 2 "pure2-reflect-contracts.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-reflect-contracts.cpp2"
class checks
#line 2 "pure2-reflect-contracts.cpp2"
 {
using clamp_index_ret = int;

#line 3 "pure2-reflect-contracts.cpp2"
    public: [[nodiscard]] static auto clamp_index(cpp2::impl::in<int> i, cpp2::impl::in<int> size) -> clamp_index_ret;

#line 15 "pure2-reflect-contracts.cpp2"
    public: [[nodiscard]] static auto count(cpp2::impl::in<int> limit) -> int;

#line 30 "pure2-reflect-contracts.cpp2"
    public: [[nodiscard]] static auto name_of(cpp2::impl::in<int> i) -> std::string;
    public: checks() = default;
    public: checks(checks const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(checks const&) -> void = delete;


#line 36 "pure2-reflect-contracts.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-reflect-contracts.cpp2"

#line 3 "pure2-reflect-contracts.cpp2"
    [[nodiscard]] auto checks::clamp_index(cpp2::impl::in<int> i, cpp2::impl::in<int> size) -> clamp_index_ret

#line 7 "pure2-reflect-contracts.cpp2"
    {
        cpp2::finally_presuccess cpp2_finally_presuccess;
        int r {0};
        if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater(size,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("size must be positive")); }
        if (cpp2::bounds_safety.is_active() && !(cpp2::impl::cmp_greater_eq(i,0)) ) { cpp2::bounds_safety.report_violation(""); }
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less(r,size)) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 8 "pure2-reflect-contracts.cpp2"
        if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less(i,100)) ) { cpp2::cpp2_default.report_violation(""); }
        r = i;
        if (cpp2::impl::cmp_greater_eq(r,size)) {
            r = size - 1;
        }cpp2_finally_presuccess.run(); return r; 
    }

#line 15 "pure2-reflect-contracts.cpp2"
    [[nodiscard]] auto checks::count(cpp2::impl::in<int> limit) -> int{
        auto total {0}; 
        auto i {0}; 
        for( ; cpp2::impl::cmp_less(i,limit); i += 1 ) {{
#line 19 "pure2-reflect-contracts.cpp2"
            if (i == 2) {
                continue;
            }
            if (i == 5) {
                goto BREAK_outer;
            }
            total += i;
        } CPP2_CONTINUE_BREAK(outer) }
#line 27 "pure2-reflect-contracts.cpp2"
        return total; 
    }

#line 30 "pure2-reflect-contracts.cpp2"
    [[nodiscard]] auto checks::name_of(cpp2::impl::in<int> i) -> std::string{
        return [&] () -> std::string { auto&& _expr = i;
            if (cpp2::impl::is(_expr, 0)) { if constexpr( requires{"zero";} ) if constexpr( std::is_convertible_v<CPP2_TYPEOF(("zero")),std::string> ) return "zero"; else return std::string{}; else return std::string{}; }
            else return "many"; }
        (); 
    }

#line 38 "pure2-reflect-contracts.cpp2"
auto main() -> int
{
    checks c {}; 
    std::cout << "" + cpp2::to_string(CPP2_UFCS(clamp_index)(c, 7, 3)) + " " + cpp2::to_string(CPP2_UFCS(count)(c, 10)) + " " + cpp2::to_string(CPP2_UFCS(name_of)(c, 0)) + "\n";
}

