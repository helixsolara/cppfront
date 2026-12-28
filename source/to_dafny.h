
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
//  Types: bool and the fixed-size integers
//
struct int_type
{
    bool is_bool   = false;
    int  bits      = 32;
    bool is_signed = true;

    auto operator==(int_type const&) const -> bool = default;

    auto name() const -> std::string
    {
        if (is_bool) {
            return "bool";
        }
        return (is_signed ? "i" : "u") + std::to_string(bits);
    }

    //  As Cpp2 and the error messages write it
    auto suffix() const -> std::string
    {
        auto ret = name();
        ret[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(ret[0])));
        return ret;
    }

    auto holds_all_of(int_type const& that) const -> bool
    {
        if (is_signed == that.is_signed) {
            return bits >= that.bits;
        }
        return is_signed && bits > that.bits;
    }
};

inline auto const bool_type = int_type{ true, 1, false };
inline auto const i32_type  = int_type{ false, 32, true };

inline auto to_int_type(std::string_view s)
    -> std::optional<int_type>
{
    static auto const types = std::map<std::string_view, int_type>{
        {"bool",        bool_type},
        {"i8",          {false,  8, true }}, {"u8",          {false,  8, false}},
        {"i16",         {false, 16, true }}, {"u16",         {false, 16, false}},
        {"i32",         {false, 32, true }}, {"u32",         {false, 32, false}},
        {"i64",         {false, 64, true }}, {"u64",         {false, 64, false}},
        {"short",       {false, 16, true }}, {"ushort",      {false, 16, false}},
        {"int",         {false, 32, true }}, {"uint",        {false, 32, false}},
        {"longlong",    {false, 64, true }}, {"ulonglong",   {false, 64, false}},
        {"std::size_t", {false, 64, false}}
    };
    if (auto i = types.find(s); i != types.end()) {
        return i->second;
    }
    return {};
}

//  C++'s integral promotions and usual arithmetic conversions
inline auto promoted(int_type t)
    -> int_type
{
    if (t.bits < 32) {
        return i32_type;
    }
    return t;
}

