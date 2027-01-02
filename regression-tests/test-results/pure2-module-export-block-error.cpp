
module;

#include "cpp2util.h"

export module export_block;

//=== Cpp2 type declarations ====================================================

#line 1 "pure2-module-export-block-error.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-module-export-block-error.cpp2"

#line 3 "pure2-module-export-block-error.cpp2"
[[nodiscard]] auto f() -> int;

export {
    g: () -> int = 2;
}


//=== Cpp2 function definitions =================================================

#line 1 "pure2-module-export-block-error.cpp2"

#line 3 "pure2-module-export-block-error.cpp2"
[[nodiscard]] auto f() -> int { return 1;  }

