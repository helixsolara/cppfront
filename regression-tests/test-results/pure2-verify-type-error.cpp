

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-type-error.cpp2"
class counter;
#line 2 "pure2-verify-type-error.cpp2"
    

#line 17 "pure2-verify-type-error.cpp2"
class sealed;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-type-error.cpp2"
class counter {
#line 2 "pure2-verify-type-error.cpp2"
    public: cpp2::i32 value {0}; 

    public: auto add(cpp2::impl::in<std::vector<cpp2::i32>> amount) & -> void;

#line 8 "pure2-verify-type-error.cpp2"
    public: std::vector<cpp2::i32> items {}; 

    public: auto own() & -> void;
    public: counter() = default;
    public: counter(counter const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(counter const&) -> void = delete;


#line 15 "pure2-verify-type-error.cpp2"
};

class sealed {
    private: cpp2::i32 hidden {0}; 

    public: auto touch() const& -> void;
    public: sealed() = default;
    public: sealed(sealed const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(sealed const&) -> void = delete;


#line 23 "pure2-verify-type-error.cpp2"
};

auto peeks(cpp2::impl::in<sealed> s) -> void;

#line 29 "pure2-verify-type-error.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-type-error.cpp2"

#line 4 "pure2-verify-type-error.cpp2"
    auto counter::add(cpp2::impl::in<std::vector<cpp2::i32>> amount) & -> void

    {}

#line 10 "pure2-verify-type-error.cpp2"
    auto counter::own() & -> void

    {
        add(items);
    }

#line 20 "pure2-verify-type-error.cpp2"
    auto sealed::touch() const& -> void

    {}

#line 25 "pure2-verify-type-error.cpp2"
auto peeks(cpp2::impl::in<sealed> s) -> void

{}

#line 29 "pure2-verify-type-error.cpp2"
auto main() -> int{}

