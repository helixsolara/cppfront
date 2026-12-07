
module;
#define CPP2_INCLUDE_STD         Yes

#include "cpp2util.h"

//  Saved with CRLF line endings (.gitattributes keeps them on every
//  checkout): cppfront reads it as it reads LF, on every system.

export module crlf;

//=== Cpp2 type declarations ====================================================

#line 1 "pure2-module-crlf-line-endings.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-module-crlf-line-endings.cpp2"

#line 6 "pure2-module-crlf-line-endings.cpp2"
export [[nodiscard]] auto greeting(cpp2::impl::in<std::string> name) -> std::string;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-module-crlf-line-endings.cpp2"

#line 6 "pure2-module-crlf-line-endings.cpp2"
[[nodiscard]] auto greeting(cpp2::impl::in<std::string> name) -> std::string{
    if (CPP2_UFCS(empty)(name)) {
        return "Hello"; 
    }
    return "Hello " + name; 
}

