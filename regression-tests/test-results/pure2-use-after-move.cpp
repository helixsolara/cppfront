

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-use-after-move.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-use-after-move.cpp2"
//  After a 'move', each of these gives the name a value again, or moves it
//  on only some paths, and so stays valid

#line 4 "pure2-use-after-move.cpp2"
auto take(std::string&& s) -> void;
auto look(cpp2::impl::in<std::string> s) -> void;
[[nodiscard]] auto back(std::string&& s) -> std::string;
auto fill(cpp2::impl::out<std::string> s) -> void;

auto assigned() -> void;

#line 17 "pure2-use-after-move.cpp2"
auto assigned_from_itself() -> void;

#line 23 "pure2-use-after-move.cpp2"
auto given_to_out() -> void;

#line 30 "pure2-use-after-move.cpp2"
auto cleared() -> void;

#line 37 "pure2-use-after-move.cpp2"
auto pointed_at() -> void;

#line 45 "pure2-use-after-move.cpp2"
auto one_branch(cpp2::impl::in<bool> which) -> void;

#line 53 "pure2-use-after-move.cpp2"
auto correlated(cpp2::impl::in<bool> which) -> void;

#line 63 "pure2-use-after-move.cpp2"
auto move_then_leave() -> void;

#line 73 "pure2-use-after-move.cpp2"
auto refilled_each_time() -> void;

#line 84 "pure2-use-after-move.cpp2"
auto left_behind() -> void;

#line 94 "pure2-use-after-move.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-use-after-move.cpp2"

#line 4 "pure2-use-after-move.cpp2"
auto take(std::string&& s) -> void{std::cout << "took " << cpp2::move(s) << "\n"; }
#line 5 "pure2-use-after-move.cpp2"
auto look(cpp2::impl::in<std::string> s) -> void{std::cout << "look " << s << "\n"; }
#line 6 "pure2-use-after-move.cpp2"
[[nodiscard]] auto back(std::string&& s) -> std::string{return cpp2::move(s) + "+"; }
#line 7 "pure2-use-after-move.cpp2"
auto fill(cpp2::impl::out<std::string> s) -> void{s.construct("filled"); }

#line 9 "pure2-use-after-move.cpp2"
auto assigned() -> void{
    std::string x {"a"}; 
    take(std::move(x));
    x = "b";
    look(x);
    take(cpp2::move(x));
}

#line 17 "pure2-use-after-move.cpp2"
auto assigned_from_itself() -> void{
    std::string x {"c"}; 
    x = back(std::move(x));
    look(cpp2::move(x));
}

#line 23 "pure2-use-after-move.cpp2"
auto given_to_out() -> void{
    std::string x {"d"}; 
    take(std::move(x));
    fill(cpp2::impl::out(&x));
    look(cpp2::move(x));
}

#line 30 "pure2-use-after-move.cpp2"
auto cleared() -> void{
    std::string x {"e"}; 
    take(std::move(x));
    CPP2_UFCS(clear)(x);
    look(cpp2::move(x));
}

#line 37 "pure2-use-after-move.cpp2"
auto pointed_at() -> void{
    std::string x {"f"}; 
    take(std::move(x));
    auto p {&x}; 
    *cpp2::impl::assert_not_null(p) = "g";
    look(cpp2::move(x));
}

#line 45 "pure2-use-after-move.cpp2"
auto one_branch(cpp2::impl::in<bool> which) -> void{
    std::string x {"h"}; 
    if (which) {
        take(std::move(x));
    }
    look(cpp2::move(x));
}

#line 53 "pure2-use-after-move.cpp2"
auto correlated(cpp2::impl::in<bool> which) -> void{
    std::string x {"i"}; 
    if (which) {
        take(std::move(x));
    }
    if (!(which)) {
        look(cpp2::move(x));
    }
}

#line 63 "pure2-use-after-move.cpp2"
auto move_then_leave() -> void{
    std::string x {"j"}; 
    for ( auto const& i : cpp2::range(0,3) ) {
        if (i == 1) {
            take(std::move(x));
            break;
        }
    }
}

#line 73 "pure2-use-after-move.cpp2"
auto refilled_each_time() -> void{
{
auto i{0};
#line 74 "pure2-use-after-move.cpp2"
    for( ; cpp2::impl::cmp_less(i,2); ++i ) {
        std::string x {"k"}; 
        take(std::move(cpp2::move(x)));
    }
}
#line 78 "pure2-use-after-move.cpp2"
    std::string y {"l"}; 
    do {
        take(std::move(y));
    } while ( false);
}

#line 84 "pure2-use-after-move.cpp2"
auto left_behind() -> void{
    std::unique_ptr<int> x {cpp2_new<int>(1)}; 
    auto y {std::move(x)}; 
    static_cast<void>(cpp2::move(y));
    static_cast<void>(decltype(x)());
    if (cpp2::unchecked_moved_from(cpp2::move(x)) == nullptr) {
        std::cout << "empty\n";
    }
}

#line 94 "pure2-use-after-move.cpp2"
auto main() -> int{
    assigned();
    assigned_from_itself();
    given_to_out();
    cleared();
    pointed_at();
    one_branch(false);
    correlated(false);
    move_then_leave();
    refilled_each_time();
    left_behind();
}

