
# Modules

This is part of the helixsolara/cppfront fork. Upstream cppfront can't yet write a module unit. The fork's support builds on JohelEGP's `cpp_modules` work.

A `.cpp2` file can be any kind of C++20 module unit. cppfront writes the module and import lines through as they are, and you add `export` to the declarations importers may use.

## The kinds of unit

| First line | What it is |
|---|---|
| `export module shapes;` | The module's primary interface |
| `export module shapes:geometry;` | An interface partition |
| `module shapes:detail;` | An internal partition |
| `module shapes;` | An implementation unit |

Imports follow the module line, before any declaration, as in C++: `import :detail;`, `export import :geometry;`, `import std;`.

```cpp2
export module shapes;
export import :geometry;
import :detail;

//  Not exported: importers can't see it
square: (x: double) -> double = x * x;

export length: type == double;

export rectangle: type = {
    public width:  length = 0.0;
    public height: length = 0.0;

    area: (this) -> length = width * height;
}

export square_area: (side: length) -> length = square(side);
```

## `export`

`export` goes in front of a declaration at namespace scope: a function, object, type, alias, namespace or template, and a type made with a metafunction such as `@enum` or `@struct`.

- It isn't allowed on a member of a type or inside a function. A type's members are reached through the exported type.
- It is only allowed in a module unit.
- There is no `export { ... }` block: mark each declaration.
- `export using` is a statement, so it goes inside a namespace body: `text: namespace = { export using std::string_view; }`.

## Implementation units

A `module shapes;` file sees everything the primary interface declares, exported or not:

```cpp2
module shapes;

perimeter: (r: rectangle) -> length = 2.0 * (r.width + r.height);
```

Cpp2 can't declare a function without a body, so an interface can't declare a function for an implementation unit to define. Put such a declaration in a Cpp1 unit, or give the Cpp2 interface a body that calls something else.

## Global module fragment

cppfront writes `module;` and its own includes ahead of your module line. To include Cpp1 headers, write `module;` yourself, and cppfront puts its lines after it. This needs a file that allows Cpp1, so it doesn't work with `-pure-cpp2`.

```cpp2
module;
#include <cstdio>
export module mixed_fragment;

export twice: (x: int) -> int = 2 * x;
```

## Private module fragment

Cpp2 writes each function once, with its body. In a module of one file, `module :private;` asks cppfront to keep every declaration in the interface and to move the function bodies importers don't need after that line. Where you write the line doesn't matter.

```cpp2
export module greeter;

module :private;

export greeting: (name: std::string_view) -> std::string =
{
    return "Hello, " + std::string(name) + "!";
}
```

These bodies stay in the interface, because importers need them:

- templates, and members of templates
- `==` (`constexpr`) functions
- functions with a deduced return type (`-> _`, or no `->` with an expression body)
- functions with a parameter emitted as `auto`, such as a `forward` or variadic one

A file may have one `module :private;`. C++ allows it only in a module made of a single file, so not in a module with partitions or implementation units.

## Building

Each unit is compiled as its kind, dependencies first, by your build system. CMake 3.28 or later does this for files in a `CXX_MODULES` file set; [cpp2-tools](https://github.com/helixsolara/cpp2-tools) adds the generated files to it. `regression-tests/build-module-tests.ps1` shows the MSVC command lines.
