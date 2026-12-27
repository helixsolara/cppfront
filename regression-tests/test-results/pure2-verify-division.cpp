
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-division.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-division.cpp2"

using q32_ret = cpp2::i32;
//  Division and remainder truncate as C++ does, not as Dafny does

#line 3 "pure2-verify-division.cpp2"
[[nodiscard]] auto q32(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> q32_ret;
[[nodiscard]] auto q64(cpp2::impl::in<cpp2::i64> a, cpp2::impl::in<cpp2::i64> b) -> cpp2::i64;
[[nodiscard]] auto u(cpp2::impl::in<cpp2::u64> a, cpp2::impl::in<cpp2::u32> b) -> cpp2::u64;
using trunc_ret = cpp2::i32;

#line 6 "pure2-verify-division.cpp2"
[[nodiscard]] auto trunc() -> trunc_ret;
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-division.cpp2"

#line 3 "pure2-verify-division.cpp2"
[[nodiscard]] auto q32(cpp2::impl::in<cpp2::i32> a, cpp2::impl::in<cpp2::i32> b) -> q32_ret{
                                                                              cpp2::impl::deferred_init<cpp2::i32> r;
                                                                          if (cpp2::proof.is_active() && !(cpp2::impl::cmp_greater(b,0)) ) { cpp2::proof.report_violation(""); }r.construct(a / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b)); r.value() = a % CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b);
#line 4 "pure2-verify-division.cpp2"
return std::move(r.value()); }[[nodiscard]] auto q64(cpp2::impl::in<cpp2::i64> a, cpp2::impl::in<cpp2::i64> b) -> cpp2::i64 { 
                                                                               if (cpp2::proof.is_active() && !(b != 0 && b != -1) ) { cpp2::proof.report_violation(""); }return a / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b);  }
#line 5 "pure2-verify-division.cpp2"
[[nodiscard]] auto u(cpp2::impl::in<cpp2::u64> a, cpp2::impl::in<cpp2::u32> b) -> cpp2::u64 { 
                                                                  if (cpp2::proof.is_active() && !(b != 0) ) { cpp2::proof.report_violation(""); }return a / CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b) + a % CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b) - a % CPP2_ASSERT_NOT_ZERO(CPP2_TYPEOF(a),b);  }
#line 6 "pure2-verify-division.cpp2"
[[nodiscard]] auto trunc() -> trunc_ret{
                                                   cpp2::impl::deferred_init<cpp2::i32> r; cpp2::i32 x {-7}; r.construct(cpp2::move(x) / CPP2_ASSERT_NOT_ZERO_LITERAL(CPP2_TYPEOF(cpp2::move(x)),2));
#line 7 "pure2-verify-division.cpp2"
return std::move(r.value()); }auto main() -> int{std::cout << "" + cpp2::to_string(q32(7, 2)) + " " + cpp2::to_string(q64(7, 2)) + " " + cpp2::to_string(u(7, 2)) + " " + cpp2::to_string(trunc()) + "\n"; }

