#line 4 "mixed-global-variables.cpp2"
#include <atomic>
#include <mutex>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-global-variables.cpp2"

#line 8 "mixed-global-variables.cpp2"
class fixture;
    

#line 13 "mixed-global-variables.cpp2"
class special;
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-global-variables.cpp2"
//  Globals that every thread may reach: constant, made to be shared, or
//  marked on the writer's word

#line 7 "mixed-global-variables.cpp2"
//  Its writer says that a global of it is safe
#line 8 "mixed-global-variables.cpp2"
class fixture {
    public: using cpp2_unchecked_global = std::true_type;
    public: int uses {0}; 
    public: virtual ~fixture() noexcept;

    public: fixture() = default;
    public: fixture(fixture const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(fixture const&) -> void = delete;

#line 11 "mixed-global-variables.cpp2"
};

class special: public fixture {
    public: special() = default;
    public: special(special const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(special const&) -> void = delete;


#line 15 "mixed-global-variables.cpp2"
};

extern int const limit;
extern std::string_view const origin;
extern std::atomic<int> count;
extern std::mutex guard;
extern std::once_flag once;
extern fixture first;
extern special second;
extern cpp2::unchecked_shared<int> loose;
using Names = std::vector<std::string>;
extern int auto_1;

static_assert( !cpp2::impl::is_allowed_global_v<int> );
static_assert( !cpp2::impl::is_allowed_global_v<std::vector<int>> );
static_assert( !cpp2::impl::is_allowed_global_v<int*> );

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-global-variables.cpp2"


fixture::~fixture() noexcept{}
#line 17 "mixed-global-variables.cpp2"
int const limit {10}; 
std::string_view const origin {"origin"}; 
std::atomic<int> count {0}; static_assert(cpp2::impl::is_allowed_global_v<decltype(count)>, "global 'count' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
std::mutex guard {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(guard)>, "global 'guard' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
std::once_flag once {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(once)>, "global 'once' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
fixture first {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(first)>, "global 'first' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
special second {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(second)>, "global 'second' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
cpp2::unchecked_shared<int> loose {3}; static_assert(cpp2::impl::is_allowed_global_v<decltype(loose)>, "global 'loose' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 

int auto_1 {1}; 

#line 32 "mixed-global-variables.cpp2"
auto main() -> int{
    count += 1;
    loose.value += 1;
    Names names {"one"}; 
    std::cout << limit << " " << origin << " " << CPP2_UFCS(load)(count) << " " << loose.value << "\n";
    std::cout << first.uses + second.uses + CPP2_UFCS(ssize)(cpp2::move(names)) << "\n";
    static_cast<void>(&guard);
    static_cast<void>(&once);
}

