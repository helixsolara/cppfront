
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-view-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto short_of(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool;

#line 5 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto first(cpp2::impl::in<std::string_view> text) -> char;

#line 9 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto word_at(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool;

#line 15 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto last(cpp2::impl::in<std::string_view> text) -> std::size_t;

#line 19 "pure2-verify-model-view-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto short_of(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool { 

#line 3 "pure2-verify-model-view-broken.cpp2"
return cpp2::impl::cmp_greater(at + 4u,CPP2_UFCS(size)(text));  }

#line 5 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto first(cpp2::impl::in<std::string_view> text) -> char { 

return CPP2_ASSERT_IN_BOUNDS_LITERAL((text), 0);  }

#line 9 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto word_at(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool

{
    return CPP2_UFCS(substr)(text, at, 4u) == "true"; 
}

#line 15 "pure2-verify-model-view-broken.cpp2"
[[nodiscard]] auto last(cpp2::impl::in<std::string_view> text) -> std::size_t { 

return CPP2_UFCS(size)(text) - 1u;  }

#line 19 "pure2-verify-model-view-broken.cpp2"
auto main() -> int{}

