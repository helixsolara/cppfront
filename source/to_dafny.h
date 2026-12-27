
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
    };

    std::string     text;
    std::vector<at> marks;

    code() = default;
    code(std::string s) : text{std::move(s)} { }
    code(char const* s) : text{s} { }

    auto mark_here(source_position pos, std::string what = {})
        -> code&
    {
        marks.push_back({ text.size(), pos, std::move(what) });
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
    };

    struct parameter {
        std::string   cpp2_name;
        variable      var;
        passing_style pass;
    };

    struct function {
        declaration_node const*  decl = {};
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
            out.marks.push_back({ line, start + unchecked_narrow<int>(m.offset), m.source, m.what });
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
            if (n.ops.size() != 1 || n.ops.front().op->type() != lexeme::Dollar) {
                refuse(n.ops.front().op->position(), "a call, member access or subscript inside an expression");
                return { "0", i32_type };
            }
            s = state::on_entry;
        }
        return expression(*n.expr, s);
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
        auto const f = functions.find(name);
        if (f == functions.end() || lookup(name)) {
            refuse(p.position(), "a call of the unverified function '" + name + "'");
            return call{ nullptr, nullptr, p.position() };
        }
        return call{ &f->second, p.ops.front().expr_list.get(), p.ops.front().op->position() };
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

        auto inputs  = std::vector<code>{};
        auto outputs = std::vector<std::string>{};

        for (auto i = 0u; i < args.size(); ++i)
        {
            auto const& p    = f.parameters[i];
            auto const& arg  = *args[i].expr;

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
        text.mark_here(c.position, "a precondition of '" + f.cpp2_name + "' might not hold here");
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
            || n.is_ghost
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
            scopes.back()[name] = { dafny, *type, true };
            write(pos, "var " + dafny + ": " + type->name() + ";");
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
            write("var " + dafny + ": " + type->name() + ";");
            assign(dafny, *type, e, pos);
        }
        else
        {
            auto v = expression(e, state::now);
            if (deduced) {
                type = v.type;
            }
            write(pos, "var " + dafny + ": " + type->name() + " := " + converted(v, *type, pos) + ";");
        }
        scopes.back()[name] = { dafny, *type, true };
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
            return;
        }

        auto const v = lookup(target);
        if (!v || !v->writable) {
            refuse(pos, "an assignment to anything but a local, 'inout' or 'out' variable");
            return;
        }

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
            write(condition(c, "assert", state::now) + ";");
        }
        break;default:
            //  The default is a refusal, never leaving something out
            refuse(n.position(), "this statement");
        }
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
            { to_dafny_name(name), *type, writable, pass == passing_style::inout, pass == passing_style::out },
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
        if (n.is_ghost)             { refuse(pos, "a ghost function"); }

        auto f = function{};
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
                add(inputs, p.var.name, p.var.type);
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

        auto head = std::string{is_trusted ? "method {:axiom} " : "method "}
                  + f.name + "(" + inputs + ")";
        if (!outputs.empty()) {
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

public:
    auto translate(proof_candidates const& found)
        -> translation
    {
        for (auto const c : found.outside_functions) {
            refuse(c->position(), "a type invariant");
        }

        //  First the signatures, so that a call can be written before or
        //  after its callee
        auto to_write = std::vector<std::pair<std::string, bool>>{};
        auto defined  = std::map<std::string, int>{};
        for (auto const& [decl, proves] : found.functions) {
            if (decl->identifier) {
                ++defined[full_name(*decl, "::")];
            }
        }

        for (auto const& [decl, proves] : found.functions)
        {
            if (!proves && !decl->is_trusted) {
                continue;
            }
            auto f = signature(*decl);
            if (!f) {
                continue;
            }
            if (defined[f->cpp2_name] > 1) {
                refuse(decl->position(), "the overloaded function '" + f->cpp2_name + "'");
                continue;
            }
            auto const name = f->cpp2_name;
            functions[name] = std::move(*f);
            to_write.push_back({ name, decl->is_trusted });
        }

        std::istringstream in{ prelude() };
        for (auto s = std::string{}; std::getline(in, s); ) {
            write(s);
        }

        write("module Program {");
        indent = 1;
        write("import opened Cpp2");
        for (auto const& [name, is_trusted] : to_write) {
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
