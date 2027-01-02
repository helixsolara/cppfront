#line 3 "mixed-locked-statement.cpp2"
#include <iostream>
#include <mutex>
#include <vector>


//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "mixed-locked-statement.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "mixed-locked-statement.cpp2"
//  'locked (s := x) { }' needs of x only a lock() whose result dereferences
//  to the data, and for 'wait' a wait(..., predicate) on that result
#line 6 "mixed-locked-statement.cpp2"

template<typename T, int Level = 0>
class guarded
{
public:
    using cpp2_shareable = std::true_type;

    class access
    {
    public:
        static constexpr int level = Level;

        access(T& value, std::mutex& lock) : value_{value}, held_{lock} { std::cout << "locked " << Level << "\n"; }
        access(access const&) = delete;
        ~access() { std::cout << "unlocked " << Level << "\n"; }

        T& operator*() { return value_; }

        //  Stands in for a wait: one thread, so the condition must hold
        template<typename Condition, typename Predicate>
        void wait(Condition& name, Predicate ready)
        {
            std::cout << "waits on " << name << ": " << std::boolalpha << ready(value_) << "\n";
        }

    private:
        T& value_;
        std::lock_guard<std::mutex> held_;
    };

    access lock() { return access{value_, lock_}; }

private:
    std::mutex lock_;
    T value_{};
};

struct queue
{
    std::vector<int> items;
    int taken = 0;
};

//  'locked' stays an ordinary name elsewhere
#line 50 "mixed-locked-statement.cpp2"
[[nodiscard]] auto locked(cpp2::impl::in<int> x) -> int;

extern guarded<queue,1> low;
extern guarded<int,2> high;

auto fill() -> void;

#line 63 "mixed-locked-statement.cpp2"
[[nodiscard]] auto take() -> int;

#line 73 "mixed-locked-statement.cpp2"
auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "mixed-locked-statement.cpp2"

#line 50 "mixed-locked-statement.cpp2"
[[nodiscard]] auto locked(cpp2::impl::in<int> x) -> int { return x + 1;  }

guarded<queue,1> low {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(low)>, "global 'low' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 
guarded<int,2> high {}; static_assert(cpp2::impl::is_allowed_global_v<decltype(high)>, "global 'high' can be changed by several threads at once - make it const, atomic or a type that locks (such as a 'synchronized'), or wrap it in cpp2::unchecked_shared"); 

#line 55 "mixed-locked-statement.cpp2"
auto fill() -> void
{
    { auto&& cpp2_lock_57_13 = (low).lock(); [[maybe_unused]] auto& q = *cpp2_lock_57_13; {
        CPP2_UFCS(push_back)(q.items, 1);
        CPP2_UFCS(push_back)(q.items, 2);
    } }
}

#line 63 "mixed-locked-statement.cpp2"
[[nodiscard]] auto take() -> int
{
    auto limit {2}; 
    { auto&& cpp2_lock_66_13 = (low).lock(); [[maybe_unused]] auto& q = *cpp2_lock_66_13; static_cast<void>(cpp2_lock_66_13.wait("arrived", [&](auto const&) -> bool { return CPP2_UFCS(ssize)(q.items) == cpp2::unchecked_narrow<decltype(CPP2_UFCS(ssize)(q.items))>(limit); })); {
        q.taken = CPP2_UFCS(front)(q.items);
        return q.taken; 
    } }
    return 0; 
}

#line 73 "mixed-locked-statement.cpp2"
auto main() -> int
{
    fill();
    std::cout << "took " << take() << "\n";

    { auto&& cpp2_lock_78_13 = (low).lock(); [[maybe_unused]] auto& q = *cpp2_lock_78_13; auto&& cpp2_lock_78_23 = (high).lock(); static_assert(cpp2::impl::locks_in_order<decltype(cpp2_lock_78_13), decltype(cpp2_lock_78_23)>(), "locks held together must be taken from the lowest level up"); [[maybe_unused]] auto& n = *cpp2_lock_78_23; {
        n += cpp2::unchecked_narrow<int>(CPP2_UFCS(ssize)(q.items));
        std::cout << "count " << n << "\n";
    } }

    { auto&& cpp2_lock_83_13 = (low).lock(); [[maybe_unused]] auto& q = *cpp2_lock_83_13; {
        { auto&& cpp2_lock_84_17 = (high).lock(); static_assert(cpp2::impl::locks_in_order<decltype(cpp2_lock_83_13), decltype(cpp2_lock_84_17)>(), "locks held together must be taken from the lowest level up"); [[maybe_unused]] auto& n = *cpp2_lock_84_17; {
            std::cout << "nested " << n << " " << q.taken << "\n";
        } }
    } }

    std::cout << locked(1) << "\n";
}

