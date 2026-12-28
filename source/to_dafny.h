
//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  Translation of the functions that opt in to verification into Dafny
//
//  Added by the helixsolara/cppfront fork. Only a small subset of Cpp2 is
//  translated; anything else is an error, so that nothing is ever reported
//  as verified that the verifier didn't see. See docs/cpp2/verify.md.
//===========================================================================

#ifndef CPP2_TO_DAFNY_H
#define CPP2_TO_DAFNY_H

#include "sema.h"
#include "dafny_models.h"


namespace cpp2::dafny {

//  Where a construct of the Dafny text came from, for mapping errors back
struct mark
{
    int             line = 0;   //  1-based, as Dafny reports it
    int             col  = 0;   //  0-based, as Dafny reports it
    source_position source;
    std::string     what;       //  says what failed there, if it is more
                                //  telling than Dafny's own message
    std::string     callee;     //  the function a call there names
};

struct translation
{
    std::string              text;
    std::vector<mark>        marks;
    std::vector<error_entry> refusals;
    std::vector<std::string> verified;      //  functions to be proved
    std::vector<std::string> trusted;       //  functions only assumed
};


//-----------------------------------------------------------------------
//  Types: bool, the fixed-size integers, char, and the modeled library types
//
enum class kind_of : u8 {
    scalar,         //  bool or an integer
    character, string, view, vector, optional, expected,
    unexpected,     //  std::unexpected<E>, held as its E
    nothing,        //  std::nullopt
    literal,        //  a string literal
    floating,       //  double, which can only be kept and passed on
    user,           //  a type of the program's own
    enumeration     //  an '@enum' of the program's
};

struct dtype
{
    bool               is_bool   = false;
    int                bits      = 32;
    bool               is_signed = true;
    kind_of            kind      = kind_of::scalar;
    std::vector<dtype> args      = {};
    std::string        own       = {};      //  a program type's Dafny name
    bool               has_view  = false;   //  a program type holding a view

    auto operator==(dtype const&) const -> bool = default;

    auto is_integer() const -> bool
    {
        return kind == kind_of::scalar && !is_bool;
    }

    auto is_scalar() const -> bool
    {
        return kind == kind_of::scalar || kind == kind_of::character;
    }

    auto is_chars() const -> bool
    {
        return kind == kind_of::string || kind == kind_of::view || kind == kind_of::literal;
    }

    //  As the Dafny text writes it
    auto name() const -> std::string
    {
        switch (kind) {
        break;case kind_of::character:  return "char'";
        break;case kind_of::string:     return "Str'";
        break;case kind_of::view:       return "View'";
        break;case kind_of::vector:     return "Vec'<" + args[0].name() + ">";
        break;case kind_of::optional:   return "Opt'<" + args[0].name() + ">";
        break;case kind_of::expected:   return "Exp'<" + args[0].name() + ", " + args[1].name() + ">";
        break;case kind_of::unexpected: return args[0].name();
        break;case kind_of::floating:   return "Double'";
        break;case kind_of::user:
              case kind_of::enumeration: return own;
        break;default:                  break;
        }
        if (is_bool) {
            return "bool";
        }
        return (is_signed ? "i" : "u") + std::to_string(bits);
    }

    //  As Cpp2 and the error messages write it
    auto cpp2_name() const -> std::string
    {
        switch (kind) {
        break;case kind_of::character:  return "char";
        break;case kind_of::string:     return "std::string";
        break;case kind_of::view:       return "std::string_view";
        break;case kind_of::vector:     return "std::vector<" + args[0].cpp2_name() + ">";
        break;case kind_of::optional:   return "std::optional<" + args[0].cpp2_name() + ">";
        break;case kind_of::expected:   return "std::expected<" + args[0].cpp2_name() + ", " + args[1].cpp2_name() + ">";
        break;case kind_of::unexpected: return "std::unexpected<" + args[0].cpp2_name() + ">";
        break;case kind_of::nothing:    return "std::nullopt";
        break;case kind_of::literal:    return "a string literal";
        break;case kind_of::floating:   return "double";
        break;case kind_of::user:
              case kind_of::enumeration: return own;
        break;default:                  return name();
        }
    }

    //  The suffix of the integer operations in the Dafny text
    auto suffix() const -> std::string
    {
        auto ret = name();
        ret[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(ret[0])));
        return ret;
    }

    auto holds_all_of(dtype const& that) const -> bool
    {
        if (is_signed == that.is_signed) {
            return bits >= that.bits;
        }
        return is_signed && bits > that.bits;
    }
};

inline auto const bool_type    = dtype{ true, 1, false };
inline auto const i32_type     = dtype{ false, 32, true };
inline auto const u8_type      = dtype{ false,  8, false };
inline auto const size_type    = dtype{ false, 64, false };
inline auto const char_type    = dtype{ false, 8, false, kind_of::character };
inline auto const string_type  = dtype{ false, 0, false, kind_of::string };
inline auto const view_type    = dtype{ false, 0, false, kind_of::view };
inline auto const nothing_type = dtype{ false, 0, false, kind_of::nothing };
inline auto const literal_type = dtype{ false, 0, false, kind_of::literal };

inline auto of(kind_of kind, std::vector<dtype> args)
    -> dtype
{
    return dtype{ false, 0, false, kind, std::move(args) };
}

//  A type as cppfront writes it back: exactly these, without qualifiers,
//  allocators or aliases
using type_resolver = std::function<std::optional<dtype>(std::string_view)>;

inline auto to_type(std::string_view s, type_resolver const& own = {})
    -> std::optional<dtype>
{
    static auto const types = std::map<std::string_view, dtype>{
        {"bool",        bool_type},
        {"i8",          {false,  8, true }}, {"u8",          {false,  8, false}},
        {"i16",         {false, 16, true }}, {"u16",         {false, 16, false}},
        {"i32",         {false, 32, true }}, {"u32",         {false, 32, false}},
        {"i64",         {false, 64, true }}, {"u64",         {false, 64, false}},
        {"short",       {false, 16, true }}, {"ushort",      {false, 16, false}},
        {"int",         {false, 32, true }}, {"uint",        {false, 32, false}},
        {"longlong",    {false, 64, true }}, {"ulonglong",   {false, 64, false}},
        {"std::int8_t",  {false,  8, true}}, {"std::uint8_t",  {false,  8, false}},
        {"std::int16_t", {false, 16, true}}, {"std::uint16_t", {false, 16, false}},
        {"std::int32_t", {false, 32, true}}, {"std::uint32_t", {false, 32, false}},
        {"std::int64_t", {false, 64, true}}, {"std::uint64_t", {false, 64, false}},
        {"std::size_t", {false, 64, false}},
        {"char",             char_type},
        {"double",           dtype{ false, 64, true, kind_of::floating }},
        {"std::string",      string_type},
        {"std::string_view", view_type}
    };
    if (auto i = types.find(s); i != types.end()) {
        return i->second;
    }

    auto const open = s.find('<');
    if (open == s.npos || !s.ends_with(">")) {
        return own ? own(s) : std::nullopt;
    }
    auto const name   = s.substr(0, open);
    auto const inside = s.substr(open + 1, s.size() - open - 2);

    auto args  = std::vector<dtype>{};
    auto depth = 0;
    auto from  = std::size_t{0};
    for (auto i = std::size_t{0}; i <= inside.size(); ++i)
    {
        if (i < inside.size()) {
            if (inside[i] == '<') { ++depth; }
            if (inside[i] == '>') { --depth; }
            if (inside[i] != ',' || depth > 0) {
                continue;
            }
        }
        auto part = inside.substr(from, i - from);
        while (part.starts_with(" ")) { part.remove_prefix(1); }
        while (part.ends_with(" "))   { part.remove_suffix(1); }
        auto const arg = to_type(part, own);
        //  A view inside another value could outlive what it views
        if (!arg || arg->has_view || arg->kind == kind_of::view || arg->kind == kind_of::unexpected) {
            return {};
        }
        args.push_back(*arg);
        from = i + 1;
    }

    if (name == "std::vector"     && args.size() == 1) { return of(kind_of::vector,     args); }
    if (name == "std::optional"   && args.size() == 1) { return of(kind_of::optional,   args); }
    if (name == "std::expected"   && args.size() == 2) { return of(kind_of::expected,   args); }
    if (name == "std::unexpected" && args.size() == 1) { return of(kind_of::unexpected, args); }
    return {};
}

//  The bytes of a character or string literal; none if it isn't one the
//  verifier reads the same way every compiler does
inline auto literal_bytes(std::string_view s, char quote)
    -> std::optional<std::vector<int>>
{
    if (s.size() < 2 || s.front() != quote || s.back() != quote) {
        return {};      //  a prefix or a raw literal
    }
    s = s.substr(1, s.size() - 2);

    auto ret = std::vector<int>{};
    for (auto i = std::size_t{0}; i < s.size(); ++i)
    {
        auto c = static_cast<unsigned char>(s[i]);
        if (c >= 0x80) {
            return {};  //  what bytes it is depends on the compiler's charset
        }
        if (c != '\\') {
            ret.push_back(c);
            continue;
        }
        if (++i == s.size()) {
            return {};
        }
        switch (s[i]) {
        break;case 'n':  ret.push_back('\n');
        break;case 'b':  ret.push_back('\b');
        break;case 'f':  ret.push_back('\f');
        break;case 't':  ret.push_back('\t');
        break;case 'r':  ret.push_back('\r');
        break;case '0':  ret.push_back(0);
        break;case '\\': ret.push_back('\\');
        break;case '\'': ret.push_back('\'');
        break;case '"':  ret.push_back('"');
        break;case 'x': {
            auto value  = 0;
            auto digits = 0;
            while (i + 1 < s.size() && std::isxdigit(static_cast<unsigned char>(s[i + 1]))) {
                auto const d = static_cast<unsigned char>(s[++i]);
                value = value * 16 + (std::isdigit(d) ? d - '0' : std::tolower(d) - 'a' + 10);
                if (++digits > 2) {
                    return {};
                }
            }
            if (digits == 0) {
                return {};
            }
            ret.push_back(value);
        }
        break;default:
            return {};
        }
    }
    return ret;
}


//  C++'s integral promotions and usual arithmetic conversions
inline auto promoted(dtype t)
    -> dtype
{
    if (t.bits < 32) {
        return i32_type;
    }
    return t;
}

inline auto common_type(dtype a, dtype b)
    -> dtype
{
    a = promoted(a);
    b = promoted(b);
    if (a.is_signed == b.is_signed) {
        return a.bits >= b.bits ? a : b;
    }
    auto const& u = a.is_signed ? b : a;
    auto const& s = a.is_signed ? a : b;
    return u.bits >= s.bits ? u : s;
}


//-----------------------------------------------------------------------
//  A piece of Dafny expression text, with the marks inside it
//
struct code
{
    struct at {
        std::size_t     offset;
        source_position source;
        std::string     what;
        std::string     callee;
    };

    std::string     text;
    std::vector<at> marks;

    code() = default;
    code(std::string s) : text{std::move(s)} { }
    code(char const* s) : text{s} { }

    auto mark_here(source_position pos, std::string what = {}, std::string callee = {})
        -> code&
    {
        marks.push_back({ text.size(), pos, std::move(what), std::move(callee) });
        return *this;
    }

    auto operator+=(code const& that)
        -> code&
    {
        for (auto m : that.marks) {
            m.offset += text.size();
            marks.push_back(std::move(m));
        }
        text += that.text;
        return *this;
    }

    friend auto operator+(code a, code const& b)
        -> code
    {
        a += b;
        return a;
    }
};

struct value
{
    code     text;
    dtype type;
    bool     is_non_negative_literal = false;
};


//-----------------------------------------------------------------------
//  Names that Cpp2 allows and Dafny reserves get a trailing ', which no
//  Cpp2 name can have, so the two can't collide
//
inline auto to_dafny_name(std::string_view name)
    -> std::string
{
    static auto const reserved = std::set<std::string_view>{
        "abstract", "allocated", "array", "as", "assert", "assume", "bool", "break",
        "by", "calc", "case", "char", "class", "codatatype", "const",
        "constructor", "continue", "datatype", "decreases", "else", "ensures",
        "exists", "expect", "export", "extends", "false", "for", "forall",
        "fp32", "fp64", "fresh", "function", "ghost", "if", "imap", "import",
        "in", "include", "int", "invariant", "is", "iset", "iterator", "label",
        "lemma", "map", "match", "method", "modifies", "modify", "module",
        "multiset", "nameonly", "nat", "new", "newtype", "null", "object",
        "old", "opaque", "opened", "ORDINAL", "predicate", "print",
        "provides", "reads", "real", "refines", "requires", "return",
        "returns", "reveal", "reveals", "seq", "set", "static", "string",
        "then", "this", "to", "trait", "true", "twostate", "type",
        "unchanged", "var", "while", "witness", "yield", "yields",
        "Abs", "CDiv", "CRem", "Cpp2", "Program"
    };

    auto ret = std::string{name};
    auto const numbered = [&](std::string_view prefix) {
        return
            name.starts_with(prefix)
            && name.size() > prefix.size()
            && name.find_first_not_of("0123456789", prefix.size()) == name.npos;
    };
    if (reserved.contains(name) || numbered("array") || numbered("bv")) {
        ret += "'";
    }
    if (ret.starts_with("_")) {
        ret = "u'" + ret;
    }
    return ret;
}


