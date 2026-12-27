
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-old.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-old.cpp2"
[[nodiscard]] auto append(std::vector<int>& v, cpp2::impl::in<int> x) -> decltype(auto);
using next_of_ret = int;


#line 7 "pure2-proof-old.cpp2"
[[nodiscard]] auto next_of(cpp2::impl::in<int> x) -> next_of_ret;
struct both_ret { int low; int high; };



#line 14 "pure2-proof-old.cpp2"
[[nodiscard]] auto both(cpp2::impl::in<int> x) -> both_ret;

#line 21 "pure2-proof-old.cpp2"
auto set(cpp2::impl::out<int> y, cpp2::impl::in<int> x) -> void;

#line 27 "pure2-proof-old.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-old.cpp2"
[[nodiscard]] auto append(std::vector<int>& v, cpp2::impl::in<int> x) -> decltype(auto) { 
  cpp2::finally_presuccess cpp2_finally_presuccess;
  cpp2_finally_presuccess.add([&, _1 = (CPP2_UFCS(size)(v))]{if (cpp2::cpp2_default.is_active() && !(CPP2_UFCS(size)(v) == _1 + 1) ) { cpp2::cpp2_default.report_violation(""); }} );
  cpp2_finally_presuccess.add([&, _1 = (v)]{if (cpp2::cpp2_default.is_active() && !(CPP2_UFCS(size)(v) == CPP2_UFCS(size)(_1) + 1) ) { cpp2::cpp2_default.report_violation(""); }} );
  cpp2_finally_presuccess.add([&, _1 = (x)]{if (cpp2::cpp2_default.is_active() && !(CPP2_UFCS(back)(v) == _1) ) { cpp2::cpp2_default.report_violation(""); }} );

#line 5 "pure2-proof-old.cpp2"
return CPP2_UFCS(push_back)(v, x);  }

#line 7 "pure2-proof-old.cpp2"
[[nodiscard]] auto next_of(cpp2::impl::in<int> x) -> next_of_ret

#line 10 "pure2-proof-old.cpp2"
{
    cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2::impl::deferred_init<int> r;
    cpp2_finally_presuccess.add([&, _1 = (x)]{if (cpp2::cpp2_default.is_active() && !(r.value() == _1 + 1) ) { cpp2::cpp2_default.report_violation(""); }} );
    cpp2_finally_presuccess.add([&, _1 = x]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater(r.value(),_1)) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 11 "pure2-proof-old.cpp2"
    r.construct(x + 1);
cpp2_finally_presuccess.run(); return std::move(r.value()); }

#line 14 "pure2-proof-old.cpp2"
[[nodiscard]] auto both(cpp2::impl::in<int> x) -> both_ret

{
    cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2::impl::deferred_init<int> low;
        cpp2::impl::deferred_init<int> high;
    cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_less_eq(low.value(),high.value())) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 17 "pure2-proof-old.cpp2"
    low.construct(x);
    high.construct(x + 1);
cpp2_finally_presuccess.run(); return  { std::move(low.value()), std::move(high.value()) }; }

#line 21 "pure2-proof-old.cpp2"
auto set(cpp2::impl::out<int> y, cpp2::impl::in<int> x) -> void

{
    cpp2::finally_presuccess cpp2_finally_presuccess;
    cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(y.value() == x) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 24 "pure2-proof-old.cpp2"
    y.construct(x);
}

#line 27 "pure2-proof-old.cpp2"
auto main() -> int{
    std::vector v {1, 2}; 
    append(v, 3);
    cpp2::impl::deferred_init<int> y; 
    set(cpp2::impl::out(&y), 4);
    auto b {both(1)}; 
    std::cout << CPP2_UFCS(size)(cpp2::move(v)) << " " << next_of(1) << " " << cpp2::move(y.value()) << " " << cpp2::move(b).high << "\n";
}

