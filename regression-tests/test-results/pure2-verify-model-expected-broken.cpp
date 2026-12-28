
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-expected-broken.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-expected-broken.cpp2"
[[nodiscard]] auto error_of_a_value(cpp2::impl::in<std::expected<cpp2::u32,std::string>> q) -> std::string;

#line 6 "pure2-verify-model-expected-broken.cpp2"
[[nodiscard]] auto unchecked(cpp2::impl::in<std::expected<cpp2::u32,std::string>> q) -> cpp2::u32;

#line 10 "pure2-verify-model-expected-broken.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-expected-broken.cpp2"
[[nodiscard]] auto error_of_a_value(cpp2::impl::in<std::expected<cpp2::u32,std::string>> q) -> std::string { 
  if (cpp2::proof.is_active() && !(CPP2_UFCS(has_value)(q)) ) { cpp2::proof.report_violation(""); }

#line 4 "pure2-verify-model-expected-broken.cpp2"
return CPP2_UFCS(error)(q);  }

#line 6 "pure2-verify-model-expected-broken.cpp2"
[[nodiscard]] auto unchecked(cpp2::impl::in<std::expected<cpp2::u32,std::string>> q) -> cpp2::u32 { 

return CPP2_UFCS(value)(q);  }

#line 10 "pure2-verify-model-expected-broken.cpp2"
auto main() -> int{}