//-----------------------------------------------------------------------
//  The definitions every translation starts with
//
inline auto prelude()
    -> std::string
{
    auto ret = std::string{
        "module Cpp2 {\n"
        "  function Abs(a: int): int { if a < 0 then -a else a }\n"
        "  function CDiv(a: int, b: int): int requires b != 0\n"
        "  { if (a < 0) == (b < 0) then Abs(a) / Abs(b) else -(Abs(a) / Abs(b)) }\n"
        "  function CRem(a: int, b: int): int requires b != 0\n"
        "  { if a < 0 then -(Abs(a) % Abs(b)) else Abs(a) % Abs(b) }\n"
        //  A quotient is no larger than what is divided, which the solver
        //  doesn't find by itself
        "  lemma MulGrows(q: int, b: int) requires 0 <= q && 1 <= b ensures q <= q * b\n"
        "    decreases b\n"
        "  { if b > 1 { MulGrows(q, b - 1); assert q * b == q * (b - 1) + q; } }\n"
        "  lemma DivLe(a: int, b: int) requires 0 <= a && 0 < b ensures 0 <= a / b <= a\n"
        "  {\n"
        "    assert a == b * (a / b) + a % b;\n"
        "    if a / b < 0 { MulGrows(-(a / b), b); assert b * (a / b) == -((-(a / b)) * b); }\n"
        "    MulGrows(a / b, b);\n"
        "  }\n"
    };

    auto const types = {
        dtype{false,  8, true}, dtype{false,  8, false},
        dtype{false, 16, true}, dtype{false, 16, false},
        dtype{false, 32, true}, dtype{false, 32, false},
        dtype{false, 64, true}, dtype{false, 64, false}
    };
    auto const power = [](int bits) -> std::string {
        switch (bits) {
        break;case  7: return "0x80";
        break;case  8: return "0x100";
        break;case 15: return "0x8000";
        break;case 16: return "0x1_0000";
        break;case 31: return "0x8000_0000";
        break;case 32: return "0x1_0000_0000";
        break;case 63: return "0x8000_0000_0000_0000";
        break;default: return "0x1_0000_0000_0000_0000";
        }
    };

    for (auto const& t : types)
    {
        auto const T   = t.suffix();
        auto const low = t.is_signed ? "-" + power(t.bits-1) : std::string{"0"};
        auto const top = power(t.is_signed ? t.bits-1 : t.bits);

        ret += "  predicate In" + T + "(x: int) { " + low + " <= x < " + top + " }\n";
        //  Written out: the solver doesn't assume a type's constraint that
        //  is behind a predicate
        ret += "  type " + t.name() + " = x: int | " + low + " <= x < " + top + "\n";
        ret += "  function Conv'" + T + "(a: int): int requires In" + T + "(a) { a }\n";

        if (t.bits < 32) {
            continue;   //  arithmetic is done in the promoted types
        }
        for (auto [op, sym] : { std::pair{"Add", "+"}, std::pair{"Sub", "-"}, std::pair{"Mul", "*"} }) {
            ret += "  function " + std::string{op} + "'" + T + "(a: int, b: int): int requires In" + T
                 + "(a " + sym + " b) { a " + sym + " b }\n";
        }
        //  Only the most negative value divided by -1 overflows
        auto const fits = "In" + T + "(a) && In" + T + "(b) && b != 0"
            + (t.is_signed ? " && !(a == " + low + " && b == -1)" : std::string{});
        for (auto [op, truncating] : { std::pair{"Div", "CDiv"}, std::pair{"Rem", "CRem"} }) {
            ret += "  function " + std::string{op} + "'" + T + "(a: int, b: int): (r: int)\n"
                 + "    requires " + fits + "\n"
                 + "    ensures In" + T + "(r) && r == " + truncating + "(a, b)\n"
                 + "  { DivLe(Abs(a), Abs(b)); " + truncating + "(a, b) }\n";
        }
        ret += "  function Neg'" + T + "(a: int): int requires In" + T + "(-a) { -a }\n";
    }

    ret += "}\n";
    return ret;
}


//  Whether a part of the parse tree has a 'continue'
struct continue_finder
{
    bool found = false;

    auto start(token const& t, int) -> void { found = found || t == "continue"; }
    auto start(auto const&, int) -> void { }
    auto end  (auto const&, int) -> void { }
};


//-----------------------------------------------------------------------
//
//  translator
//
//-----------------------------------------------------------------------
//
class translator
{
    struct variable {
        std::string name;           //  in Dafny
        dtype    type;
        bool        writable = false;
        bool        is_inout = false;
        bool        is_out   = false;
        bool        is_ghost = false;
        std::string on_entry = {};      //  how a field's value on entry is written
    };

    struct parameter {
        std::string   cpp2_name;
        variable      var;
        passing_style pass;
    };

    //  A '==' function is a Dafny function, a ghost function that isn't one
    //  is a lemma, and any other function is a method
    enum class kind : u8 { method, function, lemma };

    struct function {
        declaration_node const*  decl = {};
        kind                     what = kind::method;
        std::string              cpp2_name;
        std::string              name;
        std::vector<parameter>   parameters;
        std::optional<parameter> result;
        std::string              owner     = {};            //  the type of a member
        bool                     has_this  = false;
        passing_style            this_pass = passing_style::in;

        auto changes_this() const -> bool {
            return has_this && this_pass == passing_style::inout;
        }
        auto constructs() const -> bool {
            return has_this && this_pass == passing_style::out;
        }
    };

    struct field {
        std::string             cpp2_name;
        std::string             name;
        dtype                   type;
        declaration_node const* decl = {};
        bool                    is_public = false;
    };

    struct type_info {
        declaration_node const*                        decl = {};
        dtype                                          type;
        bool                                           failed = false;
        std::vector<std::string>                       enumerators;
        std::vector<field>                             fields;
        std::map<std::string, declaration_node const*> members;
        std::set<std::string>                          overloaded;
        declaration_node const*                        constructor = {};
        std::vector<contract_node*>                    invariants;
        std::vector<std::pair<source_position, code>>  text;
    };

    translation                              out;
    std::map<std::string, function>          functions;
    std::vector<std::map<std::string, variable>> scopes;
    function const*                          current = {};
    int                                      line    = 1;
    int                                      indent  = 0;
    int                                      temps   = 0;

    //  For each loop being written, what 'continue' is: its own, or leaving
    //  the block before 'next'
    std::vector<std::string>                 loops;

    //  What a member that changes 'this' does before returning
    std::function<code()>                    at_return;

    //  The types that opt in, whose members are all verified
    std::set<std::string>                    verified_types;

    //  The namespace of what is being translated, as 'a::b', in which an
    //  unqualified name is looked for first
    std::string                              in_namespace;

    static auto namespace_of(declaration_node const& d)
        -> std::string
    {
        auto ret = std::string{};
        for (auto p = d.parent_declaration; p && p->identifier; p = p->parent_declaration) {
            if (p->type.index() == declaration_node::a_namespace) {
                ret = p->identifier->to_string() + (ret.empty() ? "" : "::") + ret;
            }
        }
        return ret;
    }

    //  The key a name means among those 'known' knows: in this namespace or
    //  one around it, else as written
    template<typename Known>
    auto resolved(std::string const& name, Known const& known) const
        -> std::string
    {
        for (auto scope = in_namespace; !scope.empty(); ) {
            auto const full = scope + "::" + name;
            if (known(full)) {
                return full;
            }
            auto const colons = scope.rfind("::");
            scope = colons == scope.npos ? std::string{} : scope.substr(0, colons);
        }
        return name;
    }

    //  Translates something declared elsewhere in its own namespace
    auto entering(declaration_node const& d)
    {
        auto const was = std::exchange(in_namespace, namespace_of(d));
        return cpp2::finally([this, was]{ in_namespace = was; });
    }

    //  Whether what is being written exists for the proof only, where a
    //  method can't be called
    bool                                     ghost_context = false;

    //  Whether this is the body of a quantifier's lambda, where 'x$' is the
    //  value now
    bool                                     in_lambda = false;

    //  '==' functions not yet translated, and everything to translate: a
    //  '==' function is proved as soon as verified code calls it
    std::map<std::string, declaration_node const*>      pure_declarations;

    //  Namespace '==' objects: those not yet used, those translated, and
    //  their Dafny text, written after the functions
    std::map<std::string, declaration_node const*>      constant_declarations;
    std::map<std::string, variable>                     constants;
    std::vector<std::pair<source_position, code>>       constant_text;

    //  The program's types: those declared, those used so far, and the
    //  order they were used in
    std::map<std::string, declaration_node const*>      type_declarations;
    std::map<std::string, type_info>                    types;
    std::vector<std::string>                            used_types;
    std::vector<std::pair<std::string, bool>>           to_write;
    std::map<std::string, int>                          defined;

    //  How a name is read: as the value now, or as the value on entry
    enum class state : u8 { now, on_entry };


    //-------------------------------------------------------------------
    //  Output
    //
    auto write(code const& c)
        -> void
    {
        auto const start = indent * 2;
        for (auto const& m : c.marks) {
            out.marks.push_back({ line, start + unchecked_narrow<int>(m.offset), m.source, m.what, m.callee });
        }
        out.text += std::string(start, ' ') + c.text + "\n";
        ++line;
    }

    //  A line whose whole text is blamed on 'pos'
    auto write(source_position pos, code const& c, std::string what = {})
        -> void
    {
        auto marked = code{};
        marked.mark_here(pos, std::move(what));
        marked += c;
        write(marked);
    }

    auto refuse(source_position pos, std::string const& what)
        -> void
    {
        out.refusals.emplace_back(
            pos,
            "-verify can't check " + what + " yet, so this function is not verified"
        );
    }

    auto failed() const
        -> std::size_t
    {
        return out.refusals.size();
    }

    auto lookup(std::string const& name) const
        -> variable const*
    {
        for (auto i = scopes.rbegin(); i != scopes.rend(); ++i) {
            if (auto v = i->find(name); v != i->end()) {
                return &v->second;
            }
        }
        return {};
    }


    //-------------------------------------------------------------------
    //  Conversions
    //
    //  'argument' is whether this is what an 'in' parameter is given, where
    //  alone a std::string can become a view, which lasts for the call
    auto converted(value v, dtype to, source_position pos, bool argument = false)
        -> code
    {
        auto const fail = [&] {
            refuse(pos, "a conversion from " + v.type.cpp2_name() + " to " + to.cpp2_name());
            return code{"0"};
        };
        auto const wrapped = [](std::string const& how, code const& what) {
            auto ret = code{how + "("};
            ret += what;
            ret += ")";
            return ret;
        };

        if (v.type == to) {
            return v.text;
        }

        if (to.kind == kind_of::scalar)
        {
            if (v.type.kind == kind_of::character && !to.is_bool) {
                auto const c = wrapped("Char'Value", v.text);
                if (to.is_signed && to.bits >= 16) {
                    return c;
                }
                auto ret = code{"Conv'" + to.suffix()};
                ret.mark_here(pos, "the value might not fit in " + to.name());
                ret += "(";
                ret += c;
                ret += ")";
                return ret;
            }
            if (v.type.kind != kind_of::scalar || v.type.is_bool != to.is_bool) {
                return fail();
            }
            if (
                to.holds_all_of(v.type)
                || (v.is_non_negative_literal && to.bits >= v.type.bits)
                )
            {
                return v.text;
            }
            auto ret = code{"Conv'" + to.suffix()};
            ret.mark_here(pos, "the value might not fit in " + to.name());
            ret += "(";
            ret += v.text;
            ret += ")";
            return ret;
        }

        if (to.kind == kind_of::string && v.type.kind == kind_of::literal) {
            return v.text;
        }
        if (
            to.kind == kind_of::view
            && (v.type.kind == kind_of::literal || (v.type.kind == kind_of::string && argument))
            )
        {
            return v.text;
        }
        if (to.kind == kind_of::optional) {
            if (v.type.kind == kind_of::nothing) {
                return to.name() + ".Opt'None";
            }
            //  Named in full, since Dafny would otherwise take the type from what is in it
            return wrapped(to.name() + ".Opt'Some", converted(v, to.args[0], pos));
        }
        if (to.kind == kind_of::expected)
        {
            if (v.type.kind == kind_of::unexpected) {
                auto const error = value{ v.text, v.type.args[0] };
                return wrapped(to.name() + ".Exp'Err", converted(error, to.args[1], pos));
            }
            return wrapped(to.name() + ".Exp'Ok", converted(v, to.args[0], pos));
        }
        return fail();
    }


    //-------------------------------------------------------------------
    //  Expressions
    //
    auto literal(std::string text, lexeme type, source_position pos)
        -> value
    {
        std::erase(text, '\'');

        auto base = 10;
        auto from = std::size_t{0};
        if (type == lexeme::HexadecimalLiteral) { base = 16; from = 2; }
        if (type == lexeme::BinaryLiteral     ) { base =  2; from = 2; }

        auto number = 0ULL;
        auto i      = from;
        for (; i < text.size(); ++i)
        {
            auto const c = static_cast<unsigned char>(text[i]);
            auto digit = 99;
            if (std::isdigit(c))       { digit = c - '0'; }
            else if (std::isxdigit(c)) { digit = std::tolower(c) - 'a' + 10; }
            if (digit >= base) {
                break;
            }
            if (number > (~0ULL - digit) / base) {
                refuse(pos, "a literal that doesn't fit in 64 bits");
                return { "0", i32_type };
            }
            number = number * base + digit;
        }

        auto suffix = std::string{text.substr(i)};
        for (auto& c : suffix) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        //  The C++ type of the literal, leaving out 'long', whose size
        //  differs between platforms
        auto t = i32_type;
        auto const i32_max = 0x7fff'ffffULL;
        auto const u32_max = 0xffff'ffffULL;
        auto const i64_max = 0x7fff'ffff'ffff'ffffULL;
        if (suffix == "") {
            if (number <= i32_max) { }
            else if (base != 10 && number <= u32_max) { t = {false, 32, false}; }
            else if (number <= i64_max)               { t = {false, 64, true }; }
            else                                      { t = {false, 64, false}; }
        }
        else if (suffix == "u")  { t = {false, number <= u32_max ? 32 : 64, false}; }
        else if (suffix == "ll") { t = {false, 64, true }; }
        else if (suffix == "ull" || suffix == "llu") { t = {false, 64, false}; }
        else {
            refuse(pos, "the literal '" + text + "'");
        }

        return { code{std::to_string(number)}, t, true };
    }

    //  The value of a non-negative literal, if that is what this is
    static auto literal_value(value const& v)
        -> std::optional<unsigned long long>
    {
        auto const& t = v.text.text;
        if (
            !v.is_non_negative_literal
            || t.empty()
            || t.find_first_not_of("0123456789") != t.npos
            )
        {
            return {};
        }
        return std::strtoull(t.c_str(), nullptr, 10);
    }

