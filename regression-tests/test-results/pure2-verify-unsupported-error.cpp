

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-unsupported-error.cpp2"

#line 20 "pure2-verify-unsupported-error.cpp2"
class held;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-unsupported-error.cpp2"
//  What -verify can't check yet is refused, never passed over

#line 3 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto text(cpp2::impl::in<std::map<cpp2::i32,cpp2::i32>> s) -> cpp2::i32;

auto floating(cpp2::impl::in<float> x) -> void;

[[nodiscard]] auto unknown(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

auto ranged() -> void;

auto jumping() -> void;

[[nodiscard]] auto nested(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

auto flagged(cpp2::impl::in<cpp2::i32> x) -> void;

[[nodiscard]] auto twice(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;
[[nodiscard]] auto twice(cpp2::impl::in<bool> x) -> bool;

class held {
    public: auto member(cpp2::impl::in<cpp2::i32> x) const& -> void;
    public: [[nodiscard]] auto operator<=>([[maybe_unused]] held const& that) const& -> std::strong_ordering = default;
public: held([[maybe_unused]] held const& that);

public: auto operator=([[maybe_unused]] held const& that) -> held& ;
public: held([[maybe_unused]] held&& that) noexcept;
public: auto operator=([[maybe_unused]] held&& that) noexcept -> held& ;
public: explicit held();

#line 22 "pure2-verify-unsupported-error.cpp2"
};

[[nodiscard]] auto helper(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32;

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-unsupported-error.cpp2"

#line 3 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto text(cpp2::impl::in<std::map<cpp2::i32,cpp2::i32>> s) -> cpp2::i32 { return 1;  }

#line 5 "pure2-verify-unsupported-error.cpp2"
auto floating(cpp2::impl::in<float> x) -> void{}

#line 7 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto unknown(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { return helper(x);  }

#line 9 "pure2-verify-unsupported-error.cpp2"
auto ranged() -> void{for ( auto const& e : { 1, 2 } ) {static_cast<void>(e); }}

#line 11 "pure2-verify-unsupported-error.cpp2"
auto jumping() -> void{cpp2::i32 i {0}; do {++i; } while ( cpp2::impl::cmp_less(i,1)); }

#line 13 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto nested(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { return helper(x) + 1;  }

#line 15 "pure2-verify-unsupported-error.cpp2"
auto flagged(cpp2::impl::in<cpp2::i32> x) -> void{
                                               if (false && cpp2::proof.is_active() && !(cpp2::impl::cmp_greater(x,0)) ) { cpp2::proof.report_violation(""); }}

#line 17 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto twice(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { return x;  }
#line 18 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto twice(cpp2::impl::in<bool> x) -> bool { return x;  }

#line 21 "pure2-verify-unsupported-error.cpp2"
    auto held::member(cpp2::impl::in<cpp2::i32> x) const& -> void{}


    held::held([[maybe_unused]] held const& that){}

auto held::operator=([[maybe_unused]] held const& that) -> held& {
                                return *this;}
held::held([[maybe_unused]] held&& that) noexcept{}
auto held::operator=([[maybe_unused]] held&& that) noexcept -> held& {
                                return *this;}
held::held(){}
#line 24 "pure2-verify-unsupported-error.cpp2"
[[nodiscard]] auto helper(cpp2::impl::in<cpp2::i32> x) -> cpp2::i32 { return x;  }

#line 26 "pure2-verify-unsupported-error.cpp2"
auto main() -> int{}

