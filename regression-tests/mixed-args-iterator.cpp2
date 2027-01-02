//  Stepping an args iterator forward and back with Cpp1's postfix operators,
//  which Cpp2 code doesn't call. The run has no arguments but the program's
//  name, so begin is one step before end
#include "cpp2util.h"
#include <iostream>

auto main(int argc, char** argv) -> int
{
    auto args = cpp2::args(argc, argv);
    std::cout << std::boolalpha;
    auto it = args.begin();

    auto before = it++;
    std::cout << "post-increment gives the old place: " << (before == args.begin()) << "\n";
    std::cout << "post-increment steps on: " << (it == args.end()) << "\n";

    before = it--;
    std::cout << "post-decrement gives the old place: " << (before == args.end()) << "\n";
    std::cout << "post-decrement steps back: " << (it == args.begin()) << "\n";
}