    static auto power_of_two(int n)
        -> std::string
    {
        return n >= 64 ? "0x1_0000_0000_0000_0000" : std::to_string(1ULL << n);
    }

    //  '&', '|', '^', '<<' and '>>', on unsigned values of 32 or 64 bits.
    //  A literal mask or shift count makes it arithmetic; otherwise only the
    //  result's range is known
    auto bit_operation(std::string const& op, value a, value b, source_position pos)
        -> value
    {
        auto const shift = op == "<<" || op == ">>";
        auto const t     = shift ? promoted(a.type) : common_type(a.type, b.type);
        if (t.is_signed || a.type.is_bool || b.type.is_bool) {
            refuse(pos, "'" + op + "' on anything but unsigned values of 32 or 64 bits");
            return { "0", t };
        }
        auto const left = converted(a, t, pos);

        if (shift)
        {
            auto const count = literal_value(b);
            if (!count || *count >= static_cast<unsigned long long>(t.bits)) {
                refuse(pos, "a shift by anything but a literal smaller than the width");
                return { "0", t };
            }
            auto const power = power_of_two(static_cast<int>(*count));
            if (op == ">>") {
                auto ret = code{"(("};
                ret += left;
                ret += ") / " + power + ")";
                return { ret, t };
            }
            auto ret = code{"Mul'" + t.suffix()};
            ret.mark_here(pos, "the shift might lose bits");
            ret += "(";
            ret += left;
            ret += ", " + power + ")";
            return { ret, t };
        }

        if (op == "&")
        {
            if (auto const mask = literal_value(b); mask && (*mask & (*mask + 1)) == 0 && *mask < ~0ULL) {
                auto ret = code{"(("};
                ret += left;
                ret += ") % " + std::to_string(*mask + 1) + ")";
                return { ret, t };
            }
        }

        auto ret = code{std::string{op == "&" ? "And'" : op == "|" ? "Or'" : "Xor'"} + t.suffix() + "("};
        ret += left;
        ret += ", ";
        ret += converted(b, t, pos);
        ret += ")";
        return { ret, t };
    }

    auto operation(
        std::string const& op,
        value              a,
        value              b,
        source_position    pos
    )
        -> value
    {
        auto const infix = [&](dtype result) {
            return value{ "(" + a.text + " " + op + " " + b.text + ")", result };
        };

        //  Strings and views compare by what they hold, chars by their byte
        if (op == "==" || op == "!=")
        {
            if (
                (a.type.is_chars() && b.type.is_chars()
                    && (a.type.kind != kind_of::literal || b.type.kind != kind_of::literal))
                || (a.type.kind == kind_of::character && b.type.kind == kind_of::character)
                || (a.type.kind == kind_of::enumeration && a.type == b.type)
                )
            {
                return infix(bool_type);
            }
        }

        //  Anywhere else a char is the integer it promotes to
        for (auto x : { &a, &b }) {
            if (x->type.kind == kind_of::character) {
                auto c = code{"Char'Value("};
                c += x->text;
                c += ")";
                *x = { c, i32_type };
            }
        }
        if (a.type.kind != kind_of::scalar || b.type.kind != kind_of::scalar) {
            refuse(pos, "'" + op + "' on " + a.type.cpp2_name() + " and " + b.type.cpp2_name());
            return { "false", bool_type };
        }

        if (op == "&&" || op == "||") {
            if (!a.type.is_bool || !b.type.is_bool) {
                refuse(pos, "'" + op + "' on values that are not bool");
            }
            return infix(bool_type);
        }

        if ((op == "==" || op == "!=") && a.type.is_bool && b.type.is_bool) {
            return infix(bool_type);
        }

        if (a.type.is_bool || b.type.is_bool) {
            refuse(pos, "'" + op + "' on a bool");
            return { "false", bool_type };
        }

        if (op == "&" || op == "|" || op == "^" || op == "<<" || op == ">>") {
            return bit_operation(op, a, b, pos);
        }

        auto const t = common_type(a.type, b.type);
        a.text = converted(a, t, pos);
        b.text = converted(b, t, pos);

        if (op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">=") {
            return infix(bool_type);
        }

        static auto const checked = std::map<std::string, std::pair<std::string, std::string>>{
            {"+", {"Add", "addition might overflow "}},
            {"-", {"Sub", "subtraction might overflow "}},
            {"*", {"Mul", "multiplication might overflow "}},
            {"/", {"Div", "possible division by zero, or overflow of "}},
            {"%", {"Rem", "possible division by zero, or overflow of "}}
        };
        auto const f = checked.find(op);
        if (f == checked.end()) {
            refuse(pos, "the operator '" + op + "'");
            return { "0", t };
        }

        auto ret = code{f->second.first + "'" + t.suffix()};
        ret.mark_here(pos, f->second.second + t.name());
        ret += "(";
        ret += a.text;
        ret += ", ";
        ret += b.text;
        ret += ")";
        return { ret, t };
    }

    template<String Name, typename Term>
    auto expression(binary_expression_node<Name, Term> const& n, state s)
        -> value
    {
        auto ret = expression(*n.expr, s);

        //  Cpp2 reads 'a <= b < c' as both comparisons
        auto const compares = [](auto const& t) {
            auto const op = t.op->to_string();
            return op == "<" || op == "<=" || op == ">" || op == ">=";
        };
        if (n.terms.size() > 1 && std::ranges::all_of(n.terms, compares))
        {
            auto chain = std::optional<value>{};
            for (auto const& t : n.terms) {
                auto const op    = t.op->to_string();
                auto const right = expression(*t.expr, s);
                auto const pair  = operation(op, ret, right, t.op->position());
                chain = chain
                    ? operation("&&", *chain, pair, t.op->position())
                    : pair;
                ret = right;
            }
            return *chain;
        }

        for (auto const& t : n.terms) {
            auto const op = t.op->to_string();
            ret = operation(op, ret, expression(*t.expr, s), t.op->position());
        }
        return ret;
    }

    auto expression(expression_node const& n, state s)
        -> value
    {
        return expression(*n.expr, s);
    }

    auto expression(is_as_expression_node const& n, state s)
        -> value
    {
        if (!n.ops.empty()) {
            refuse(n.ops.front().op->position(), "'is' or 'as'");
        }
        return expression(*n.expr, s);
    }

    auto expression(prefix_expression_node const& n, state s)
        -> value
    {
        auto ret = expression(*n.expr, s);

        for (auto i = n.ops.rbegin(); i != n.ops.rend(); ++i)
        {
            auto const& op = **i;
            if (op == "!" && ret.type.is_bool) {
                ret.text = "!(" + ret.text + ")";
            }
            else if (op == "-" && ret.type.is_integer()) {
                auto const t = promoted(ret.type);
                auto c = code{"Neg'" + t.suffix()};
                c.mark_here(op.position(), "negation might overflow " + t.name());
                c += "(";
                c += converted(ret, t, op.position());
                c += ")";
                ret = { c, t };
            }
            else {
                refuse(op.position(), "the prefix operator '" + op.to_string() + "'");
            }
        }
        return ret;
    }

    auto expression(postfix_expression_node const& n, state s)
        -> value
    {
        auto next = std::size_t{0};
        auto ret  = value{};

        auto const is_this =
            n.expr->expr.index() == primary_expression_node::id_expression
            && std::get<primary_expression_node::id_expression>(n.expr->expr)->to_string() == "this";

        //  'this.f' is the field 'f'
        if (
            is_this
            && !n.ops.empty()
            && n.ops.front().op->type() == lexeme::Dot
            && n.ops.front().id_expr
            && (n.ops.size() == 1 || n.ops[1].op->type() != lexeme::LeftParen)
            && lookup(n.ops.front().id_expr->to_string())
            )
        {
            auto const v = lookup(n.ops.front().id_expr->to_string());
            auto name = v->name;
            next = 1;
            if (n.ops.size() > 1 && n.ops[1].op->type() == lexeme::Dollar) {
                name = in_lambda || v->on_entry.empty() ? v->name : v->on_entry;
                next = 2;
            }
            else if (s == state::on_entry && !v->on_entry.empty()) {
                name = v->on_entry;
            }
            ret = { code{name}, v->type };
        }
        //  'x$' and 'old(x)' are the value of 'x' on entry
        else if (!n.ops.empty() && n.ops.front().op->type() == lexeme::Dollar) {
            ret  = expression(*n.expr, in_lambda ? s : state::on_entry);
            next = 1;
        }
        else if (
            !n.ops.empty()
            && n.ops.front().op->type() == lexeme::LeftParen
            && n.expr->expr.index() == primary_expression_node::id_expression
            )
        {
            ret  = call_in_expression(n, s);
            next = 1;
        }
        else {
            ret = expression(*n.expr, s);
        }

        while (next < n.ops.size())
        {
            auto const& op = n.ops[next];
            if (op.op->type() == lexeme::Tilde) {
                auto const t = promoted(ret.type);
                if (!ret.type.is_integer() || t.is_signed) {
                    refuse(op.op->position(), "'~' on anything but unsigned values of 32 or 64 bits");
                }
                auto c = code{"(" + power_of_two(t.bits) + " - 1 - "};
                c += converted(ret, t, op.op->position());
                c += ")";
                ret = { c, t };
                ++next;
            }
            else if (op.op->type() == lexeme::LeftBracket) {
                ret = index(ret, *op.expr_list, op.op->position(), s);
                ++next;
            }
            else if (
                op.op->type() == lexeme::Dot
                && op.id_expr
                && next + 1 < n.ops.size()
                && n.ops[next + 1].op->type() == lexeme::LeftParen
                )
            {
                auto const& call = n.ops[next + 1];
                ret = member_call(ret, op.id_expr->to_string(), *call.expr_list, call.op->position(), s);
                next += 2;
            }
            else if (op.op->type() == lexeme::Dot && op.id_expr) {
                ret = field_of(ret, op.id_expr->to_string(), op.op->position());
                ++next;
            }
            else if (op.op->type() == lexeme::Dollar) {
                refuse(op.op->position(), "'$' after a member");
                return { "0", i32_type };
            }
            else {
                refuse(op.op->position(), "a member access or call like this inside an expression");
                return { "0", i32_type };
            }
        }
        return ret;
    }

    //  's[i]' of a string, view or vector
    auto index(value const& of_what, expression_list_node const& list, source_position pos, state s)
        -> value
    {
        auto const k = of_what.type.kind;
        if (k != kind_of::string && k != kind_of::view && k != kind_of::vector) {
            refuse(pos, "a subscript of " + of_what.type.cpp2_name());
            return { "0", i32_type };
        }
        auto const element = k == kind_of::vector ? of_what.type.args[0] : char_type;
        if (list.expressions.size() != 1) {
            refuse(pos, "a subscript without exactly one index");
            return { "0", element };
        }
        auto const i = expression(*list.expressions.front().expr, s);
        if (!i.type.is_integer()) {
            refuse(pos, "an index that isn't an integer");
        }
        auto text = of_what.text;
        text.mark_here(pos, "the index might be out of range");
        text += "[";
        text += i.text;
        text += "]";
        return { text, element };
    }

    //  The members of the modeled types that only read
    auto member_call(
        value const&                on,
        std::string const&          name,
        expression_list_node const& list,
        source_position             pos,
        state                       s
    )
        -> value
    {
        auto const  k    = on.type.kind;
        auto const& args = list.expressions;

        if (k == kind_of::user) {
            auto const t = type_named(on.type);
            auto const f = t ? find_member(*t, name) : nullptr;
            if (!f || f->what != kind::function) {
                refuse(pos, "a call of '" + name + "' on " + on.type.cpp2_name() + " inside an expression");
                return { "0", i32_type };
            }
            return pure_member_call(*f, &on.text, list, pos, s);
        }
        auto const  sized = k == kind_of::string || k == kind_of::view || k == kind_of::vector;

        auto const around = [&](std::string const& before, std::string const& after, dtype type) {
            auto ret = code{before};
            ret += on.text;
            ret += after;
            return value{ ret, type };
        };
        //  A function of the model, whose precondition is what C++ needs
        auto const needing = [&](std::string const& function, std::string const& what, dtype type) {
            auto ret = code{function};
            ret.mark_here(pos, what);
            ret += "(";
            ret += on.text;
            ret += ")";
            return value{ ret, type };
        };

        if (args.empty())
        {
            if (sized && name == "size")  { return around("|", "|", size_type); }
            if (sized && name == "empty") { return around("(|", "| == 0)", bool_type); }
            if (k == kind_of::optional && name == "has_value") { return around("", ".Opt'Some?", bool_type); }
            if (k == kind_of::expected && name == "has_value") { return around("", ".Exp'Ok?", bool_type); }
            if (k == kind_of::optional && name == "value") {
                return needing("Value'Opt", "the optional might be empty", on.type.args[0]);
            }
            if (k == kind_of::expected && name == "value") {
                return needing("Value'Exp", "the expected might hold an error", on.type.args[0]);
            }
            if (k == kind_of::expected && name == "error") {
                return needing("Error'Exp", "the expected might hold a value", on.type.args[1]);
            }
        }

        if (k == kind_of::view && name == "substr" && (args.size() == 1 || args.size() == 2))
        {
            auto ret = code{"Substr'"};
            ret.mark_here(pos, "the position might be past the end of the view");
            ret += "(";
            ret += on.text;
            for (auto const& arg : args) {
                ret += ", ";
                ret += converted(expression(*arg.expr, s), size_type, pos);
            }
            if (args.size() == 1) {
                ret += ", |";
                ret += on.text;
                ret += "|";
            }
            ret += ")";
            return { ret, view_type };
        }

        refuse(pos, "'" + name + "' on " + on.type.cpp2_name() + " here");
        return { "0", i32_type };
    }

