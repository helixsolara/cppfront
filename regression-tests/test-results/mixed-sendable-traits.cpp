#include <iostream>
#include <memory>
#include <string>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-sendable-traits.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-sendable-traits.cpp2"
#line 5 "mixed-sendable-traits.cpp2"

//  What cpp2::is_sendable_v and is_shareable_v say, checked as this builds

struct plain { int n; std::string s; };

struct refused { using cpp2_sendable = std::false_type; };

template<typename T>
struct holder
{
    using cpp2_sendable = cpp2::send_if<T>;
};

struct locked_store { using cpp2_shareable = std::true_type; };

struct node { std::vector<std::unique_ptr<node>> children; };

static_assert(cpp2::is_sendable_v<int>);
static_assert(cpp2::is_sendable_v<plain>);
static_assert(cpp2::is_sendable_v<std::vector<std::string>>);
static_assert(cpp2::is_sendable_v<node>);
static_assert(cpp2::is_sendable_v<void(*)()>);

static_assert(!cpp2::is_sendable_v<int*>);
static_assert(!cpp2::is_sendable_v<int&>);
static_assert(!cpp2::is_sendable_v<std::string_view>);
static_assert(!cpp2::is_sendable_v<std::vector<int*>>);
static_assert(!cpp2::is_sendable_v<std::optional<std::function<void()>>>);
static_assert(!cpp2::is_sendable_v<refused>);
static_assert(!cpp2::is_sendable_v<std::vector<refused>>);
static_assert(cpp2::is_sendable_v<holder<int>>);
static_assert(!cpp2::is_sendable_v<holder<int*>>);

static_assert(!cpp2::is_sendable_v<std::shared_ptr<int>>);
static_assert(cpp2::is_sendable_v<std::shared_ptr<int const>>);
static_assert(cpp2::is_sendable_v<std::shared_ptr<std::atomic<int>>>);
static_assert(cpp2::is_sendable_v<std::shared_ptr<locked_store>>);
static_assert(cpp2::is_sendable_v<std::weak_ptr<locked_store>>);
static_assert(cpp2::is_sendable_v<std::shared_ptr<cpp2::unchecked_shared<int>>>);
static_assert(cpp2::is_sendable_v<cpp2::unchecked_sent<int*>>);

inline constexpr auto empty_work = [] { };
static_assert(cpp2::is_sendable_work_v<std::remove_const_t<decltype(empty_work)>>);

#line 49 "mixed-sendable-traits.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-sendable-traits.cpp2"

#line 49 "mixed-sendable-traits.cpp2"
auto main() -> int{
    auto sent {cpp2::unchecked_send(std::make_shared<int>(1))}; 
    std::cout << "sent " + cpp2::to_string(CPP2_UFCS(use_count)((*cpp2::impl::assert_not_null(cpp2::move(sent))))) + "\n";
}

