#include <iostream>
#include <memory>
#include <string>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-sendable-metafunction.cpp2"

#line 8 "mixed-sendable-metafunction.cpp2"
class base;

class job;
    

#line 16 "mixed-sendable-metafunction.cpp2"
class tree;

template<typename T> class box;

class empty;


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-sendable-metafunction.cpp2"

#line 6 "mixed-sendable-metafunction.cpp2"
//  @sendable: a type whose members may all cross threads

#line 8 "mixed-sendable-metafunction.cpp2"
class base {public: int id {0}; 
public: using cpp2_sendable = cpp2::send_if<decltype(id)>;
public: static auto cpp2_check_sendable() -> void;

      public: base() = default;
      public: base(base const&) = delete; /* No 'that' constructor, suppress copy */
      public: auto operator=(base const&) -> void = delete;
};
#line 9 "mixed-sendable-metafunction.cpp2"

class job: public base {

    public: std::string name {"job"}; 
    public: std::shared_ptr<int const> data {std::make_shared<int>(7)}; 
    public: using cpp2_sendable = cpp2::send_if<base,decltype(name),decltype(data)>;
public: static auto cpp2_check_sendable() -> void;

    public: job() = default;
    public: job(job const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(job const&) -> void = delete;

#line 14 "mixed-sendable-metafunction.cpp2"
};

class tree {public: std::vector<std::unique_ptr<tree>> children {}; 
public: using cpp2_sendable = cpp2::send_if<decltype(children)>;
public: static auto cpp2_check_sendable() -> void;

      public: tree() = default;
      public: tree(tree const&) = delete; /* No 'that' constructor, suppress copy */
      public: auto operator=(tree const&) -> void = delete;
};
#line 17 "mixed-sendable-metafunction.cpp2"

template<typename T> class box {public: T value {}; 
public: using cpp2_sendable = cpp2::send_if<decltype(value)>;
public: static auto cpp2_check_sendable() -> void;

      public: box() = default;
      public: box(box const&) = delete; /* No 'that' constructor, suppress copy */
      public: auto operator=(box const&) -> void = delete;
};
#line 19 "mixed-sendable-metafunction.cpp2"

class empty {
public: using cpp2_sendable = cpp2::send_if<>;
public: static auto cpp2_check_sendable() -> void;

      public: empty() = default;
      public: empty(empty const&) = delete; /* No 'that' constructor, suppress copy */
      public: auto operator=(empty const&) -> void = delete;
};
#line 21 "mixed-sendable-metafunction.cpp2"

static_assert(cpp2::is_sendable_v<base>);
static_assert(cpp2::is_sendable_v<job>);
static_assert(cpp2::is_sendable_v<tree>);
static_assert(cpp2::is_sendable_v<empty>);
static_assert(cpp2::is_sendable_v<box<int>>);
static_assert(!cpp2::is_sendable_v<box<int*>>);
static_assert(!cpp2::is_sendable_v<std::vector<box<std::string_view>>>);

auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-sendable-metafunction.cpp2"

#line 1 "mixed-sendable-metafunction.cpp2"

auto base::cpp2_check_sendable() -> void{
static_assert(cpp2::is_sendable_v<decltype(id)>, "member 'id' of a @sendable type is not sendable");
}
#line 1 "mixed-sendable-metafunction.cpp2"

auto job::cpp2_check_sendable() -> void{
static_assert(cpp2::is_sendable_v<base>, "a base of a @sendable type is not sendable");
static_assert(cpp2::is_sendable_v<decltype(name)>, "member 'name' of a @sendable type is not sendable");
static_assert(cpp2::is_sendable_v<decltype(data)>, "member 'data' of a @sendable type is not sendable");
}
#line 1 "mixed-sendable-metafunction.cpp2"

auto tree::cpp2_check_sendable() -> void{
static_assert(cpp2::is_sendable_v<decltype(children)>, "member 'children' of a @sendable type is not sendable");
}
#line 1 "mixed-sendable-metafunction.cpp2"

template <typename T> auto box<T>::cpp2_check_sendable() -> void{
static_assert(cpp2::is_sendable_v<decltype(value)>, "member 'value' of a @sendable type is not sendable");
}
#line 1 "mixed-sendable-metafunction.cpp2"

auto empty::cpp2_check_sendable() -> void{
}
#line 30 "mixed-sendable-metafunction.cpp2"
auto main() -> int{
    job j {}; 
    std::cout << "" + cpp2::to_string(j.name) + " " + cpp2::to_string(*cpp2::impl::assert_not_null(j.data)) + "\n";
}