    //  The functions of the library that can be called in an expression
    static auto is_library_call(std::string const& name)
        -> bool
    {
        return
            name == "cpp2::forall"
            || name == "cpp2::exists"
            || name == "std::string"
            || name == "std::unexpected"
            || name.starts_with("std::bit_cast<")
            || name.starts_with("cpp2::unchecked_narrow<");
    }

    auto library_call(std::string const& name, postfix_expression_node const& n, state s)
        -> value
    {
        auto const  pos  = n.ops.front().op->position();
        auto const& args = n.ops.front().expr_list->expressions;
        if (args.size() != 1 || args.front().is_ghost) {
            refuse(pos, "'" + name + "' with arguments like these");
            return { "0", i32_type };
        }
        auto const v = expression(*args.front().expr, s);

        //  The value modulo the width, which is what C++ does
        if (name.starts_with("cpp2::unchecked_narrow<") && name.ends_with(">"))
        {
            auto const to = to_type(name.substr(23, name.size() - 24));
            if (!to || !to->is_integer() || to->is_signed || !v.type.is_integer()) {
                refuse(pos, "'" + name + "' of " + v.type.cpp2_name());
                return { "0", i32_type };
            }
            auto ret = code{"(("};
            ret += v.text;
            ret += ") % " + power_of_two(to->bits) + ")";
            return { ret, *to };
        }
        if (name == "std::string") {
            if (v.type.kind == kind_of::view) {
                return { v.text, string_type };
            }
            return { converted(v, string_type, pos), string_type };
        }
        if (name == "std::unexpected") {
            if (!v.type.is_scalar() && v.type.kind != kind_of::string && v.type.kind != kind_of::literal) {
                refuse(pos, "std::unexpected of " + v.type.cpp2_name());
            }
            return { v.text, of(kind_of::unexpected, { v.type }) };
        }
        if (name == "std::bit_cast<u8>" && v.type == char_type) {
            return { v.text, u8_type };
        }
        if (name == "std::bit_cast<char>" && v.type == u8_type) {
            return { v.text, char_type };
        }
        refuse(pos, "'" + name + "' of " + v.type.cpp2_name());
        return { "0", i32_type };
    }

    auto type_of(std::string_view written)
        -> std::optional<dtype>
    {
        return to_type(written, [this](std::string_view name) -> std::optional<dtype> {
            if (auto const t = find_type(std::string{name})) {
                return t->type;
            }
            return {};
        });
    }

    static auto is_enum(declaration_node const& d)
        -> bool
    {
        return d.metafunctions.size() == 1 && d.metafunctions.front()->to_string() == "enum";
    }

    //  The declarations inside a type
    static auto members_of(declaration_node const& d)
        -> std::vector<declaration_node const*>
    {
        auto ret = std::vector<declaration_node const*>{};
        if (d.initializer && d.initializer->is_compound()) {
            auto const& body = *std::get<statement_node::compound>(d.initializer->statement);
            for (auto const& s : body.statements) {
                if (s->statement.index() == statement_node::declaration) {
                    ret.push_back(&*std::get<statement_node::declaration>(s->statement));
                }
            }
        }
        return ret;
    }

    //  The type a name means, translating it the first time
    auto find_type(std::string const& written)
        -> type_info*
    {
        auto const name = resolved(written, [this](std::string const& k) {
            return types.contains(k) || type_declarations.contains(k);
        });
        if (auto t = types.find(name); t != types.end()) {
            return t->second.failed ? nullptr : &t->second;
        }
        auto const declared = type_declarations.find(name);
        if (declared == type_declarations.end()) {
            return {};
        }
        auto const& d = *declared->second;
        auto const  scope = entering(d);

        //  Known before its fields, which may hold a vector of it
        auto& t = types[name];
        t.decl     = &d;
        t.type     = dtype{ false, 0, false, kind_of::user };
        t.type.own = to_dafny_name(full_name(d, "'"));
        used_types.push_back(name);

        auto const fail = [&](source_position pos, std::string const& what) {
            refuse(pos, what);
            t.failed = true;
            return nullptr;
        };

        if (d.template_parameters || d.requires_clause_expression) {
            return fail(d.position(), "the template '" + name + "'");
        }

        if (is_enum(d))
        {
            t.type.kind = kind_of::enumeration;
            auto text = std::string{"datatype " + t.type.own + " ="};
            for (auto const m : members_of(d)) {
                if ((m->is_object() || m->is_object_alias()) && m->identifier && m->identifier->to_string() != "_value") {
                    t.enumerators.push_back(m->identifier->to_string());
                    text += (t.enumerators.size() > 1 ? " | " : " ") + to_dafny_name(t.enumerators.back());
                }
            }
            t.text.push_back({ d.position(), text });
            return &t;
        }

        if (!d.metafunctions.empty()) {
            return fail(d.position(), "a type with a metafunction other than '@enum'");
        }

        t.invariants = const_cast<declaration_node&>(d).get_type_invariants();

        for (auto const m : members_of(d))
        {
            if (!m->identifier) {
                return fail(m->position(), "this member");
            }
            auto const member = m->identifier->to_string();
            if (member == "this") {
                return fail(m->position(), "a base type");
            }
            if (m->is_function()) {
                if (member == "operator=") {
                    auto const& params = std::get<declaration_node::a_function>(m->type)->parameters->parameters;
                    if (params.size() == 2 && params[1]->declaration->identifier->to_string() == "that") {
                        if (params[1]->pass != passing_style::in || !copies_nothing_else(*m)) {
                            return fail(m->position(), "a copy or move that does more than copy");
                        }
                        continue;
                    }
                    if (t.constructor || params.empty() || params[0]->pass != passing_style::out) {
                        return fail(m->position(), "more than one constructor, or an assignment operator,");
                    }
                    t.constructor = m;
                }
                else if (!t.members.emplace(member, m).second) {
                    t.overloaded.insert(member);
                }
                continue;
            }
            if (!m->is_object()) {
                return fail(m->position(), "a nested type or alias");
            }
            auto const written = std::get<declaration_node::an_object>(m->type)->to_string();
            auto const type    = type_of(written);
            if (!type || type->kind == kind_of::unexpected) {
                return fail(m->position(), "the type '" + written + "'");
            }
            if (m->is_ghost) {
                return fail(m->position(), "a ghost data member");
            }
            auto const is_public = m->access == accessibility::public_;
            if (is_public && !t.invariants.empty()) {
                return fail(m->position(), "a public data member of a type with an invariant");
            }
            t.fields.push_back({ member, to_dafny_name(member), *type, m, is_public });
            t.type.has_view = t.type.has_view || type->kind == kind_of::view || type->has_view;
        }

        write_type(t);
        return &t;
    }

    static auto copies_nothing_else(declaration_node const& d)
        -> bool
    {
        return
            d.initializer
            && d.initializer->is_compound()
            && std::get<statement_node::compound>(d.initializer->statement)->statements.empty();
    }

    //  'datatype T = T(fields)', and with an invariant the values of it for
    //  which the invariant holds
    auto write_type(type_info& t)
        -> void
    {
        auto const name = t.type.own;
        auto       body = std::string{};
        for (auto const& f : t.fields) {
            body += (body.empty() ? "" : ", ") + f.name + ": " + f.type.name();
        }
        auto const raw = t.invariants.empty() ? name : name + "'raw";
        t.text.push_back({ t.decl->position(),
            "datatype " + raw + " = " + name + (body.empty() ? "" : "(" + body + ")") });

        if (t.invariants.empty()) {
            return;
        }

        auto const locals = std::exchange(scopes, {});
        scopes.emplace_back();
        for (auto const& f : t.fields) {
            scopes.back()[f.cpp2_name] = variable{ "this'." + f.name, f.type };
        }
        auto text = code{"type " + name + " = this': " + raw + " | "};
        auto first = true;
        for (auto const c : t.invariants) {
            if (!first) {
                text += " && ";
            }
            first = false;
            check_flags(*c);
            auto const v = expression(*c->condition, state::now);
            if (!v.type.is_bool) {
                refuse(c->position(), "a contract condition that is not bool");
            }
            text.mark_here(c->position(), note_of(*c));
            text += "(";
            text += v.text;
            text += ")";
        }
        text += " witness *";
        scopes = locals;
        t.text.push_back({ t.decl->position(), text });
    }

    //  'T(f, g)' from the fields' texts
    static auto construction(type_info const& t, std::vector<code> const& values, source_position pos)
        -> code
    {
        auto ret = code{};
        ret.mark_here(pos, "the invariant of " + t.type.own + " might not hold here");
        ret += t.type.own;
        if (!values.empty()) {
            ret += "(";
            for (auto i = 0u; i < values.size(); ++i) {
                if (i > 0) {
                    ret += ", ";
                }
                ret += values[i];
            }
            ret += ")";
        }
        return ret;
    }

    //  A field's initializer, read where nothing else is in sight
    auto initializer_of(field const& f)
        -> std::optional<code>
    {
        auto const& d = *f.decl;
        if (!d.initializer || !d.initializer->is_expression()) {
            return {};
        }
        auto const& e = *std::get<statement_node::expression>(d.initializer->statement)->expr;
        auto const locals = std::exchange(scopes, {});
        auto ret = std::optional<code>{};
        if (e.to_string() == "()") {
            if (auto const empty = empty_value(f.type)) {
                ret = code{*empty};
            }
        }
        else {
            ret = converted(expression(e, state::now), f.type, d.position());
        }
        scopes = locals;
        return ret;
    }

    //  'T()' of a type without a constructor
    auto default_of(type_info const& t)
        -> std::optional<code>
    {
        auto values = std::vector<code>{};
        for (auto const& f : t.fields) {
            auto v = initializer_of(f);
            if (!v) {
                return {};
            }
            values.push_back(*v);
        }
        return construction(t, values, t.decl->position());
    }

    //  The member of a type by name, translating a '==' one it first names
    auto find_member(type_info& t, std::string const& name)
        -> function const*
    {
        auto const key = full_name(*t.decl, "::") + "::" + name;
        if (auto f = functions.find(key); f != functions.end()) {
            return &f->second;
        }
        auto const m = name == "operator="
            ? t.constructor
            : t.members.contains(name) ? t.members.at(name) : nullptr;
        if (!m) {
            return {};
        }
        if (t.overloaded.contains(name)) {
            refuse(m->position(), "the overloaded member '" + name + "'");
            return {};
        }
        if (!m->is_constexpr && !m->is_trusted && !verified_types.contains(full_name(*t.decl, "::")) && name != "operator=") {
            return {};
        }
        return add_function(*m);
    }

    //  'T(arguments)' and 'T()'
    auto construct(type_info& t, expression_list_node const& list, source_position pos, state s)
        -> value
    {
        auto const& args = list.expressions;
        if (!t.constructor) {
            if (!args.empty()) {
                refuse(pos, "constructing " + t.type.own + " from arguments");
                return { "0", t.type };
            }
            if (auto v = default_of(t)) {
                return { *v, t.type };
            }
            refuse(pos, "constructing " + t.type.own + ", whose members don't all have a value");
            return { "0", t.type };
        }
        auto const f = find_member(t, "operator=");
        if (!f || args.size() != f->parameters.size()) {
            refuse(pos, "constructing " + t.type.own + " like this");
            return { "0", t.type };
        }
        auto ret = code{f->name};
        ret.mark_here(pos, "a precondition of the constructor of " + t.type.own + " might not hold here", f->cpp2_name);
        ret += "(";
        for (auto i = 0u; i < args.size(); ++i) {
            if (i > 0) {
                ret += ", ";
            }
            //  Not as an argument: the value made may keep what it views
            ret += converted(expression(*args[i].expr, s), f->parameters[i].var.type, pos);
        }
        ret += ")";
        return { ret, t.type };
    }

    auto type_named(dtype const& type)
        -> type_info*
    {
        for (auto& [name, t] : types) {
            if (t.type.own == type.own) {
                return &t;
            }
        }
        return {};
    }

    //  The type whose member is being written
    auto owner()
        -> type_info*
    {
        return current && !current->owner.empty() ? find_type(current->owner) : nullptr;
    }

    //  A call of a '==' member, which is an expression
    auto pure_member_call(
        function const&             f,
        code const*                 receiver,
        expression_list_node const& list,
        source_position             pos,
        state                       s
    )
        -> value
    {
        auto const& args = list.expressions;
        if (args.size() != f.parameters.size()) {
            refuse(pos, "a call of '" + f.cpp2_name + "' with that number of arguments");
            return { "0", f.result->var.type };
        }
        auto ret = code{f.name};
        ret.mark_here(pos, "a precondition of '" + f.cpp2_name + "' might not hold here", f.cpp2_name);
        ret += "(";
        auto first = true;
        if (f.has_this) {
            if (!receiver) {
                refuse(pos, "a call of '" + f.cpp2_name + "' without an object");
                return { "0", f.result->var.type };
            }
            ret += *receiver;
            first = false;
        }
        for (auto i = 0u; i < args.size(); ++i) {
            check_ghost_argument(args[i], f.parameters[i], pos);
            if (!first) {
                ret += ", ";
            }
            first = false;
            ret += converted(expression(*args[i].expr, s), f.parameters[i].var.type, pos, true);
        }
        ret += ")";
        return { ret, f.result->var.type };
    }

    //  'x.f', a field read from outside its type
    auto field_of(value const& on, std::string const& name, source_position pos)
        -> value
    {
        if (on.type.kind == kind_of::user) {
            if (auto const t = type_named(on.type)) {
                for (auto const& f : t->fields) {
                    if (f.cpp2_name != name) {
                        continue;
                    }
                    auto const mine = owner() == t;
                    if (!f.is_public && !mine) {
                        break;
                    }
                    auto ret = on.text;
                    ret += "." + f.name;
                    return { ret, f.type };
                }
            }
        }
        refuse(pos, "'." + name + "' on " + on.type.cpp2_name() + " here");
        return { "0", i32_type };
    }

