
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-view.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto short_of(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool;
using ends_ret = bool;


#line 6 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto ends(cpp2::impl::in<std::string_view> text) -> ends_ret;

#line 14 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto word_at(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool;

#line 22 "pure2-verify-model-view.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto short_of(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool { 
  if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less_eq(at,CPP2_UFCS(size)(text))) ) { cpp2::proof.report_violation(""); }

#line 4 "pure2-verify-model-view.cpp2"
return cpp2::impl::cmp_greater(at + 4u,CPP2_UFCS(size)(text));  }

#line 6 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto ends(cpp2::impl::in<std::string_view> text) -> ends_ret

#line 9 "pure2-verify-model-view.cpp2"
{
    bool r {false};
    if (cpp2::proof.is_active() && !(!(CPP2_UFCS(empty)(text))) ) { cpp2::proof.report_violation(""); }
#line 10 "pure2-verify-model-view.cpp2"
    r = CPP2_ASSERT_IN_BOUNDS_LITERAL((text), 0) == CPP2_ASSERT_IN_BOUNDS((text), CPP2_UFCS(size)(text) - 1u);
    return r; 
}

#line 14 "pure2-verify-model-view.cpp2"
[[nodiscard]] auto word_at(cpp2::impl::in<std::string_view> text, cpp2::impl::in<std::size_t> at) -> bool

#line 17 "pure2-verify-model-view.cpp2"
{
    if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(at,CPP2_UFCS(size)(text))) ) { cpp2::proof.report_violation(""); }
#line 18 "pure2-verify-model-view.cpp2"
    std::string_view word {CPP2_UFCS(substr)(text, at, 4u)}; 
    return cpp2::move(word) == "true"; 
}

#line 22 "pure2-verify-model-view.cpp2"
auto main() -> int { std::cout << short_of("abc", 0) << " " << ends("aba") << " " << word_at("is true", 3) << "\n";  }

