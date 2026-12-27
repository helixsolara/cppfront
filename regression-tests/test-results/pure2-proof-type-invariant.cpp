
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-proof-type-invariant.cpp2"
class counter;
#line 2 "pure2-proof-type-invariant.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-proof-type-invariant.cpp2"
class counter {
#line 2 "pure2-proof-type-invariant.cpp2"
    private: int count {0}; 
    private: int checks {0}; 

#line 9 "pure2-proof-type-invariant.cpp2"
    public: explicit counter();

    public: explicit counter(cpp2::impl::in<int> start);
#line 11 "pure2-proof-type-invariant.cpp2"
    public: auto operator=(cpp2::impl::in<int> start) -> counter& ;

#line 15 "pure2-proof-type-invariant.cpp2"
    //  A call to it shows each check as it is made
    public: [[nodiscard]] auto counted() const& -> bool;

#line 21 "pure2-proof-type-invariant.cpp2"
    public: [[nodiscard]] auto up() & -> decltype(auto);

    //  'checks' shows the check runs before this returns
    public: [[nodiscard]] auto down() & -> int;

#line 29 "pure2-proof-type-invariant.cpp2"
    public: auto reset(cpp2::impl::out<int> previous) & -> void;

#line 34 "pure2-proof-type-invariant.cpp2"
    public: [[nodiscard]] auto value() const& -> int;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;

#line 35 "pure2-proof-type-invariant.cpp2"
};

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-proof-type-invariant.cpp2"

#line 9 "pure2-proof-type-invariant.cpp2"
    counter::counter(){
                              cpp2::finally_presuccess cpp2_finally_presuccess;
                              cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
                              cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} ); }

#line 11 "pure2-proof-type-invariant.cpp2"
    counter::counter(cpp2::impl::in<int> start)
        : count{ start }{
        cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} );

#line 13 "pure2-proof-type-invariant.cpp2"
    }
#line 11 "pure2-proof-type-invariant.cpp2"
    auto counter::operator=(cpp2::impl::in<int> start) -> counter& {
        count = start;
        checks = 0;
        cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} );
        return *this;

#line 13 "pure2-proof-type-invariant.cpp2"
    }

#line 16 "pure2-proof-type-invariant.cpp2"
    [[nodiscard]] auto counter::counted() const& -> bool{
        std::cout << "check ";
        return true; 
    }

#line 21 "pure2-proof-type-invariant.cpp2"
    [[nodiscard]] auto counter::up() & -> decltype(auto) { 
                       cpp2::finally_presuccess cpp2_finally_presuccess;
                       cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
                       cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} ); return count += 1;  }

#line 24 "pure2-proof-type-invariant.cpp2"
    [[nodiscard]] auto counter::down() & -> int{
        cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 25 "pure2-proof-type-invariant.cpp2"
        count -= 1;
        cpp2_finally_presuccess.run(); return count; 
    }

#line 29 "pure2-proof-type-invariant.cpp2"
    auto counter::reset(cpp2::impl::out<int> previous) & -> void{
        cpp2::finally_presuccess cpp2_finally_presuccess;
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(cpp2::impl::cmp_greater_eq(count,0)) ) { cpp2::cpp2_default.report_violation(CPP2_CONTRACT_MSG("count stays positive")); }} );
        cpp2_finally_presuccess.add([&]{if (cpp2::cpp2_default.is_active() && !(counted()) ) { cpp2::cpp2_default.report_violation(""); }} );
#line 30 "pure2-proof-type-invariant.cpp2"
        previous.construct(count);
        count = 0;
    }

#line 34 "pure2-proof-type-invariant.cpp2"
    [[nodiscard]] auto counter::value() const& -> int { return count;  }

#line 37 "pure2-proof-type-invariant.cpp2"
auto main() -> int{
    counter c {2}; 
    std::cout << "| made\n";
    CPP2_UFCS(up)(c);
    std::cout << "| up\n";
    static_cast<void>(CPP2_UFCS(down)(c));
    std::cout << "| down\n";
    cpp2::impl::deferred_init<int> previous; 
    CPP2_UFCS(reset)(c, cpp2::impl::out(&previous));
    std::cout << "| reset from " + cpp2::to_string(cpp2::move(previous.value())) + "\n";
    std::cout << CPP2_UFCS(value)(cpp2::move(c)) << "\n";
}