    //  The namespace constant a name means, translating it the first time
    auto find_constant(std::string const& written_name)
        -> variable const*
    {
        auto const name = resolved(written_name, [this](std::string const& k) {
            return constants.contains(k) || constant_declarations.contains(k);
        });
        if (auto c = constants.find(name); c != constants.end()) {
            return &c->second;
        }
        auto const declared = constant_declarations.find(name);
        if (declared == constant_declarations.end()) {
            return {};
        }
        auto const& d = *declared->second;
        constant_declarations.erase(declared);      //  so it can't name itself
        auto const scope = entering(d);

        auto const& alias   = *std::get<declaration_node::an_alias>(d.type);
        auto const  written = alias.type_id ? alias.type_id->to_string() : std::string{"_"};
        auto        type    = to_type(written);
        if (written != "_" && (!type || !type->is_scalar()))
        {
            refuse(d.position(), "the constant '" + name + "'");
            return {};
        }

        //  Its value is read where no local or parameter is in sight
        auto const locals = std::exchange(scopes, {});
        auto const v = expression(
            *std::get<alias_node::an_object>(alias.initializer),
            state::now
        );
        scopes = locals;
        if (written == "_") {
            type = v.type;
        }

        auto const dafny = to_dafny_name(full_name(d, "'"));
        auto text = code{"const " + dafny + ": " + type->name() + " := "};
        text += converted(v, *type, d.position());
        constant_text.push_back({ d.position(), text });
        return &(constants[name] = variable{ dafny, *type });
    }

    //  The function a name calls, translating a '==' function it first names
    auto find_function(std::string const& written)
        -> function const*
    {
        if (lookup(written)) {
            return {};
        }
        auto const name = resolved(written, [this](std::string const& k) {
            return functions.contains(k) || pure_declarations.contains(k);
        });
        if (auto f = functions.find(name); f != functions.end()) {
            return &f->second;
        }
        auto const pure = pure_declarations.find(name);
        if (pure == pure_declarations.end()) {
            return {};
        }
        auto const decl = pure->second;
        pure_declarations.erase(pure);
        return add_function(*decl);
    }

    auto add_function(declaration_node const& decl)
        -> function const*
    {
        auto f = signature(decl);
        if (!f) {
            return {};
        }
        //  Constructors are sorted out by their type
        if (defined[f->cpp2_name] > 1 && !f->constructs()) {
            refuse(decl.position(), "the overloaded function '" + f->cpp2_name + "'");
            return {};
        }
        auto const name = f->cpp2_name;
        to_write.push_back({ name, decl.is_trusted });
        return &(functions[name] = std::move(*f));
    }

    //  The arguments of a call, converted to the parameters' types
    auto check_ghost_argument(expression_list_node::term const& arg, parameter const& p, source_position pos)
        -> void
    {
        if (arg.is_ghost != p.var.is_ghost) {
            refuse(pos, p.var.is_ghost
                ? "a ghost parameter's argument that isn't written 'ghost'"
                : "a 'ghost' argument for a parameter that isn't ghost");
        }
    }

    auto call_in_expression(postfix_expression_node const& n, state s)
        -> value
    {
        auto const& op   = n.ops.front();
        auto const  name = std::get<primary_expression_node::id_expression>(n.expr->expr)->to_string();
        auto const& args = op.expr_list->expressions;

        if (name == "cpp2::forall" || name == "cpp2::exists") {
            return quantifier(name == "cpp2::forall", n, s);
        }
        if (is_library_call(name)) {
            return library_call(name, n, s);
        }
        if (auto const t = owner(); t && !lookup(name) && t->members.contains(name)) {
            auto const f = find_member(*t, name);
            if (!f || f->what != kind::function) {
                refuse(op.op->position(), "a call of '" + name + "' inside an expression");
                return { "0", i32_type };
            }
            auto const self = lookup("this");
            auto const receiver = self ? code{self->name} : code{};
            return pure_member_call(*f, self ? &receiver : nullptr, *op.expr_list, op.op->position(), s);
        }
        if (auto const t = find_type(name); t && !lookup(name)) {
            return construct(*t, *op.expr_list, op.op->position(), s);
        }

        auto const f = find_function(name);
        if (!f || f->what != kind::function) {
            refuse(op.op->position(), "a call, member access or subscript inside an expression");
            return { "0", i32_type };
        }
        if (args.size() != f->parameters.size()) {
            refuse(op.op->position(), "a call of '" + f->cpp2_name + "' with that number of arguments");
            return { "0", f->result->var.type };
        }

        auto ret = code{f->name};
        ret.mark_here(op.op->position(), "a precondition of '" + f->cpp2_name + "' might not hold here", f->cpp2_name);
        ret += "(";
        for (auto i = 0u; i < args.size(); ++i) {
            auto const& p = f->parameters[i];
            check_ghost_argument(args[i], p, op.op->position());
            if (i > 0) {
                ret += ", ";
            }
            ret += converted(expression(*args[i].expr, s), p.var.type, op.op->position(), true);
        }
        ret += ")";
        return { ret, f->result->var.type };
    }

    //  'cpp2::forall(lo, hi, :(i) = b)', over [lo, hi)
    auto quantifier(bool for_all, postfix_expression_node const& n, state s)
        -> value
    {
        auto const  pos  = n.ops.front().op->position();
        auto const& args = n.ops.front().expr_list->expressions;
        auto const  fail = [&](std::string const& what) {
            refuse(pos, what);
            return value{ "false", bool_type };
        };

        if (args.size() != 3) {
            return fail("a quantifier without two bounds and a lambda");
        }
        auto lo = expression(*args[0].expr, s);
        auto hi = expression(*args[1].expr, s);
        if (!lo.type.is_integer() || !hi.type.is_integer()) {
            return fail("a quantifier's bound that isn't an integer");
        }

        auto const postfix = args[2].expr->expr->expr->get_postfix_expression_node();
        if (
            !postfix
            || !postfix->ops.empty()
            || postfix->expr->expr.index() != primary_expression_node::declaration
            )
        {
            return fail("a quantifier whose third argument isn't a lambda");
        }
        auto const& lambda = *std::get<primary_expression_node::declaration>(postfix->expr->expr);
        if (
            !lambda.is_function()
            || !lambda.initializer
            || !lambda.initializer->is_expression()
            )
        {
            return fail("a quantifier's lambda that isn't ':(i) = condition'");
        }
        auto const& params = std::get<declaration_node::a_function>(lambda.type)->parameters->parameters;
        if (params.size() != 1 || params.front()->pass != passing_style::in) {
            return fail("a quantifier's lambda without exactly one 'in' parameter");
        }

        auto const type = lo.type == hi.type ? lo.type : common_type(lo.type, hi.type);
        auto const& d   = *params.front()->declaration;
        auto const name = d.identifier->to_string();
        auto const written = std::get<declaration_node::an_object>(d.type)->to_string();
        if (written != "_" && to_type(written) != type) {
            return fail("a quantifier's parameter whose type isn't the bounds' " + type.name());
        }
        if (lookup(name)) {
            return fail("a quantifier's parameter that hides another '" + name + "'");
        }
        auto const bound = to_dafny_name(name);

        auto const from = converted(lo, type, pos);
        auto const to   = converted(hi, type, pos);

        scopes.emplace_back();
        scopes.back()[name] = { bound, type };
        auto const was_in_lambda = std::exchange(in_lambda, true);
        auto const body = expression(
            *std::get<statement_node::expression>(lambda.initializer->statement)->expr,
            s
        );
        in_lambda = was_in_lambda;
        scopes.pop_back();

        if (!body.type.is_bool) {
            return fail("a quantifier's condition that isn't bool");
        }

        auto ret = code{"("};
        ret.mark_here(pos, "quantifier");
        ret += std::string{for_all ? "forall " : "exists "} + bound + ": " + type.name() + " :: ";
        ret += from;
        ret += " <= " + bound + " < ";
        ret += to;
        ret += for_all ? " ==> " : " && ";
        ret += body.text;
        ret += ")";
        return { ret, bool_type };
    }

    auto expression(primary_expression_node const& n, state s)
        -> value
    {
        if (n.expr.index() == primary_expression_node::literal)
        {
            auto const& t = *std::get<primary_expression_node::literal>(n.expr)->get_token();
            if (t == "true" || t == "false") {
                return { code{t.to_string()}, bool_type };
            }
            if (t.type() == lexeme::FloatLiteral && t == "0.0") {
                return { code{"Double'Zero"}, dtype{ false, 64, true, kind_of::floating } };
            }
            if (t.type() == lexeme::CharacterLiteral) {
                auto const bytes = literal_bytes(t.to_string(), '\'');
                if (!bytes || bytes->size() != 1) {
                    refuse(t.position(), "the literal " + t.to_string());
                    return { "0", char_type };
                }
                return { code{std::to_string(bytes->front())}, char_type };
            }
            if (t.type() == lexeme::StringLiteral) {
                auto const bytes = literal_bytes(t.to_string(), '"');
                //  C++ stops at a zero byte, so one inside isn't what it says
                if (!bytes || std::ranges::find(*bytes, 0) != bytes->end()) {
                    refuse(t.position(), "the literal " + t.to_string());
                    return { "[]", literal_type };
                }
                auto ret = std::string{"["};
                for (auto const b : *bytes) {
                    ret += (ret.size() > 1 ? ", " : "") + std::to_string(b);
                }
                return { code{ret + "]"}, literal_type };
            }
            if (
                t.type() != lexeme::DecimalLiteral
                && t.type() != lexeme::HexadecimalLiteral
                && t.type() != lexeme::BinaryLiteral
                )
            {
                refuse(t.position(), "the literal '" + t.to_string() + "'");
                return { "0", i32_type };
            }
            return literal(t.to_string(), t.type(), t.position());
        }

        if (n.expr.index() == primary_expression_node::expression_list)
        {
            auto const& list = *std::get<primary_expression_node::expression_list>(n.expr);
            if (list.expressions.size() != 1 || list.expressions.front().pass != passing_style{}) {
                refuse(n.position(), "this parenthesized list");
                return { "0", i32_type };
            }
            return expression(*list.expressions.front().expr, s);
        }

        if (n.expr.index() == primary_expression_node::id_expression)
        {
            auto const name = std::get<primary_expression_node::id_expression>(n.expr)->to_string();
            if (name == "true" || name == "false") {
                return { code{name}, bool_type };
            }
            if (name == "std::nullopt") {
                return { code{"Opt'None"}, nothing_type };
            }
            auto const v = lookup(name);
            if (!v) {
                if (auto const colons = name.rfind("::"); colons != name.npos) {
                    auto const t = find_type(name.substr(0, colons));
                    auto const e = name.substr(colons + 2);
                    if (t && std::ranges::find(t->enumerators, e) != t->enumerators.end()) {
                        return { code{t->type.own + "." + to_dafny_name(e)}, t->type };
                    }
                }
                if (auto const c = find_constant(name)) {
                    return { code{c->name}, c->type };
                }
                refuse(n.position(), "'" + name + "', which is not a parameter or local of this function,");
                return { "0", i32_type };
            }
            if (s == state::on_entry) {
                if (!v->on_entry.empty()) {
                    return { code{v->on_entry}, v->type };
                }
                if (v->is_out) {
                    refuse(n.position(), "the value on entry of '" + name + "', which has none,");
                }
                return { code{v->is_inout ? v->name + "'in" : v->name}, v->type };
            }
            return { code{v->name}, v->type };
        }

        refuse(n.position(), "this expression");
        return { "0", i32_type };
    }


    //-------------------------------------------------------------------
    //  Contracts
    //
    auto check_flags(contract_node const& c)
        -> void
    {
        //  A flagged contract runs only when the flag is set, but a proof
        //  would assume it always
        if (!c.flags.empty()) {
            refuse(c.position(), "a contract with flags");
        }
    }

    auto note_of(contract_node const& c) const
        -> std::string
    {
        auto const kind = c.kind->to_string();
        auto ret = std::string{};
        if      (kind == "pre"      ) { ret = "precondition"; }
        else if (kind == "post"     ) { ret = "postcondition"; }
        else if (kind == "assert"   ) { ret = "assertion"; }
        else if (kind == "invariant") { ret = "loop invariant"; }
        else                          { ret = "termination measure"; }
        if (c.message) {
            ret += " " + c.message->to_string();
        }
        return ret;
    }

    auto condition(contract_node const& c, std::string const& keyword, state s)
        -> code
    {
        check_flags(c);
        auto const v = expression(*c.condition, s);
        if (!v.type.is_bool) {
            refuse(c.position(), "a contract condition that is not bool");
        }
        auto ret = code{keyword + " "};
        ret.mark_here(c.position(), note_of(c));
        ret += v.text;
        return ret;
    }

    auto measure(contract_node const& c)
        -> code
    {
        check_flags(c);
        auto ret = code{"decreases "};
        ret.mark_here(c.position(), note_of(c));
        ret += expression(*c.condition, state::now).text;
        for (auto const& m : c.measures) {
            ret += ", ";
            ret += expression(*m, state::now).text;
        }
        return ret;
    }


    //-------------------------------------------------------------------
    //  Calls: only as a whole statement, or as the whole value of an
    //  initializer, assignment or return
    //
    struct call {
        function const*                 callee;
        expression_list_node const*     arguments;
        source_position                 position;
        std::string                     receiver = {};  //  a member's object: a name or 'this'
    };

    //  The expression as one call of a named function, if it is that
    template<String Name, typename Term>
    auto as_call(binary_expression_node<Name, Term> const& n)
        -> std::optional<call>
    {
        if (!n.terms.empty()) {
            return {};
        }
        return as_call(*n.expr);
    }

    auto as_call(expression_node const& n)
        -> std::optional<call>
    {
        return as_call(*n.expr);
    }

