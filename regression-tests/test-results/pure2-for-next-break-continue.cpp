
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-for-next-break-continue.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-for-next-break-continue.cpp2"
//  A 'for' loop's 'next' clause runs after each iteration, including one
//  that 'continue's, and not after one that 'break's

#line 4 "pure2-for-next-break-continue.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-for-next-break-continue.cpp2"

#line 4 "pure2-for-next-break-continue.cpp2"
auto main() -> int{
    std::array items {1, 2, 3, 4}; 

    std::cout << "continue:";
    auto n {0}; 
    for ( auto const& item : items )  { bool cpp2_broke_1 = true; do {
        if (item == 2) {
            continue;
        }
        std::cout << " " + cpp2::to_string(item) + "";
    } while ((cpp2_broke_1 = false, false)); if (cpp2_broke_1) { break; } ++n; }
    std::cout << ", next ran " + cpp2::to_string(n) + "\n";

    std::cout << "break:";
    n = 0;
    for ( auto const& item : items )  { bool cpp2_broke_1 = true; do {
        if (item == 3) {
            break;
        }
        std::cout << " " + cpp2::to_string(item) + "";
    } while ((cpp2_broke_1 = false, false)); if (cpp2_broke_1) { break; } ++n; }
    std::cout << ", next ran " + cpp2::to_string(n) + "\n";

    std::cout << "continue outer:";
    n = 0;
    for ( auto const& item : items )  { bool cpp2_broke_1 = true; do {{
#line 30 "pure2-for-next-break-continue.cpp2"
        for ( auto const& inner : items ) {
            if (inner == 2) {
                goto CONTINUE_outer;
            }
            std::cout << " " + cpp2::to_string(item) + cpp2::to_string(inner) + "";
        }
    } CPP2_CONTINUE_BREAK(outer) }
#line 29 "pure2-for-next-break-continue.cpp2"
     while ((cpp2_broke_1 = false, false)); if (cpp2_broke_1) { break; } ++n; }

#line 37 "pure2-for-next-break-continue.cpp2"
    std::cout << ", next ran " + cpp2::to_string(n) + "\n";

    std::cout << "break outer:";
    n = 0;
    for ( auto const& item : items )  { bool cpp2_broke_1 = true; do {{
#line 42 "pure2-for-next-break-continue.cpp2"
        for ( auto const& inner : items ) {
            if (item == 3) {
                goto BREAK_stop;
            }
            if (inner == 2) {
                break;
            }
            std::cout << " " + cpp2::to_string(item) + cpp2::to_string(inner) + "";
        }
    } CPP2_CONTINUE_BREAK(stop) }
#line 41 "pure2-for-next-break-continue.cpp2"
     while ((cpp2_broke_1 = false, false)); if (cpp2_broke_1) { break; } ++n; }

#line 52 "pure2-for-next-break-continue.cpp2"
    std::cout << ", next ran " + cpp2::to_string(cpp2::move(n)) + "\n";
}

