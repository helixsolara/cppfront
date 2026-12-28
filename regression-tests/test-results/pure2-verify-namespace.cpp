
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-namespace.cpp2"

#line 3 "pure2-verify-namespace.cpp2"
namespace app
 {

#line 7 "pure2-verify-namespace.cpp2"
    class box;
        

#line 17 "pure2-verify-namespace.cpp2"
    class checker;
        

#line 41 "pure2-verify-namespace.cpp2"
}


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-namespace.cpp2"
//  Names in a namespace, members taken on trust, a double carried along,
//  and a call's result converted to what is returned
#line 3 "pure2-verify-namespace.cpp2"
namespace app
 {
    cpp2::i32 inline constexpr limit{ 10 };

    class box {
        private: double value {0.0}; 
        private: cpp2::i32 count {0}; 

        public: explicit box();
        public: box(box const& that);
#line 12 "pure2-verify-namespace.cpp2"
        public: auto operator=(box const& that) -> box& ;
#line 12 "pure2-verify-namespace.cpp2"
        public: box(box&& that) noexcept;
#line 12 "pure2-verify-namespace.cpp2"
        public: auto operator=(box&& that) noexcept -> box& ;

        public: auto fill(cpp2::impl::in<double> x) & -> void;
    };

    class checker {
        private: cpp2::i32 at {0}; 

#line 22 "pure2-verify-namespace.cpp2"
        public: [[nodiscard]] auto why() const& -> std::unexpected<std::string>;

        public: [[nodiscard]] auto next() & -> std::expected<cpp2::i32,std::string>;
        public: checker() = default;
        public: checker(checker const&) = delete; /* No 'that' constructor, suppress copy */
        public: auto operator=(checker const&) -> void = delete;


#line 33 "pure2-verify-namespace.cpp2"
    };

using make_ret = box;
#line 35 "pure2-verify-namespace.cpp2"
    [[nodiscard]] auto make() -> make_ret;

#line 41 "pure2-verify-namespace.cpp2"
}

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-namespace.cpp2"

#line 3 "pure2-verify-namespace.cpp2"
namespace app
 {

#line 11 "pure2-verify-namespace.cpp2"
        box::box(){}
#line 12 "pure2-verify-namespace.cpp2"
        box::box(box const& that)
                                        : value{ that.value }
                                        , count{ that.count }{}
#line 12 "pure2-verify-namespace.cpp2"
        auto box::operator=(box const& that) -> box& {
                                        value = that.value;
                                        count = that.count;
                                        return *this; }
#line 12 "pure2-verify-namespace.cpp2"
        box::box(box&& that) noexcept
                                        : value{ std::move(that).value }
                                        , count{ std::move(that).count }{}
#line 12 "pure2-verify-namespace.cpp2"
        auto box::operator=(box&& that) noexcept -> box& {
                                        value = std::move(that).value;
                                        count = std::move(that).count;
                                        return *this; }

#line 14 "pure2-verify-namespace.cpp2"
        auto box::fill(cpp2::impl::in<double> x) & -> void{value = x; ++count; }

#line 22 "pure2-verify-namespace.cpp2"
        [[nodiscard]] auto checker::why() const& -> std::unexpected<std::string> { return std::unexpected(std::string("full"));  }

#line 24 "pure2-verify-namespace.cpp2"
        [[nodiscard]] auto checker::next() & -> std::expected<cpp2::i32,std::string>

        {
            if (at == limit) {
                return why(); 
            }
            ++at;
            return at; 
        }

#line 35 "pure2-verify-namespace.cpp2"
    [[nodiscard]] auto make() -> make_ret

    {
        box b {};
#line 38 "pure2-verify-namespace.cpp2"
        CPP2_UFCS(fill)(b, 0.0);
        return b; 
    }
}

#line 43 "pure2-verify-namespace.cpp2"
auto main() -> int{
    app::checker c {}; 
    std::cout << CPP2_UFCS(value)(CPP2_UFCS(next)(c)) << "\n";
    static_cast<void>(cpp2::move(c));
}