    auto as_call(is_as_expression_node const& n)
        -> std::optional<call>
    {
        if (!n.ops.empty() || !n.expr->ops.empty()) {
            return {};
        }
        auto const& p = *n.expr->expr;

        //  'x.m(...)' of a member that isn't '=='
        if (
            p.ops.size() == 2
            && p.ops[0].op->type() == lexeme::Dot
            && p.ops[0].id_expr
            && p.ops[1].op->type() == lexeme::LeftParen
            && p.expr->expr.index() == primary_expression_node::id_expression
            )
        {
            auto const object = std::get<primary_expression_node::id_expression>(p.expr->expr)->to_string();
            auto const member = p.ops[0].id_expr->to_string();
            auto const v = lookup(object);
            auto t = static_cast<type_info*>(nullptr);
            if (object == "this") {
                t = owner();
            }
            else if (v && v->type.kind == kind_of::user) {
                t = type_named(v->type);
            }
            if (!t) {
                return {};      //  a member of a library type, an expression
            }
            auto const f = find_member(*t, member);
            if (!f) {
                refuse(p.position(), "a call of the unverified member '" + member + "'");
                return call{ nullptr, nullptr, p.position() };
            }
            if (f->what == kind::function) {
                return {};
            }
            return call{ f, p.ops[1].expr_list.get(), p.ops[1].op->position(), object };
        }

        if (
            p.ops.size() != 1
            || p.ops.front().op->type() != lexeme::LeftParen
            || p.expr->expr.index() != primary_expression_node::id_expression
            )
        {
            return {};
        }
        auto const name = std::get<primary_expression_node::id_expression>(p.expr->expr)->to_string();
        if (is_library_call(name)) {
            return {};
        }
        if (auto const t = owner(); t && !lookup(name) && t->members.contains(name)) {
            auto const f = find_member(*t, name);
            if (!f) {
                refuse(p.position(), "a call of the unverified member '" + name + "'");
                return call{ nullptr, nullptr, p.position() };
            }
            if (f->what == kind::function) {
                return {};
            }
            return call{ f, p.ops.front().expr_list.get(), p.ops.front().op->position(), f->has_this ? "this" : "" };
        }
        if (find_type(name) && !lookup(name)) {
            return {};          //  a value being made
        }
        auto const f = find_function(name);
        if (!f) {
            refuse(p.position(), "a call of the unverified function '" + name + "'");
            return call{ nullptr, nullptr, p.position() };
        }
        if (f->what == kind::function) {
            return {};      //  an expression, like any other
        }
        return call{ f, p.ops.front().expr_list.get(), p.ops.front().op->position() };
    }

    //  Writes the call, putting its result in 'result' if the callee has one
    auto write_call(call const& c, std::string result)
        -> void
    {
        if (!c.callee) {
            return;     //  already refused
        }

        auto const& f    = *c.callee;
        auto const& args = c.arguments->expressions;
        if (args.size() != f.parameters.size()) {
            refuse(c.position, "a call of '" + f.cpp2_name + "' with that number of arguments");
            return;
        }

        if (f.what == kind::method && ghost_context) {
            refuse(c.position, "a call of '" + f.cpp2_name + "' from ghost code");
            return;
        }

        auto inputs  = std::vector<code>{};
        auto outputs = std::vector<std::string>{};

        //  The object a member is called on, which it may change
        auto changed  = std::set<std::string>{};
        auto new_this = std::string{};
        if (f.has_this)
        {
            auto const v = lookup(c.receiver);
            if (!v) {
                refuse(c.position, "a call of '" + f.cpp2_name + "' on this");
                return;
            }
            auto self = code{};
            self.mark_here(c.position, "the invariant of " + f.owner + " might not hold at this call");
            self += v->name;
            inputs.push_back(self);
            if (f.changes_this())
            {
                if (c.receiver == "this") {
                    auto const t = owner();
                    if (!current->changes_this() || !t) {
                        refuse(c.position, "a member that changes this, called from one that doesn't,");
                        return;
                    }
                    new_this = "this'" + std::to_string(++temps);
                    write("var " + new_this + ": " + v->type.name() + ";");
                    outputs.push_back(new_this);
                    changed.insert("this");
                    for (auto const& x : t->fields) {
                        changed.insert(x.cpp2_name);
                    }
                }
                else {
                    if (!v->writable) {
                        refuse(c.position, "a member that changes an object that can't be changed");
                        return;
                    }
                    outputs.push_back(v->name);
                    changed.insert(c.receiver);
                }
            }
        }

        for (auto i = 0u; i < args.size(); ++i)
        {
            auto const& p    = f.parameters[i];
            auto const& arg  = *args[i].expr;

            check_ghost_argument(args[i], p, c.position);
            if (p.pass == passing_style::in) {
                inputs.push_back(converted(expression(arg, state::now), p.var.type, c.position, true));
                continue;
            }

            auto const v = lookup(arg.to_string());
            if (!v || !v->writable || v->type != p.var.type) {
                refuse(c.position, "an '" + std::string{to_string_view(p.pass)} + "' argument that is not a local variable of the parameter's type");
                continue;
            }
            for (auto const& o : outputs) {
                if (o == v->name) {
                    refuse(c.position, "one variable passed twice to '" + f.cpp2_name + "'");
                }
            }
            outputs.push_back(v->name);
            if (p.pass == passing_style::inout) {
                inputs.push_back(code{v->name});
            }
        }

        //  A value passed by reference, or viewed, must not change during
        //  the call: the callee is proved as if it couldn't
        for (auto i = 0u; i < args.size(); ++i) {
            if (f.parameters[i].pass != passing_style::in) {
                changed.insert(args[i].expr->to_string());
            }
        }
        for (auto i = 0u; i < args.size(); ++i)
        {
            if (f.parameters[i].pass != passing_style::in || f.parameters[i].var.type.is_scalar()) {
                continue;
            }
            auto names = identifier_finder{};
            args[i].expr->visit(names, 0);
            for (auto const t : names.found) {
                if (changed.contains(t->to_string())) {
                    refuse(c.position, "'" + t->to_string() + "' passed to be changed while another argument of '" + f.cpp2_name + "' refers to it");
                }
            }
        }

        if (f.result) {
            if (result.empty()) {
                result = "ignored'" + std::to_string(++temps);
                write("var " + result + ": " + f.result->var.type.name() + ";");
            }
            outputs.push_back(result);
        }

        auto text = code{};
        for (auto const& o : outputs) {
            text += text.text.empty() ? o : ", " + o;
        }
        if (!outputs.empty()) {
            text += " := ";
        }
        text += f.name;
        text.mark_here(c.position, "a precondition of '" + f.cpp2_name + "' might not hold here", f.cpp2_name);
        text += "(";
        for (auto i = 0u; i < inputs.size(); ++i) {
            if (i > 0) {
                text += ", ";
            }
            text += inputs[i];
        }
        text += ");";
        write(c.position, text);

        if (!new_this.empty()) {
            for (auto const& x : owner()->fields) {
                write(x.name + " := " + new_this + "." + x.name + ";");
            }
        }
    }

    //  What '()' makes of a modeled type
    auto empty_value(dtype const& type)
        -> std::optional<std::string>
    {
        if (type.kind == kind_of::enumeration || type.kind == kind_of::user) {
            auto const t = type_named(type);
            if (t && type.kind == kind_of::enumeration && !t->enumerators.empty()) {
                return type.own + "." + to_dafny_name(t->enumerators.front());
            }
            if (t && !t->constructor) {
                if (auto const v = default_of(*t)) {
                    return v->text;
                }
            }
            else if (t) {
                if (auto const f = find_member(*t, "operator="); f && f->parameters.empty()) {
                    return f->name + "()";
                }
            }
            return {};
        }
        if (type.kind == kind_of::string || type.kind == kind_of::view || type.kind == kind_of::vector) {
            return "[]";
        }
        if (type.kind == kind_of::optional) {
            return "Opt'None";
        }
        return {};
    }

    //  'target := value;', where the value may be a call
    template<typename Node>
    auto assign(std::string const& target, dtype type, Node const& from, source_position pos)
        -> void
    {
        if (from.to_string() == "()") {
            if (auto const empty = empty_value(type)) {
                write(pos, target + " := " + *empty + ";");
            }
            else {
                refuse(pos, "'()' for " + type.cpp2_name());
            }
            return;
        }
        if (auto const c = as_call(from))
        {
            if (c->callee && c->callee->result && c->callee->result->var.type == type) {
                write_call(*c, target);
            }
            else if (c->callee && c->callee->result) {
                //  Into a variable of its own type, then converted
                auto const from_type = c->callee->result->var.type;
                auto const held = "result'" + std::to_string(++temps);
                write("var " + held + ": " + from_type.name() + ";");
                write_call(*c, held);
                write(pos, target + " := " + converted({ code{held}, from_type }, type, pos) + ";");
            }
            else if (c->callee) {
                refuse(pos, "a call without a result as a value");
            }
            return;
        }
        auto const v = expression(from, state::now);
        write(pos, target + " := " + converted(v, type, pos) + ";");
    }


    //-------------------------------------------------------------------
    //  Statements
    //
    auto declaration(declaration_node const& n)
        -> void
    {
        auto const pos = n.position();
        if (
            n.type.index() != declaration_node::an_object
            || !n.identifier
            )
        {
            refuse(pos, "this local declaration");
            return;
        }

        auto const  name    = n.identifier->to_string();
        auto const& type_id = *std::get<declaration_node::an_object>(n.type);
        auto const  deduced = type_id.to_string() == "_";
        auto        type    = type_of(type_id.to_string());
        if (!deduced && !type) {
            refuse(pos, "the type '" + type_id.to_string() + "'");
            return;
        }

        auto const dafny = to_dafny_name(name);
        //  Always written out, since Dafny makes a local ghost by itself
        //  when its initializer is
        auto const var = std::string{ n.is_ghost && !is_ghost_function() ? "ghost var " : "var " };
        auto const was_ghost = ghost_context;
        ghost_context = ghost_context || n.is_ghost;
        auto const restore = finally([&]{ ghost_context = was_ghost; });
        if (lookup(name)) {
            refuse(pos, "a local that hides another '" + name + "'");
            return;
        }

        if (!n.initializer)
        {
            if (deduced) {
                refuse(pos, "a local without a type or an initializer");
                return;
            }
            scopes.back()[name] = { dafny, *type, true, false, false, n.is_ghost };
            write(pos, var + dafny + ": " + type->name() + ";");
            return;
        }

        if (!n.initializer->is_expression()) {
            refuse(pos, "this initializer");
            return;
        }
        auto const& e = *std::get<statement_node::expression>(n.initializer->statement)->expr;

        if (e.to_string() == "()")
        {
            auto const empty = deduced ? std::nullopt : empty_value(*type);
            if (!empty) {
                refuse(pos, "'()' for this local");
                return;
            }
            write(pos, var + dafny + ": " + type->name() + " := " + *empty + ";");
        }
        else if (auto const c = as_call(e))
        {
            if (!c->callee) {
                return;
            }
            if (!c->callee->result) {
                refuse(pos, "a variable initialized from a function without a result");
                return;
            }
            if (deduced) {
                type = c->callee->result->var.type;
            }
            write(var + dafny + ": " + type->name() + ";");
            assign(dafny, *type, e, pos);
        }
        else
        {
            auto v = expression(e, state::now);
            if (deduced) {
                type = v.type;
                if (
                    type->kind == kind_of::literal
                    || type->kind == kind_of::nothing
                    || type->kind == kind_of::unexpected
                    )
                {
                    refuse(pos, "a local whose type is deduced from " + type->cpp2_name());
                }
            }
            write(pos, var + dafny + ": " + type->name() + " := " + converted(v, *type, pos) + ";");
        }
        scopes.back()[name] = { dafny, *type, true, false, false, n.is_ghost };
    }

    //  An assignment, '++', '--' or call written as a statement
    auto simple_statement(assignment_expression_node const& n)
        -> void
    {
        auto const pos = n.expr->position();

        if (n.terms.empty())
        {
            if (push_back(*n.expr)) {
                return;
            }
            if (auto const c = as_call(*n.expr)) {
                write_call(*c, {});
                return;
            }
            if (step(*n.expr)) {
                return;
            }
            refuse(pos, "this statement");
            return;
        }

        if (n.terms.size() != 1) {
            refuse(pos, "a chain of assignments");
            return;
        }

        auto const& term   = n.terms.front();
        auto const  op     = term.op->to_string();
        auto const  target = n.expr->to_string();

        //  '_ = f();' discards a result
        if (target == "_" && op == "=") {
            if (auto const c = as_call(*term.expr)) {
                write_call(*c, {});
            }
            else {
                //  What it discards must still hold up
                auto const v = expression(*term.expr, state::now);
                auto const name = "ignored'" + std::to_string(++temps);
                write(pos, "var " + name + " := " + v.text + ";");
            }
            return;
        }

        auto const v = lookup(target);
        if (!v || !v->writable) {
            refuse(pos, "an assignment to anything but a local, 'inout' or 'out' variable");
            return;
        }

        auto const was_ghost = ghost_context;
        ghost_context = ghost_context || v->is_ghost;
        auto const restore = finally([&]{ ghost_context = was_ghost; });

        if (op == "=") {
            assign(v->name, v->type, *term.expr, term.op->position());
            return;
        }

        if (op == "+=" && v->type.kind == kind_of::string) {
            if (!can_add_to(*v, term.op->position())) {
                return;
            }
            auto added = expression(*term.expr, state::now);
            if (added.type.kind == kind_of::character) {
                auto one = code{"["};
                one += added.text;
                one += "]";
                added = { one, string_type };
            }
            if (!added.type.is_chars()) {
                refuse(term.op->position(), "'+=' of " + added.type.cpp2_name());
            }
            auto text = code{v->name + " := Append'Str(" + v->name + ", "};
            text += added.text;
            text += ");";
            write(term.op->position(), text);
            return;
        }

        static auto const compound = std::set<std::string>{ "+=", "-=", "*=", "/=", "%=" };
        if (!compound.contains(op)) {
            refuse(term.op->position(), "the operator '" + op + "'");
            return;
        }
        auto const result = operation(
            op.substr(0, 1),
            { code{v->name}, v->type },
            expression(*term.expr, state::now),
            term.op->position()
        );
        write(pos, v->name + " := " + converted(result, v->type, term.op->position()) + ";");
    }

