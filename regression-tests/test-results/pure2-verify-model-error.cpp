

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-model-error.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto dangling(cpp2::impl::in<std::string> s) -> bool;

#line 8 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto result(cpp2::impl::in<std::string_view> v) -> std::string_view;

#line 12 "pure2-verify-model-error.cpp2"
auto change(cpp2::impl::in<std::string_view> v, std::string& s) -> void;

#line 16 "pure2-verify-model-error.cpp2"
auto aliased(std::string& s) -> void;

#line 22 "pure2-verify-model-error.cpp2"
auto ghosted(std::string& s) -> void;

#line 29 "pure2-verify-model-error.cpp2"
auto element(std::vector<cpp2::i32>& v) -> void;

#line 35 "pure2-verify-model-error.cpp2"
auto members(cpp2::impl::in<std::string> s) -> void;

#line 41 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto nul() -> bool;

#line 45 "pure2-verify-model-error.cpp2"
auto views(cpp2::impl::in<std::vector<std::string_view>> v) -> void;

#line 49 "pure2-verify-model-error.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto dangling(cpp2::impl::in<std::string> s) -> bool

#line 3 "pure2-verify-model-error.cpp2"
{
    std::string_view v {s}; 
    return CPP2_UFCS(empty)(cpp2::move(v)); 
}

#line 8 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto result(cpp2::impl::in<std::string_view> v) -> std::string_view { 

return v;  }

#line 12 "pure2-verify-model-error.cpp2"
auto change(cpp2::impl::in<std::string_view> v, std::string& s) -> void

{}

#line 16 "pure2-verify-model-error.cpp2"
auto aliased(std::string& s) -> void

{
    change(s, s);
}

#line 22 "pure2-verify-model-error.cpp2"
auto ghosted(std::string& s) -> void

{

#line 27 "pure2-verify-model-error.cpp2"
}

#line 29 "pure2-verify-model-error.cpp2"
auto element(std::vector<cpp2::i32>& v) -> void

{
    if (cpp2::proof.is_active() && !(!(CPP2_UFCS(empty)(v))) ) { cpp2::proof.report_violation(""); }
#line 32 "pure2-verify-model-error.cpp2"
    CPP2_ASSERT_IN_BOUNDS_LITERAL((v), 0) = 1;
}

#line 35 "pure2-verify-model-error.cpp2"
auto members(cpp2::impl::in<std::string> s) -> void

{
    auto a {CPP2_UFCS(data)(s)}; 
}

#line 41 "pure2-verify-model-error.cpp2"
[[nodiscard]] auto nul() -> bool { 

return std::string("a\0b") == "a";  }

#line 45 "pure2-verify-model-error.cpp2"
auto views(cpp2::impl::in<std::vector<std::string_view>> v) -> void

{}

#line 49 "pure2-verify-model-error.cpp2"
auto main() -> int{}

