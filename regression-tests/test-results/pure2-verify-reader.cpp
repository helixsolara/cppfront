
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-verify-reader.cpp2"

#line 5 "pure2-verify-reader.cpp2"
class reader;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-verify-reader.cpp2"
//  Ena's JSON reader, cut down: nothing is read out of bounds, the position
//  only moves forward, and nesting stops at a depth
#line 3 "pure2-verify-reader.cpp2"
std::size_t inline constexpr max_depth{ 128u };

class reader {
    private: std::string_view text; 
    private: std::size_t at {0}; 
    private: std::size_t depth {0}; 

    public: explicit reader(cpp2::impl::in<std::string_view> source);
#line 10 "pure2-verify-reader.cpp2"
    public: auto operator=(cpp2::impl::in<std::string_view> source) -> reader& ;

#line 18 "pure2-verify-reader.cpp2"
    public: auto skip_space() & -> void;

#line 32 "pure2-verify-reader.cpp2"
    public: [[nodiscard]] auto read_array() & -> bool;

#line 69 "pure2-verify-reader.cpp2"
    public: [[nodiscard]] auto read_value() & -> bool;
    public: reader(reader const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(reader const&) -> void = delete;


#line 89 "pure2-verify-reader.cpp2"
};

[[nodiscard]] auto parses(cpp2::impl::in<std::string_view> source) -> bool;

#line 100 "pure2-verify-reader.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-verify-reader.cpp2"

#line 10 "pure2-verify-reader.cpp2"
    reader::reader(cpp2::impl::in<std::string_view> source)
        : text{ source }

#line 12 "pure2-verify-reader.cpp2"
    {

    }
#line 10 "pure2-verify-reader.cpp2"
    auto reader::operator=(cpp2::impl::in<std::string_view> source) -> reader& 

#line 12 "pure2-verify-reader.cpp2"
    {
        text = source;
        at = 0;
        depth = 0;
        return *this;

#line 14 "pure2-verify-reader.cpp2"
    }

#line 18 "pure2-verify-reader.cpp2"
    auto reader::skip_space() & -> void

    {
        //  A loop invariant can't name a value on entry, so ghosts keep them

#line 25 "pure2-verify-reader.cpp2"
        while( cpp2::impl::cmp_less(at,CPP2_UFCS(size)(text)) && (CPP2_ASSERT_IN_BOUNDS((text), at) == ' ' || CPP2_ASSERT_IN_BOUNDS((text), at) == '\n') ) 

        {
            ++at;
        }
    }

#line 32 "pure2-verify-reader.cpp2"
    [[nodiscard]] auto reader::read_array() & -> bool

#line 36 "pure2-verify-reader.cpp2"
    {
        if (cpp2::proof.is_active() && !(cpp2::impl::cmp_less(at,CPP2_UFCS(size)(text)) && cpp2::impl::cmp_less(depth,max_depth)) ) { cpp2::proof.report_violation(""); }

#line 40 "pure2-verify-reader.cpp2"
        ++at;
        ++depth;
        while( true ) 

#line 46 "pure2-verify-reader.cpp2"
        {
            skip_space();
            if (cpp2::impl::cmp_greater_eq(at,CPP2_UFCS(size)(text))) {
                break;
            }
            if (CPP2_ASSERT_IN_BOUNDS((text), at) == ']') {
                ++at;
                --depth;
                return true; 
            }
            std::size_t before {at}; 
            bool read {read_value()}; 
            if (!(cpp2::move(read))) {
                break;
            }
            if (cpp2::impl::cmp_less_eq(at,cpp2::move(before))) {
                break;
            }
        }
        --depth;
        return false; 
    }

#line 69 "pure2-verify-reader.cpp2"
    [[nodiscard]] auto reader::read_value() & -> bool

#line 72 "pure2-verify-reader.cpp2"
    {
        skip_space();
        if (cpp2::impl::cmp_greater_eq(at,CPP2_UFCS(size)(text))) {
            return false; 
        }
        if (CPP2_ASSERT_IN_BOUNDS((text), at) == '[') {
            if (cpp2::impl::cmp_greater_eq(depth,max_depth)) {
                return false; 
            }
            return read_array(); 
        }
        if ([_0 = '0', _1 = CPP2_ASSERT_IN_BOUNDS((text), at), _2 = '9']{ return cpp2::impl::cmp_less_eq(_0,_1) && cpp2::impl::cmp_less_eq(_1,_2); }()) {
            ++at;
            return true; 
        }
        return false; 
    }

#line 91 "pure2-verify-reader.cpp2"
[[nodiscard]] auto parses(cpp2::impl::in<std::string_view> source) -> bool

{
    reader r {reader(source)}; 
    bool ok {CPP2_UFCS(read_value)(r)}; 
    static_cast<void>(cpp2::move(r));
    return ok; 
}

#line 100 "pure2-verify-reader.cpp2"
auto main() -> int { std::cout << parses("[1 [2] 3]") << " " << parses("[1") << "\n";  }