    //  Adding to a string or vector may throw, so it is only for code that
    //  runs: the model's promise would be false in ghost code
    auto can_add_to(variable const& v, source_position pos)
        -> bool
    {
        if (!v.writable) {
            refuse(pos, "adding to anything but a local, 'inout' or 'out' variable");
            return false;
        }
        if (ghost_context || v.is_ghost || (current && current->what == kind::function)) {
            refuse(pos, "adding to a string or vector in ghost code or a '==' function");
            return false;
        }
        return true;
    }

    //  'x.push_back(e);'
    auto push_back(logical_or_expression_node const& n)
        -> bool
    {
        auto const p = n.get_postfix_expression_node();
        if (
            !p
            || p->ops.size() != 2
            || p->ops[0].op->type() != lexeme::Dot
            || !p->ops[0].id_expr
            || p->ops[0].id_expr->to_string() != "push_back"
            || p->ops[1].op->type() != lexeme::LeftParen
            || p->expr->expr.index() != primary_expression_node::id_expression
            )
        {
            return false;
        }
        auto const  pos  = p->ops[1].op->position();
        auto const  name = std::get<primary_expression_node::id_expression>(p->expr->expr)->to_string();
        auto const  v    = lookup(name);
        auto const& args = p->ops[1].expr_list->expressions;

        if (
            !v
            || (v->type.kind != kind_of::string && v->type.kind != kind_of::vector)
            || args.size() != 1
            )
        {
            refuse(pos, "this 'push_back'");
            return true;
        }
        if (!can_add_to(*v, pos)) {
            return true;
        }
        auto const is_string = v->type.kind == kind_of::string;
        auto const element   = is_string ? char_type : v->type.args[0];

        auto text = code{v->name + " := " + (is_string ? "PushBack'Str" : "PushBack'Vec") + "(" + v->name + ", "};
        text += converted(expression(*args.front().expr, state::now), element, pos);
        text += ");";
        write(pos, text);
        return true;
    }

    //  'x++' and 'x--'
    auto step(logical_or_expression_node const& n)
        -> bool
    {
        auto const text = n.to_string();
        if (!text.ends_with("++") && !text.ends_with("--")) {
            return false;
        }
        auto const v = lookup(text.substr(0, text.size() - 2));
        if (!v || !v->writable) {
            return false;
        }
        auto const result = operation(
            text.substr(text.size() - 1),
            { code{v->name}, v->type },
            { code{"1"}, i32_type, true },
            n.position()
        );
        write(n.position(), v->name + " := " + converted(result, v->type, n.position()) + ";");
        return true;
    }

    auto block(compound_statement_node const& n)
        -> void
    {
        if (!n.handlers.empty()) {
            refuse(n.position(), "'catch'");
        }
        scopes.emplace_back();
        ++indent;
        for (auto const& s : n.statements) {
            statement(*s);
        }
        --indent;
        scopes.pop_back();
    }

    auto braced(compound_statement_node const& n)
        -> void
    {
        write("{");
        block(n);
        write("}");
    }

    auto selection(selection_statement_node const& n)
        -> void
    {
        if (n.is_constexpr) {
            refuse(n.position(), "'if constexpr'");
        }
        auto const c = expression(*n.expression, state::now);
        if (!c.type.is_bool) {
            refuse(n.position(), "a condition that is not bool");
        }
        write(n.position(), "if " + c.text);
        braced(*n.true_branch);
        if (n.false_branch && n.has_source_false_branch) {
            write("else");
            braced(*n.false_branch);
        }
    }

    auto iteration(iteration_statement_node const& n)
        -> void
    {
        if (!n.is_while() || n.label) {
            refuse(n.position(), n.label ? "a labeled loop" : "a '" + n.identifier->to_string() + "' loop");
            return;
        }

        auto const c = expression(*n.condition, state::now);
        if (!c.type.is_bool) {
            refuse(n.position(), "a condition that is not bool");
        }
        write(n.position(), "while " + c.text);
        ++indent;
        for (auto const& contract : n.contracts) {
            if (*contract->kind == "invariant") {
                write(condition(*contract, "invariant", state::now));
            }
            else {
                write(measure(*contract));
            }
        }
        --indent;
        write("{");
        auto continues = continue_finder{};
        n.statements->visit(continues, 0);
        if (n.next_expression && continues.found)
        {
            //  The body is a block that 'continue' leaves, so 'next' still runs
            auto const label = "body'" + std::to_string(++temps);
            ++indent;
            write("label " + label + ": {");
            loops.push_back("break " + label + ";");
            block(*n.statements);
            loops.pop_back();
            write("}");
            simple_statement(*n.next_expression);
            --indent;
        }
        else {
            loops.push_back("continue;");
            block(*n.statements);
            loops.pop_back();
            if (n.next_expression) {
                ++indent;
                simple_statement(*n.next_expression);
                --indent;
            }
        }
        write("}");
    }

    auto return_statement(return_statement_node const& n)
        -> void
    {
        auto const pos = n.position();
        if (!n.expression) {
            if (at_return) {
                write(at_return());
            }
            write(pos, "return;");
            return;
        }
        if (!current->result) {
            refuse(pos, "this 'return'");
            return;
        }
        assign(current->result->var.name, current->result->var.type, *n.expression, pos);
        if (at_return) {
            write(at_return());
        }
        write(pos, "return;");
    }

    auto statement(statement_node const& n)
        -> void
    {
        if (n.parameters) {
            refuse(n.position(), "a statement with parameters");
            return;
        }

        switch (n.statement.index()) {
        break;case statement_node::expression:
            simple_statement(*std::get<statement_node::expression>(n.statement)->expr->expr);
        break;case statement_node::compound:
            braced(*std::get<statement_node::compound>(n.statement));
        break;case statement_node::selection:
            selection(*std::get<statement_node::selection>(n.statement));
        break;case statement_node::declaration:
            declaration(*std::get<statement_node::declaration>(n.statement));
        break;case statement_node::return_:
            return_statement(*std::get<statement_node::return_>(n.statement));
        break;case statement_node::iteration:
            iteration(*std::get<statement_node::iteration>(n.statement));
        break;case statement_node::jump: {
            auto const& j = *std::get<statement_node::jump>(n.statement);
            if (j.label || loops.empty()) {
                refuse(n.position(), j.label ? "a labeled jump" : "this jump");
            }
            else if (*j.keyword == "break") {
                write(n.position(), "break;");
            }
            else {
                write(n.position(), loops.back());
            }
        }
        break;case statement_node::contract: {
            auto const& c = *std::get<statement_node::contract>(n.statement);
            write(c.position(), condition(c, "assert", state::now) + ";", note_of(c));
        }
        break;default:
            //  The default is a refusal, never leaving something out
            refuse(n.position(), "this statement");
        }
    }


    //-------------------------------------------------------------------
    //  The body of a '==' function is one Dafny expression, so only what
    //  can be written as one is allowed
    //
    auto is_ghost_function() const
        -> bool
    {
        return current && current->decl->is_ghost;
    }

    auto pure_statements(
        std::vector<statement_node const*> const& list,
        std::size_t                               from,
        source_position                           end
    )
        -> void
    {
        if (from == list.size()) {
            refuse(end, "a '==' function with a path that doesn't 'return'");
            return;
        }
        auto const& n = *list[from];
        if (n.parameters) {
            refuse(n.position(), "a statement with parameters");
            return;
        }
        auto const last = from + 1 == list.size();

        switch (n.statement.index()) {
        break;case statement_node::declaration:
            declaration(*std::get<statement_node::declaration>(n.statement));
            pure_statements(list, from + 1, end);
        break;case statement_node::contract:
            statement(n);
            pure_statements(list, from + 1, end);
        break;case statement_node::expression: {
            auto const& e = *std::get<statement_node::expression>(n.statement)->expr->expr;
            auto const  c = e.terms.empty() ? as_call(*e.expr) : std::nullopt;
            if (!c || (c->callee && c->callee->what != kind::lemma)) {
                refuse(n.position(), "this statement in a '==' function");
                return;
            }
            write_call(*c, {});
            pure_statements(list, from + 1, end);
        }
        break;case statement_node::return_: {
            auto const& r = *std::get<statement_node::return_>(n.statement);
            if (!r.expression || !last) {
                refuse(n.position(), r.expression ? "code after 'return'" : "a 'return' without a value");
                return;
            }
            auto const v = expression(*r.expression, state::now);
            write(n.position(), converted(v, current->result->var.type, n.position()));
        }
        break;case statement_node::selection: {
            auto const& s = *std::get<statement_node::selection>(n.statement);
            auto const has_else = s.false_branch && s.has_source_false_branch;
            if (s.is_constexpr || (has_else && !last)) {
                refuse(n.position(), s.is_constexpr ? "'if constexpr'" : "code after 'if' with 'else' in a '==' function");
                return;
            }
            auto const c = expression(*s.expression, state::now);
            if (!c.type.is_bool) {
                refuse(n.position(), "a condition that is not bool");
            }
            write(n.position(), "if " + c.text);
            write("then");
            pure_block(*s.true_branch);
            write("else");
            if (has_else) {
                pure_block(*s.false_branch);
            }
            else {
                ++indent;
                pure_statements(list, from + 1, end);
                --indent;
            }
        }
        break;default:
            refuse(n.position(), "this statement in a '==' function");
        }
    }

    auto pure_block(compound_statement_node const& n)
        -> void
    {
        auto list = std::vector<statement_node const*>{};
        for (auto const& s : n.statements) {
            list.push_back(s.get());
        }
        scopes.emplace_back();
        ++indent;
        pure_statements(list, 0, n.close_brace);
        --indent;
        scopes.pop_back();
    }


    //-------------------------------------------------------------------
    //  Functions
    //
    auto full_name(declaration_node const& n, std::string const& separator) const
        -> std::string
    {
        auto ret = n.identifier->to_string();
        for (auto p = n.parent_declaration; p && p->identifier; p = p->parent_declaration) {
            ret = p->identifier->to_string() + separator + ret;
        }
        return ret;
    }

    auto to_parameter(parameter_declaration_node const& p, passing_style pass)
        -> std::optional<parameter>
    {
        auto const& d    = *p.declaration;
        auto const  name = d.identifier->to_string();
        if (d.type.index() != declaration_node::an_object) {
            refuse(p.pos, "the parameter '" + name + "'");
            return {};
        }
        auto const type_name = std::get<declaration_node::an_object>(d.type)->to_string();
        auto const type      = type_of(type_name);
        if (!type) {
            refuse(p.pos, type_name == "_" ? "a parameter without a type" : "the type '" + type_name + "'");
            return {};
        }
        auto const writable = pass == passing_style::inout || pass == passing_style::out;
        if (writable && type->kind == kind_of::view) {
            refuse(p.pos, "a view that can be changed");
            return {};
        }
        return parameter{
            name,
            { to_dafny_name(name), *type, writable, pass == passing_style::inout, pass == passing_style::out, d.is_ghost },
            pass
        };
    }

    auto signature(declaration_node const& n)
        -> std::optional<function>
    {
        auto const  pos  = n.position();
        auto const& type = *std::get<declaration_node::a_function>(n.type);
        auto const  before = failed();
        auto const  scope = entering(n);

        if (!n.identifier) {
            refuse(pos, "a function expression");
            return {};
        }
        auto const member = n.parent_declaration && n.parent_declaration->is_type();
        for (auto p = member ? n.parent_declaration->parent_declaration : n.parent_declaration; p; p = p->parent_declaration) {
            if (p->type.index() != declaration_node::a_namespace) {
                refuse(pos, "a function inside another function or a nested type");
                return {};
            }
        }
        if (member && (n.is_ghost || !find_type(full_name(*n.parent_declaration, "::")))) {
            refuse(pos, n.is_ghost ? "a ghost member" : "a member of this type");
            return {};
        }
        if (n.template_parameters || n.requires_clause_expression) { refuse(pos, "a template"); }
        if (type.throws)            { refuse(pos, "a 'throws' function"); }
        if (type.coroutine_keyword) { refuse(pos, "a coroutine"); }
        auto f = function{};
        f.what      = n.is_constexpr ? kind::function : n.is_ghost ? kind::lemma : kind::method;
        f.decl      = &n;
        f.cpp2_name = full_name(n, "::");
        f.name      = to_dafny_name(n.identifier->to_string());
        if (n.parent_declaration) {
            f.name = full_name(n, "'");
        }
        if (member) {
            f.owner = full_name(*n.parent_declaration, "::");
            f.name  = find_type(f.owner)->type.own + "'" + to_dafny_name(n.identifier->to_string());
            if (n.has_name("operator=")) {
                f.name = find_type(f.owner)->type.own + "'new";
                f.what = kind::function;
            }
        }

        for (auto const& p : type.parameters->parameters)
        {
            if (member && p->declaration->identifier->to_string() == "this") {
                f.has_this  = true;
                f.this_pass = p->pass;
                if (
                    (p->pass != passing_style::in && p->pass != passing_style::inout && p->pass != passing_style::out)
                    || (p->pass == passing_style::out) != n.has_name("operator=")
                    || (p->pass != passing_style::in && f.what == kind::function && !n.has_name("operator="))
                    )
                {
                    refuse(p->pos, "'this' passed like this");
                }
                continue;
            }
            if (
                p->pass != passing_style::in
                && p->pass != passing_style::inout
                && p->pass != passing_style::out
                )
            {
                refuse(p->pos, "a '" + std::string{to_string_view(p->pass)} + "' parameter");
                continue;
            }
            if (f.what == kind::function && p->pass != passing_style::in) {
                refuse(p->pos, "an 'inout' or 'out' parameter of a '==' function");
                continue;
            }
            if (auto q = to_parameter(*p, p->pass)) {
                f.parameters.push_back(std::move(*q));
            }
        }

        if (auto const id = std::get_if<function_type_node::id>(&type.returns))
        {
            auto const type_name = id->type->to_string();
            auto const t = type_of(type_name);
            if (!t || t->kind == kind_of::view || t->has_view || id->pass != passing_style::move) {
                refuse(pos, "the return type '" + type_name + "'");
            }
            else {
                f.result = parameter{ "", { "result'", *t, true, false, true }, passing_style::out };
            }
        }
        else if (auto const list = std::get_if<function_type_node::list>(&type.returns))
        {
            if ((*list)->parameters.size() != 1) {
                refuse(pos, "several return values");
            }
            else {
                f.result = to_parameter(*(*list)->parameters.front(), passing_style::out);
            }
        }

        if (f.constructs()) {
            f.result = parameter{ "", { "result'", find_type(f.owner)->type, true, false, true }, passing_style::out };
        }
        else if (f.what == kind::function)
        {
            if (!f.result || !f.result->cpp2_name.empty()) {
                refuse(pos, "a '==' function without a single unnamed result");
            }
            //  A contract that calls the function would recurse when checked
            //  as the program runs, so it has to be for the proof only
            for (auto const& c : type.contracts) {
                auto names = identifier_finder{};
                c->condition->visit(names, 0);
                for (auto const t : names.found) {
                    if (*t == n.identifier->to_string() && *c->kind != "decreases" && !c->is_proof()) {
                        refuse(c->position(), "a contract that calls its own function and isn't 'proof'");
                        break;
                    }
                }
            }
        }

        if (failed() != before) {
            return {};
        }
        return f;
    }