inline auto common_type(int_type a, int_type b)
    -> int_type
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
    int_type type;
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
        "abstract", "allocated", "as", "assert", "assume", "bool", "break",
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
        int_type{false,  8, true}, int_type{false,  8, false},
        int_type{false, 16, true}, int_type{false, 16, false},
        int_type{false, 32, true}, int_type{false, 32, false},
        int_type{false, 64, true}, int_type{false, 64, false}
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
        int_type    type;
        bool        writable = false;
        bool        is_inout = false;
        bool        is_out   = false;
        bool        is_ghost = false;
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
    };

    translation                              out;
    std::map<std::string, function>          functions;
    std::vector<std::map<std::string, variable>> scopes;
    function const*                          current = {};
    int                                      line    = 1;
    int                                      indent  = 0;
    int                                      temps   = 0;

    //  Whether what is being written exists for the proof only, where a
    //  method can't be called
    bool                                     ghost_context = false;

    //  Whether this is the body of a quantifier's lambda, where 'x$' is the
    //  value now
    bool                                     in_lambda = false;

    //  '==' functions not yet translated, and everything to translate: a
    //  '==' function is proved as soon as verified code calls it
    std::map<std::string, declaration_node const*>      pure_declarations;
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
    auto converted(value v, int_type to, source_position pos)
        -> code
    {
        if (v.type.is_bool != to.is_bool) {
            refuse(pos, "a conversion between bool and an integer");
            return "0";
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

    auto operation(
        std::string const& op,
        value              a,
        value              b,
        source_position    pos
    )
        -> value
    {
        auto const infix = [&](int_type result) {
            return value{ "(" + a.text + " " + op + " " + b.text + ")", result };
        };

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
            else if (op == "-" && !ret.type.is_bool) {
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
        //  'x$' and 'old(x)' are the value of 'x' on entry
        if (!n.ops.empty())
        {
            if (
                n.ops.size() == 1
                && n.ops.front().op->type() == lexeme::LeftParen
                && n.expr->expr.index() == primary_expression_node::id_expression
                )
            {
                return call_in_expression(n, s);
            }
            if (n.ops.size() != 1 || n.ops.front().op->type() != lexeme::Dollar) {
                refuse(n.ops.front().op->position(), "a call, member access or subscript inside an expression");
                return { "0", i32_type };
            }
            if (!in_lambda) {
                s = state::on_entry;
            }
        }
        return expression(*n.expr, s);
    }

    //  The function a name calls, translating a '==' function it first names
    auto find_function(std::string const& name)
        -> function const*
    {
        if (lookup(name)) {
            return {};
        }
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
        if (defined[f->cpp2_name] > 1) {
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
            ret += converted(expression(*args[i].expr, s), p.var.type, op.op->position());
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
        if (lo.type.is_bool || hi.type.is_bool) {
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
        if (written != "_" && to_int_type(written) != type) {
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
            auto const v = lookup(name);
            if (!v) {
                refuse(n.position(), "'" + name + "', which is not a parameter or local of this function,");
                return { "0", i32_type };
            }
            if (s == state::on_entry) {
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
        if (
            p.ops.size() != 1
            || p.ops.front().op->type() != lexeme::LeftParen
            || p.expr->expr.index() != primary_expression_node::id_expression
            )
        {
            return {};
        }
        auto const name = std::get<primary_expression_node::id_expression>(p.expr->expr)->to_string();
        if (name == "cpp2::forall" || name == "cpp2::exists") {
            return {};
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

        for (auto i = 0u; i < args.size(); ++i)
        {
            auto const& p    = f.parameters[i];
            auto const& arg  = *args[i].expr;

            check_ghost_argument(args[i], p, c.position);
            if (p.pass == passing_style::in) {
                inputs.push_back(converted(expression(arg, state::now), p.var.type, c.position));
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
    }

    //  'target := value;', where the value may be a call
    template<typename Node>
    auto assign(std::string const& target, int_type type, Node const& from, source_position pos)
        -> void
    {
        if (auto const c = as_call(from))
        {
            if (c->callee && c->callee->result && c->callee->result->var.type == type) {
                write_call(*c, target);
            }
            else if (c->callee) {
                refuse(pos, "a call whose result isn't of exactly the variable's type");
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
        auto        type    = to_int_type(type_id.to_string());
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

        if (auto const c = as_call(e))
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
        block(*n.statements);
        if (n.next_expression) {
            //  'break' and 'continue' are refused, so 'next' simply ends the body
            ++indent;
            simple_statement(*n.next_expression);
            --indent;
        }
        write("}");
    }

    auto return_statement(return_statement_node const& n)
        -> void
    {
        auto const pos = n.position();
        if (!n.expression) {
            write(pos, "return;");
            return;
        }
        if (!current->result) {
            refuse(pos, "this 'return'");
            return;
        }
        assign(current->result->var.name, current->result->var.type, *n.expression, pos);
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
        auto const type      = to_int_type(type_name);
        if (!type) {
            refuse(p.pos, type_name == "_" ? "a parameter without a type" : "the type '" + type_name + "'");
            return {};
        }
        auto const writable = pass == passing_style::inout || pass == passing_style::out;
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

        if (!n.identifier) {
            refuse(pos, "a function expression");
            return {};
        }
        for (auto p = n.parent_declaration; p; p = p->parent_declaration) {
            if (p->type.index() != declaration_node::a_namespace) {
                refuse(pos, "a function inside a type or another function");
                return {};
            }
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

        for (auto const& p : type.parameters->parameters)
        {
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
            auto const t = to_int_type(type_name);
            if (!t || id->pass != passing_style::move) {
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

        if (f.what == kind::function)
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
        ghost_context = f.what == kind::lemma || n.is_ghost;
        scopes.assign(1, {});
        for (auto const& p : f.parameters) {
            scopes.back()[p.cpp2_name] = p.var;
        }

        auto inputs  = std::string{};
        auto outputs = std::string{};
        auto const add = [](std::string& to, std::string const& name, int_type t) {
            to += (to.empty() ? "" : ", ") + name + ": " + t.name();
        };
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
        for (auto const& c : type.contracts) {
            if (*c->kind == "pre") {
                write(condition(*c, "requires", state::on_entry));
            }
        }

        if (f.result && !f.result->cpp2_name.empty()) {
            scopes.back()[f.result->cpp2_name] = f.result->var;
        }
        for (auto const& c : type.contracts) {
            if (*c->kind == "post") {
                write(condition(*c, "ensures", state::now));
            }
            else if (*c->kind == "decreases") {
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
                --indent;
                write(n.equal_sign, "}");
            }
            else {
                refuse(pos, "this function body");
            }
        }

        out.verified.push_back(f.cpp2_name);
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
        for (auto const c : found.outside_functions) {
            refuse(c->position(), "a type invariant");
        }

        //  First the signatures, so that a call can be written before or
        //  after its callee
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
        for (auto const& c : found.functions) {
            //  A quantifier's lambda is part of its function
            if (chosen(c) && c.decl->identifier) {
                add_function(*c.decl);
            }
        }

        std::istringstream in{ prelude() };
        for (auto s = std::string{}; std::getline(in, s); ) {
            write(s);
        }

        write("module Program {");
        indent = 1;
        write("import opened Cpp2");
        //  By index, since writing one can name another '==' function
        for (auto i = std::size_t{0}; i < to_write.size(); ++i) {
            auto const [name, is_trusted] = to_write[i];
            write_function(functions.at(name), is_trusted);
        }
        indent = 0;
        write("}");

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