    auto write_function(function const& f, bool is_trusted)
        -> void
    {
        auto const& n    = *f.decl;
        auto const& type = *std::get<declaration_node::a_function>(n.type);
        auto const  pos  = n.position();

        current = &f;
        temps   = 0;
        auto const scope = entering(n);
        ghost_context = f.what == kind::lemma || n.is_ghost;
        scopes.assign(1, {});
        for (auto const& p : f.parameters) {
            scopes.back()[p.cpp2_name] = p.var;
        }
        auto const self = f.owner.empty() ? nullptr : find_type(f.owner);

        //  How the fields and 'this' are written, in turn: in a
        //  precondition, in the other contracts, and in the body
        auto const see_fields = [&](std::string const& now, bool in_body) {
            if (!self || !f.has_this) {
                return;
            }
            auto values = std::vector<code>{};
            for (auto const& x : self->fields) {
                if (std::ranges::any_of(f.parameters, [&](auto const& p) { return p.cpp2_name == x.cpp2_name; })) {
                    refuse(pos, "a parameter named like the data member '" + x.cpp2_name + "'");
                }
                auto v = variable{ now.empty() ? x.name : now + "." + x.name, x.type };
                v.writable = in_body && (f.changes_this() || f.constructs());
                v.on_entry = f.changes_this() ? "this'in." + x.name : "";
                scopes.front()[x.cpp2_name] = v;
                values.push_back(code{x.name});
            }
            auto me = variable{ now, self->type };
            if (now.empty()) {
                me.name = construction(*self, values, pos).text;
            }
            me.on_entry = f.changes_this() ? "this'in" : "";
            scopes.front()["this"] = me;
        };
        auto const reassemble = [&]() -> code {
            auto values = std::vector<code>{};
            for (auto const& x : self->fields) {
                values.push_back(code{x.name});
            }
            auto ret = code{"this' := "};
            ret += construction(*self, values, pos);
            ret += ";";
            return ret;
        };
        auto const before_return = f.changes_this() ? reassemble : std::function<code()>{};
        at_return = before_return;

        auto inputs  = std::string{};
        auto outputs = std::string{};
        auto const add = [](std::string& to, std::string const& name, dtype t) {
            to += (to.empty() ? "" : ", ") + name + ": " + t.name();
        };
        if (f.has_this && !f.constructs()) {
            add(inputs, f.changes_this() ? "this'in" : "this'", self->type);
            if (f.changes_this()) {
                add(outputs, "this'", self->type);
            }
        }
        for (auto const& p : f.parameters) {
            if (p.pass == passing_style::in) {
                add(inputs, (p.var.is_ghost && !n.is_ghost ? "ghost " : "") + p.var.name, p.var.type);
                continue;
            }
            if (p.pass == passing_style::inout) {
                add(inputs, p.var.name + "'in", p.var.type);
            }
            add(outputs, p.var.name, p.var.type);
        }
        if (f.result) {
            add(outputs, f.result->var.name, f.result->var.type);
        }

        auto keyword = std::string{
            f.what == kind::lemma ? "lemma"
            : f.what == kind::method ? "method"
            : n.is_ghost ? "ghost function" : "function"
        };
        if (is_trusted) {
            keyword += " {:axiom}";
        }
        auto head = keyword + " " + f.name + "(" + inputs + ")";
        if (f.what == kind::function) {
            head += ": " + f.result->var.type.name();
        }
        else if (!outputs.empty()) {
            head += " returns (" + outputs + ")";
        }
        write(pos, head);

        ++indent;

        //  In a precondition, an 'inout' parameter is its value on entry
        see_fields(f.changes_this() ? "this'in" : "this'", false);
        for (auto const& c : type.contracts) {
            if (*c->kind == "pre") {
                write(condition(*c, "requires", state::on_entry));
            }
        }

        if (f.result && !f.result->cpp2_name.empty()) {
            scopes.back()[f.result->cpp2_name] = f.result->var;
        }
        auto const made = f.constructs() ? f.name + "(" + parameter_names(f) + ")" : std::string{};
        for (auto const& c : type.contracts) {
            if (*c->kind == "post") {
                see_fields(f.constructs() ? made : "this'", false);
                write(condition(*c, "ensures", state::now));
            }
            else if (*c->kind == "decreases") {
                see_fields(f.changes_this() ? "this'in" : "this'", false);
                write(measure(*c));
            }
        }

        --indent;

        if (is_trusted) {
            out.trusted.push_back(f.cpp2_name);
            return;
        }

        write("{");
        ++indent;
        if (f.constructs()) {
            see_fields("", true);
            write_constructor(f, *self);
            out.verified.push_back(f.cpp2_name);
            return;
        }
        see_fields(f.changes_this() ? "" : "this'", true);
        if (f.changes_this()) {
            for (auto const& x : self->fields) {
                write("var " + x.name + ": " + x.type.name() + " := this'in." + x.name + ";");
            }
        }
        if (f.what == kind::function) {
            write_pure_body(f);
            out.verified.push_back(f.cpp2_name);
            return;
        }
        for (auto const& p : f.parameters) {
            if (p.pass == passing_style::inout) {
                write(p.var.name + " := " + p.var.name + "'in;");
            }
        }

        auto const& body = n.initializer;
        if (!body) {
            refuse(pos, "a function without a body");
        }
        else
        {
            //  A named result's initializer
            if (auto const list = std::get_if<function_type_node::list>(&type.returns)) {
                auto const& d = *(*list)->parameters.front()->declaration;
                if (d.initializer && d.initializer->is_expression()) {
                    assign(
                        f.result->var.name,
                        f.result->var.type,
                        *std::get<statement_node::expression>(d.initializer->statement)->expr,
                        d.position()
                    );
                }
            }

            if (body->is_compound()) {
                auto const& block_ = *std::get<statement_node::compound>(body->statement);
                --indent;
                block(block_);
                if (before_return) {
                    ++indent;
                    write(before_return());
                    --indent;
                }
                write(block_.close_brace, "}");
            }
            else if (body->is_expression())
            {
                auto const& e = *std::get<statement_node::expression>(body->statement)->expr;
                if (f.result) {
                    assign(f.result->var.name, f.result->var.type, e, n.equal_sign);
                }
                else {
                    simple_statement(*e.expr);
                }
                if (before_return) {
                    write(before_return());
                }
                --indent;
                write(n.equal_sign, "}");
            }
            else {
                refuse(pos, "this function body");
            }
        }

        out.verified.push_back(f.cpp2_name);
    }

    static auto parameter_names(function const& f)
        -> std::string
    {
        auto ret = std::string{};
        for (auto const& p : f.parameters) {
            ret += (ret.empty() ? "" : ", ") + p.var.name;
        }
        return ret;
    }

    //  A constructor is a function: each member's initializer, then the
    //  body's assignments in turn, so that callers see through it
    auto write_constructor(function const& f, type_info const& t)
        -> void
    {
        auto const& n = *f.decl;
        auto values = std::vector<code>{};
        auto without = std::set<std::string>{};     //  no value yet
        for (auto const& x : t.fields) {
            values.push_back(code{x.name});
            if (auto v = initializer_of(x)) {
                auto line = code{"var " + x.name + ": " + x.type.name() + " := "};
                line += *v;
                line += ";";
                write(line);
            }
            else {
                without.insert(x.name);     //  the body has to give one
            }
        }

        if (!n.initializer || !n.initializer->is_compound()) {
            refuse(n.position(), "this constructor body");
            return;
        }
        auto const& body = *std::get<statement_node::compound>(n.initializer->statement);
        for (auto const& s : body.statements)
        {
            auto const e = s->statement.index() == statement_node::expression
                ? &*std::get<statement_node::expression>(s->statement)->expr->expr
                : nullptr;
            auto const v = e && e->terms.size() == 1 && *e->terms.front().op == "="
                ? lookup(e->expr->to_string())
                : nullptr;
            if (!v || !v->writable) {
                refuse(s->position(), "anything but assigning a data member in a constructor");
                continue;
            }
            without.erase(v->name);
            auto line = code{"var " + v->name + ": " + v->type.name() + " := "};
            line += converted(expression(*e->terms.front().expr, state::now), v->type, s->position());
            line += ";";
            write(s->position(), line);
        }
        for (auto const& x : without) {
            refuse(n.position(), "a constructor that gives '" + x + "' no value");
        }
        write(n.position(), construction(t, values, n.position()));
        --indent;
        write("}");
    }

    //  The '{' is written; this writes the rest
    auto write_pure_body(function const& f)
        -> void
    {
        auto const& n    = *f.decl;
        auto const& body = n.initializer;
        if (body && body->is_compound()) {
            auto const& block_ = *std::get<statement_node::compound>(body->statement);
            --indent;
            pure_block(block_);
            write(block_.close_brace, "}");
        }
        else if (body && body->is_expression()) {
            auto const v = expression(
                *std::get<statement_node::expression>(body->statement)->expr,
                state::now
            );
            write(n.equal_sign, converted(v, f.result->var.type, n.equal_sign));
            --indent;
            write(n.equal_sign, "}");
        }
        else {
            refuse(n.position(), "this function body");
        }
    }

public:
    auto translate(proof_candidates const& found)
        -> translation
    {
        for (auto const d : found.types) {
            type_declarations[full_name(*d, "::")] = d;
        }

        //  First the signatures, so that a call can be written before or
        //  after its callee
        for (auto const d : found.constants) {
            constant_declarations[full_name(*d, "::")] = d;
        }

        auto const chosen = [](auto const& c) {
            return c.proves || c.decl->is_trusted || c.decl->is_ghost;
        };
        for (auto const& c : found.functions) {
            if (!c.decl->identifier) {
                continue;
            }
            ++defined[full_name(*c.decl, "::")];
            if (!chosen(c) && c.decl->is_constexpr) {
                pure_declarations[full_name(*c.decl, "::")] = c.decl;
            }
        }
        //  A type opts in with a proof invariant, or a proof contract in any
        //  of its members; then all of them are verified
        for (auto const d : found.types) {
            for (auto const i : const_cast<declaration_node*>(d)->get_type_invariants()) {
                if (i->is_proof()) {
                    verified_types.insert(full_name(*d, "::"));
                }
            }
        }
        for (auto const& c : found.functions) {
            if (c.proves && c.decl->parent_declaration && c.decl->parent_declaration->is_type()) {
                verified_types.insert(full_name(*c.decl->parent_declaration, "::"));
            }
        }

        for (auto const& c : found.functions) {
            //  A quantifier's lambda is part of its function
            auto const member = c.decl->parent_declaration && c.decl->parent_declaration->is_type();
            if (!member && chosen(c) && c.decl->identifier) {
                add_function(*c.decl);
            }
        }
        for (auto const d : found.types) {
            auto const name = full_name(*d, "::");
            if (!verified_types.contains(name)) {
                continue;
            }
            auto const t = find_type(name);
            if (!t) {
                continue;
            }
            if (t->constructor) {
                find_member(*t, "operator=");
            }
            for (auto const m : members_of(*d)) {
                if (m->is_function() && m->identifier && m->identifier->to_string() != "operator=") {
                    find_member(*t, m->identifier->to_string());
                }
            }
        }

        std::istringstream in{ prelude() };
        for (auto s = std::string{}; std::getline(in, s); ) {
            write(s);
        }

        write("module Program {");
        indent = 1;
        write("import opened Cpp2");
        //  The library's import joins this line afterwards: even a blank line
        //  more can change what the solver manages to prove
        auto const import_at = out.text.size() - 1;
        //  By index, since writing one can name another '==' function
        for (auto i = std::size_t{0}; i < to_write.size(); ++i) {
            auto const [name, is_trusted] = to_write[i];
            write_function(functions.at(name), is_trusted);
        }
        for (auto const& name : used_types) {
            for (auto const& [pos, text] : types.at(name).text) {
                write(pos, text);
            }
        }
        for (auto const& [pos, text] : constant_text) {
            write(pos, text);
        }
        indent = 0;
        write("}");

        //  The library's models are there only for a program that uses them:
        //  the solver's work changes with what it is given
        auto const program = std::string_view{out.text}.substr(import_at);
        auto uses_models = false;
        for (auto const name : { "char'", "Char'", "Str'", "View'", "Vec'", "Opt'", "Exp'", "And'", "Or'U", "Xor'", "Double'" }) {
            uses_models = uses_models || program.find(name) != program.npos;
        }
        if (uses_models)
        {
            out.text.insert(import_at, " import opened Cpp2'Std");

            //  Nothing in the models is a place in the Cpp2
            out.marks.push_back({ line, 0, source_position(-1, -1), {}, {} });
            std::istringstream library{ models };
            for (auto s = std::string{}; std::getline(library, s); ) {
                write(s);
            }
        }

        return std::move(out);
    }
};


//-----------------------------------------------------------------------
//  Translate the functions of a parsed file that opt in to verification
//
inline auto translate(auto const& compiler)
    -> translation
{
    return translator{}.translate(compiler.proof_candidates());
}

}

#endif
