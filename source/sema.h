
//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//  Modified in the helixsolara/cppfront fork (github.com/helixsolara/cppfront,
//  branch ena/modules); its commit history says what changed.
//  
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  Semantic analysis
//===========================================================================

#ifndef CPP2_SEMA_H
#define CPP2_SEMA_H

#include "reflect.h"


namespace cpp2 {

auto parser::apply_type_metafunctions( declaration_node& n )
    -> bool
{
    assert(n.is_type());

    //  Get the reflection state ready to pass to the function
    auto cs = meta::compiler_services{ &errors, &includes, &extra_cpp1, &extra_build, filename, generated_tokens };
    auto rtype = meta::type_declaration{ &n, cs };

    return apply_metafunctions(
        n,
        rtype,
        [&](std::string const& msg) { error( msg, false ); }
    );
}


//-----------------------------------------------------------------------
//
//  Symbol/scope table
//
//-----------------------------------------------------------------------
//
struct declaration_sym {
    bool                              start        = false;
    declaration_node const*           declaration  = {};
    token const*                      identifier   = {};
    statement_node const*             initializer  = {};
    parameter_declaration_node const* parameter    = {};
    bool                              member       = false;
    bool                              return_param = false;

    declaration_sym(
        bool                              s     = false,
        declaration_node const*           decl  = {},
        token const*                      id    = {},
        statement_node const*             init  = {},
        parameter_declaration_node const* param = {},
        bool                              mem   = false,
        bool                              ret   = false
    )
        : start{s}
        , declaration{decl}
        , identifier{id}
        , initializer{init}
        , parameter{param}
        , member{mem}
        , return_param{ret}
    { }

    auto position() const
        -> source_position
    {
        assert (declaration);
        return declaration->position();
    }

    auto get_token() const
        -> token const*
    {
        return identifier;
    }
};

struct identifier_sym {
    enum kind: u8 { use, using_declaration, deactivation } kind_ = use;
    bool standalone_assignment_to = false;
    bool is_captured = false;
    bool is_after_dot = false;
    //  Read in a postcondition, which runs after the body
    bool in_postcondition = false;
    bool safe_to_move = true;
    int safe_to_move_context = 0;
    //  The function expression the use is written in (0 for none), so two
    //  captures can be told apart from one closure's
    int function_expression = 0;
    token const* identifier = {};

    identifier_sym(
        bool         a,
        token const* id,
        kind         k = use,
        bool         mv = true,
        int          mvc = 0,
        bool         after_dot = false
    )
        : kind_{k}
        , standalone_assignment_to{a}
        , is_after_dot{after_dot}
        , safe_to_move{mv}
        , safe_to_move_context{mvc}
        , identifier{id}
    { }

    auto position() const
        -> source_position
    {
        assert (identifier);
        return identifier->position();
    }

    auto get_token() const
        -> token const*
    {
        return identifier;
    }

    auto is_use() const
        -> bool
    {
        return kind_ == use;
    }

    auto is_using_declaration() const
        -> bool
    {
        return kind_ == using_declaration;
    }

    auto is_deactivation() const
        -> bool
    {
        return kind_ == deactivation;
    }
};

struct selection_sym {
    bool start = false;
    selection_statement_node const* selection = {};

    selection_sym(
        bool                            s,
        selection_statement_node const* sel
    )
        : start{s}
        , selection{sel}
    { }

    auto position() const
        -> source_position
    {
        assert (selection);
        return selection->position();
    }

    auto get_token() const
        -> token const*
    {
        assert (selection);
        return selection->identifier;
    }
};

struct compound_sym {
    bool start = false;
    compound_statement_node const* compound = {};
    enum kind : u8 { is_scope, is_true, is_false, is_loop } kind_ = is_scope;

    compound_sym(
        bool                           s,
        compound_statement_node const* c,
        kind                           k
    )
        : start{s}
        , compound{c}
        , kind_{k}
    { }

    auto position() const
        -> source_position
    {
        assert (compound);
        return compound->position();
    }

    auto get_token() const
        -> token const*
    {
        return nullptr;
    }
};

struct symbol {
    enum active : u8 { declaration=0, identifier, selection, compound };
    std::variant <
        declaration_sym,
        identifier_sym,
        selection_sym,
        compound_sym
    > sym;

    int  depth = -1;
    bool start = true;

    symbol(int depth, declaration_sym const& sym) : sym{sym}, depth{depth}, start{sym.start} { }
    symbol(int depth, identifier_sym  const& sym) : sym{sym}, depth{depth}, start{!sym.is_deactivation()} { }
    symbol(int depth, selection_sym   const& sym) : sym{sym}, depth{depth}, start{sym.start} { }
    symbol(int depth, compound_sym    const& sym) : sym{sym}, depth{depth}, start{sym.start} { }

    auto is_declaration() const -> bool  { return sym.index() == declaration; }
    auto is_identifier () const -> bool  { return sym.index() == identifier ; }
    auto is_selection  () const -> bool  { return sym.index() == selection  ; }
    auto is_compound   () const -> bool  { return sym.index() == compound   ; }

    auto as_declaration() const -> auto& { return std::get<declaration>(sym); }
    auto as_identifier () const -> auto& { return std::get<identifier >(sym); }
    auto as_selection  () const -> auto& { return std::get<selection  >(sym); }
    auto as_compound   () const -> auto& { return std::get<compound   >(sym); }

    auto position() const
        -> source_position
    {
        switch (sym.index())
        {
        break;case declaration: {
            auto const& s = std::get<declaration>(sym);
            return s.position();
        }

        break;case identifier: {
            auto const& s = std::get<identifier>(sym);
            return s.position();
        }

        break;case selection: {
            auto const& s = std::get<selection>(sym);
            return s.position();
        }

        break;case compound: {
            auto const& s = std::get<compound>(sym);
            return s.position();
        }

        break;default:
            assert (false && "ICE: illegal symbol state");
            return { 0, 0 };
        }
    }

    auto get_token() const
        -> token const*
    {
        switch (sym.index())
        {
        break;case declaration: {
            auto const& s = std::get<declaration>(sym);
            return s.get_token();
        }

        break;case identifier: {
            auto const& s = std::get<identifier>(sym);
            return s.get_token();
        }

        break;case selection: {
            auto const& s = std::get<selection>(sym);
            return s.get_token();
        }

        break;case compound: {
            auto const& s = std::get<compound>(sym);
            return s.get_token();
        }

        break;default:
            assert (false && "ICE: illegal symbol state");
            return nullptr;
        }
    }

    auto get_global_token_order() const
        -> index_t
    {
        if (auto t = get_token()) {
            return t->get_global_token_order();
        }
        return 0;
    }
};


//  Keep a list of all token*'s found that are definite first uses
//  of the form "x = expr;" for an uninitialized local variable x,
//  which we will rewrite to construct the local variable.
//
std::vector<token const*> definite_initializations;

auto is_definite_initialization(token const* t)
    -> bool
{
    return
        std::find(
            definite_initializations.begin(),
            definite_initializations.end(),
            t
            )
        != definite_initializations.end();
}


//  Keep a list of all token*'s found that are definite last uses
//  for a local variable or copy or forward parameter x, which we
//   will rewrite to move or forward from the variable.
//
struct last_use {
    token const* t;
    bool         is_forward;
    bool         safe_to_move;

    last_use(
        token const* t_,
        bool         is_forward_ = false,
        bool         safe_to_move_ = true
    )
        : t{t_}
        , is_forward{is_forward_}
        , safe_to_move{safe_to_move_}
    { }

    bool operator==(last_use const& that) { return t == that.t; }
};
std::vector<last_use> definite_last_uses;

auto is_definite_last_use(token const* t)
    -> last_use const*
{
    auto iter = std::find(
            definite_last_uses.begin(),
            definite_last_uses.end(),
            t
            );
    if (iter != definite_last_uses.end()) {
        return &*iter;
    }
    else {
        return {};
    }
}


//-----------------------------------------------------------------------
//
//  sema: Semantic analysis
//
//-----------------------------------------------------------------------
//
//  What -verify looks at: every function, and whether it has a contract in
//  the 'proof' group somewhere inside (helixsolara/cppfront fork)
struct proof_candidates
{
    struct function {
        declaration_node const* decl;
        bool                    proves = false;
    };

    std::vector<function>             functions;
    std::vector<declaration_node const*> constants;     //  namespace '==' objects
    std::vector<declaration_node const*> types;         //  namespace types
    std::vector<std::size_t>          open;
    std::vector<contract_node const*> outside_functions;
};


//  The identifiers in a part of the parse tree
struct identifier_finder
{
    std::vector<token const*> found;

    auto start(token const& t, int) -> void {
        if (t.type() == lexeme::Identifier) {
            found.push_back(&t);
        }
    }
    auto start(auto const&, int) -> void { }
    auto end  (auto const&, int) -> void { }
};


class sema
{
public:
    proof_candidates candidates;

    //  Ghost code, which the C++ never has (helixsolara/cppfront fork)
    std::set<std::string, std::less<>>   ghost_function_names;
    std::set<unqualified_id_node const*> ghost_suffixed_names;

    std::vector<error_entry>& errors;
    stable_vector<symbol>     symbols;

    bool                      inside_postcondition = false;
    bool                      declares_function_named_old = false;
    std::vector<token const*> old_expressions;
    index_t                   global_token_counter = 1;

    std::vector<selection_statement_node const*> active_selections;
    std::vector<iteration_statement_node const*> active_iterations;
    std::vector<declaration_sym          const*> current_declarations;

    struct declaration_of_t {
        declaration_sym const* sym;
        bool                   in_current_function;
        bool                   prev_token_was_this = false;
        declaration_sym const* this_param_sym      = {};
    };
    std::unordered_map< token const*, declaration_of_t > declaration_of;

public:
    //-----------------------------------------------------------------------
    //  Constructor
    //
    //  errors      error list
    //
    sema(
        std::vector<error_entry>& errors_
    )
        : errors{ errors_ }
    {
    }

    //  Get the declaration of t within the same named function or beyond it
    //  For a this parameter, optionally include uses of implicit this
    //
    auto get_declaration_of(
        token const* t,
        bool         look_beyond_current_function = false,
        bool         include_implicit_this        = false
    ) const
        -> declaration_sym const*
    {
        if (!t) {
            return {};
        }
        return get_declaration_of(*t, look_beyond_current_function, include_implicit_this );
    }

    auto get_declaration_of(
        token const& t,
        bool         look_beyond_current_function = false,
        bool         include_implicit_this        = false
    ) const
        -> declaration_sym const*
    {
        //  Calculate result using declaration_of[]
        auto result = static_cast<declaration_sym const*>(nullptr);

        {
            auto d = declaration_of.find(&t);

            if (d != declaration_of.cend())
            {
                //  If we're asked to include implicit this,
                //  and t itself is not 'this' and not qualified with 'this.`,
                //  and there's a 'this' result available, then use that
                if (
                    include_implicit_this
                    && t != "this"
                    && !d->second.prev_token_was_this
                    && d->second.this_param_sym
                    )
                {
                    result = d->second.this_param_sym;
                }
                //  Otherwise just use the main result
                else
                {
                    //assert( d->second.sym && d->second.sym->declaration->has_name(t) );
                    result = d->second.sym;
                }
            }

            //  Now we have the lookup result, but based on lookup constraints flags
            //  we may decide it's unsuitable for this lookup and not use it...
            if (
                result
                //  If we were told not to look beyond the current function
                && !look_beyond_current_function
                //  And we're not already using the 'this' parameter which is local
                && result != d->second.this_param_sym
                //  And this result isn't our own function-local object declaration
                && !(
                    d->second.sym->declaration->identifier->get_token() == &t
                    && d->second.sym->declaration->is_object()
                    && d->second.sym->declaration->parent_is_function()
                    )
                //  And this result is not in the current function
                //  or we weren't in a function to begin with
                && (
                    !d->second.in_current_function
                    || !d->second.sym->declaration->parent_is_function()
                    )
                )
            {
                //  Then don't use the result, return 'not found' instead
                result = nullptr;
            }

        }

        return result;
    }


    auto is_captured(token const& t) const
        -> bool
    {
        //  TODO Use 'std::lower_bound' by filtering final positions of 0.
        auto it = std::find_if(
            symbols.begin(),
            symbols.end(),
            [&](symbol const& s) -> bool {
                return s.get_global_token_order() == t.get_global_token_order();
            });

        if (identifier_sym const* sym = nullptr;
            it != symbols.end()
            && (sym = std::get_if<symbol::active::identifier>(&it->sym))
            && sym->is_use()
            )
        {
            return sym->is_captured;
        }
        return false;
    }


    //-----------------------------------------------------------------------
    //  Factor out the uninitialized var decl test
    //
    auto is_uninitialized_decl(declaration_sym const& sym) const
        -> bool
    {
        return
            sym.start
            && !(sym.identifier && *sym.identifier == "this")
            && !sym.initializer
            && !(sym.parameter && sym.parameter->pass != passing_style::out)
            ;
    }


    auto debug_print(std::ostream& o) const
        -> void
    {
        o << "---------------------------------------------------------------------------\n";
        o << "declaration_of: size " << declaration_of.size() << "\n";
        o << "   & tok            #tok    & sym            identifier      #tok  in_curr_fn prev_was_this & this_param_sym\n";

        for (auto& e : declaration_of) {
            o   << "   " << static_cast<void const*>(e.first)
                << " " << std::setw(4) << std::right << e.first->get_global_token_order()
                << " -> " << static_cast<void const*>(e.second.sym)
                << " " << std::setw(16) << (e.second.sym && e.second.sym->identifier ? e.second.sym->identifier->as_string_view() : "(null)")
                << std::setw(4) << std::right << (e.second.sym && e.second.sym->identifier ? e.second.sym->identifier->get_global_token_order() : 0)
                << "  " << std::setw(10) << std::left << e.second.in_current_function
                << " " << std::setw(13) << e.second.prev_token_was_this
                << " " << static_cast<void const*>(e.second.this_param_sym)
                << "\n";
        }

        o << "\n---------------------------------------------------------------------------\n";

        o << "symbols: size " << symbols.size() << "\n";
        o << "   idx     tok#       & symbol       dep\n";

        for (auto i = 0; auto const& s : symbols)
        {
            o << std::setw( 6) << std::right << i++                          << " | ";
            o << std::setw( 6) << std::right << s.get_global_token_order()   << " | ";
            o << std::setw(16) << std::right << static_cast<void const*>(&s) << " | ";
            o << std::setw( 3) << std::right << s.depth                      << " | ";

            o << std::setw(s.depth*2+1) << " ";
            switch (s.sym.index()) {

            break;case symbol::active::declaration: {
                auto const& sym = std::get<symbol::active::declaration>(s.sym);

                assert (sym.declaration);
                if (sym.declaration->is_function()) {
                    if (sym.start) {
                        o << "function ";
                    }
                    else {
                        o << "/function ";
                    }
                }
                else if (sym.declaration->is_object()) {
                    if (sym.start) {
                        o << "var ";
                    }
                    else {
                        o << "/var ";
                    }
                }
                else if (sym.declaration->is_type()) {
                    if (sym.start) {
                        o << "type ";
                    }
                    else {
                        o << "/type ";
                    }
                }
                else if (sym.declaration->is_namespace()) {
                    if (sym.start) {
                        o << "namespace ";
                    }
                    else {
                        o << "/namespace ";
                    }
                }

                if (/*sym.start &&*/ sym.identifier) {
                    o << sym.identifier->to_string();
                }

                if (is_uninitialized_decl(sym)) {
                    o << " *** UNINITIALIZED";
                }
            }

            break;case symbol::active::identifier: {
                auto const& sym = std::get<symbol::active::identifier>(s.sym);
                assert (sym.identifier);
                if (last_use const* use = nullptr;
                    sym.is_use()
                    && (use = is_definite_last_use(sym.identifier))
                    )
                {
                    o << "*** " << sym.identifier->position().to_string()
                      << " DEFINITE LAST "
                      << (use->is_forward ? "FORWARDING" : "POTENTIALLY MOVING")
                      << " USE OF ";
                }

                if (
                    sym.is_use()
                    && is_definite_initialization(sym.identifier)
                    )
                {
                    o << "*** " << sym.identifier->position().to_string()
                      << " DEFINITE INITIALIZATION OF ";
                }
                else if (sym.standalone_assignment_to) {
                    o << "*** assignment to ";
                }
                else {
                    o << "*** use of ";
                }
                o << sym.identifier->to_string();
            }

            break;case symbol::active::selection: {
                auto const& sym = std::get<symbol::active::selection>(s.sym);
                if (!sym.start) {
                    o << "/";
                }
                o << "selection";
            }

            break;case symbol::active::compound: {
                auto const& sym = std::get<symbol::active::compound>(s.sym);
                if (!sym.start) {
                    o << "/";
                    //--scope_depth;
                }
                if (sym.kind_ == sym.is_true) {
                    o << "true branch";
                }
                else if (sym.kind_ == sym.is_false) {
                    o << "false branch";
                }
                else if (sym.kind_ == sym.is_loop) {
                    o << "loop";
                }
                else {
                    o << "scope";
                }
            }

            break;default:
                o << "ERROR";
            }

            o << "\n";
        }
    }


    //-----------------------------------------------------------------------
    //  Apply local first- and last-use rules
    //
    auto apply_local_rules()
        -> bool
    {
        auto ret = true;

        //  Where a ghost parameter may be (checked here, since a function's
        //  parameters are emitted more than once)
        for (auto const& c : candidates.functions) {
            auto const& function = *c.decl;
            for (auto const& p : std::get<declaration_node::a_function>(function.type)->parameters->parameters) {
                if (!p->declaration->is_ghost) {
                    continue;
                }
                if (p->pass != passing_style::in) {
                    errors.emplace_back(p->position(), "a ghost parameter is an 'in' parameter");
                    ret = false;
                }
                else if (!function.identifier || !function.parent_is_namespace() || function.template_parameters) {
                    errors.emplace_back(
                        p->position(),
                        "'ghost' parameters are supported on non-template functions at namespace scope only, for now"
                    );
                    ret = false;
                }
            }
        }

        //  Ghost code is recognized by name, so a name can't be both
        for (auto const& c : candidates.functions) {
            if (
                !c.decl->is_ghost
                && c.decl->identifier
                && ghost_function_names.contains(c.decl->identifier->to_string())
                )
            {
                errors.emplace_back(
                    c.decl->position(),
                    "'" + c.decl->identifier->to_string() + "' names both a ghost function and one that isn't"
                );
                ret = false;
            }
        }

        //  'old(x)' in a contract must not be mistakable for a call
        if (declares_function_named_old) {
            for (auto const* t : old_expressions) {
                errors.emplace_back(
                    t->position(),
                    "'old' here means the value on entry, but a function is also named 'old' - call it as '::old(...)' or rename it"
                );
                ret = false;
            }
        }

        //-----------------------------------------------------------------------
        //  Helpers for readability

        //  It's an uninitialized variable (incl. named return values) if it's
        //  a non-namespace-scope non-parameter object with no initializer
        //
        auto is_uninitialized_variable_decl = [&](symbol const& s)
            -> declaration_sym const*
        {
            if (auto const* sym = std::get_if<symbol::active::declaration>(&s.sym)) {
                assert (sym);
                if (is_uninitialized_decl(*sym)) {
                    if (
                        sym->declaration->is_object()
                        && !sym->declaration->parent_is_namespace()
                        )
                    {
                        return sym;
                    }
                    else {
                        return {};
                    }
                }
            }
            return {};
        };

        //  It's a local (incl. named return value or copy or move or forward parameter)
        //
        auto is_local_declaration = [&](symbol const& s)
            -> declaration_sym const*
        {
            if (auto const* sym = std::get_if<symbol::active::declaration>(&s.sym)) {
                if (
                    sym->start
                    && sym->declaration->is_object()
                    )
                {
                    //  Must be in function scope
                    if (sym->declaration->parent_is_function()) {
                        return sym;
                    }
                    else {
                        return {};
                    }
                }
            }
            return {};
        };

        //-----------------------------------------------------------------------
        //  Function logic: For each entry in the table...
        //
        for (auto sympos = unchecked_narrow<int>(std::ssize(symbols) - 1); sympos >= 0; --sympos)
        {
            //  If this is an uninitialized local variable,
            //  ensure it is definitely initialized and tag those initializations
            //
            if (auto decl = is_uninitialized_variable_decl(symbols[sympos])) {
                assert(
                    decl->identifier
                    && !decl->initializer
                );
                ret = ret
                    && ensure_definitely_initialized(decl, sympos+1, symbols[sympos].depth)
                    ;
            }

            //  If this is a copy, move, or forward parameter or a local variable,
            //  identify and tag its definite last uses to `std::move` from them
            //  If it's some other parameter, just check that it is used
            //
            if (auto decl = is_local_declaration(symbols[sympos])) {
                assert (decl->identifier);
                find_definite_last_uses(
                    decl->identifier,
                    sympos,
                    decl->parameter ? std::optional{decl->parameter->pass} : std::optional<passing_style>{},
                    decl->parameter
                );
            }
        }

        return ret;
    }

private:
    //  Find the definite last uses for local variable *id starting at the
    //  given position and depth in the symbol/scope table
    //
    auto find_definite_last_uses(
        token const*                 id,
        int                          pos,
        std::optional<passing_style> pass,
        bool                         is_parameter
    ) const
        -> void
    {
        auto is_a_use = [&](identifier_sym const* sym) -> bool {
            assert(!sym || sym->identifier);
            declaration_sym const* decl = nullptr;
            return sym
                   && sym->is_use()
                   && (
                       *sym->identifier == *id
                       //  For 'this', do include member names with implicit 'this.'
                       || (
                           *id == "this"
                           && (decl = get_declaration_of(sym->get_token(), false, true))
                           && decl->identifier
                           && *decl->identifier == "this"
                           )
                       );
        };

        auto i = pos + 1;

        struct pos_range
        {
            bool is_loop;
            int  first;
            int  last = 0;

            pos_range  (bool l, int f) : is_loop{l}, first{f} { }
            bool within(int x)   const { return first <= x && x <= last; }
            bool skip  ()        const { return !is_loop; }
        };

        //  Ranges of positions which includes non-nested
        //  1. Iteration statements (a use isn't a last use)
        //  2. Ranges to skip (a last use can't be found in these)
        //    - Function expressions (except in a capture)
        //    - Where id is hidden by another declaration
        auto pos_ranges = std::vector<pos_range>{{false, 0}}; // Keep sentinel for simpler code

        //  A capture is evaluated where its function expression is, not where
        //  the captured name appears in the function expression's body (which
        //  may be inside a branch there), so map each captured use to the
        //  position of its function expression
        struct capture_pos
        {
            int use;
            int function_expression;
        };
        auto capture_positions = std::vector<capture_pos>{};

        auto skip_hidden_name = [&](bool record_pos_range) -> bool {
            auto skip_to = [&](token const* identifier_end)
            {
                //  Can afford to just skip id and not member names
                //  because in Cpp2 you can't shadow member names
                //
                //  TODO When local types are supported
                //  consider where 'this' is implicitly declared
                //  For example, see https://cpp2.godbolt.org/z/onfW6hns1

                if (record_pos_range) {
                    pos_ranges.emplace_back(false, i - 1);
                }
                ++i;
                identifier_sym const* sym = nullptr;
                while (
                    i < std::ssize(symbols)
                    && (
                        !(sym = std::get_if<symbol::active::identifier>(&symbols[i].sym))
                        || sym->identifier != identifier_end
                        )
                    )
                {
                    ++i;
                }
                assert(sym->identifier == identifier_end && sym->is_deactivation());
                if (record_pos_range) {
                    pos_ranges.back().last = i;
                }
            };

            if (auto decl = std::get_if<symbol::active::declaration>(&symbols[i].sym);
                decl
                && decl->start
                && decl->identifier
                && *decl->identifier == *id
                && *decl->identifier != "_"
                )
            {
                skip_to(decl->identifier);
                return true;
            }
            else if (auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym);
                     sym
                     && sym->is_using_declaration()
                     && sym->identifier
                     && *sym->identifier == *id
                     )
            {
                skip_to(sym->identifier);
                return true;
            }
            return false;
        };

        auto skip_function_expression = [&]() -> bool {
            if (auto decl = std::get_if<symbol::active::declaration>(&symbols[i].sym);
                decl
                && decl->start
                && decl->declaration->is_function_expression()
                )
            {
                //  Record the skipped subranges without captures
                auto function_expression_end = decl->declaration;
                auto function_expression_start = i;
                pos_ranges.emplace_back(false, i - 1);
                ++i;
                while (
                    i < std::ssize(symbols)
                    && (
                        !(decl = std::get_if<symbol::active::declaration>(&symbols[i].sym))
                        || decl->declaration != function_expression_end
                        )
                    )
                {
                    if (skip_hidden_name(false)) {
                        continue;
                    }
                    else if (
                        auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym);
                        is_a_use(sym)
                        && sym->is_captured
                        )
                    {
                        pos_ranges.back().last = i - 1;
                        pos_ranges.emplace_back(false, i + 1);
                        capture_positions.push_back({i, function_expression_start});
                    }
                    ++i;
                }
                assert(decl && decl->declaration == function_expression_end && !decl->start);
                pos_ranges.back().last = i;
                return true;
            }
            return false;
        };

        //  Scan forward to the end of this scope
        auto found_end_of_our_initialization = false;
        for (auto start_depth = symbols[pos].depth;
            i < std::ssize(symbols)
            && symbols[i].depth >= start_depth;
            ++i
            )
        {
            //  While we're here, if this is a non-parameter local, check for
            //  any uses before the end of the initializer
            if (
                !is_parameter
                && !found_end_of_our_initialization
                )
            {
                if (symbols[i].depth == start_depth)
                {
                    if (auto decl = std::get_if<symbol::active::declaration>(&symbols[i].sym);
                        decl
                        && decl->declaration->is_object()
                        && decl->declaration->has_name(*id)
                        && !decl->start
                        )
                    {
                        found_end_of_our_initialization = true;
                    }
                }

                if (auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym);
                    sym
                    && !sym->is_after_dot
                    && is_a_use(sym)
                    )
                {
                    assert(sym->identifier);
                    errors.emplace_back(
                        sym->identifier->position(),
                        "local variable " + sym->identifier->to_string()
                            + " cannot be used in its own initializer");
                }
            }

            if (
                skip_function_expression()
                || skip_hidden_name(true)
                )
            {
                continue;
            }

            //  Record the loops
            else if (auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym);
                sym
                && sym->identifier
                && (
                    *sym->identifier == "for"
                    || *sym->identifier == "while"
                    || *sym->identifier == "do"
                    )
                )
            {
                auto loop_depth = symbols[i].depth;
                auto loop_id = sym->identifier;

                //  If id is the loop parameter, this is its end
                if (
                    *loop_id == "for"
                    && sym->is_deactivation()
                    )
                {
                    assert(symbols[i].depth == start_depth && "Messed up in a nested loop");
                    ++i;
                    break;
                }
                assert(symbols[i].start);

                //  Function expressions and hidden names inside the loop push
                //  their ranges after this one, so remember where it is
                auto loop_range = std::ssize(pos_ranges);
                pos_ranges.emplace_back(true, i);

                //  Scan forward to the end of this loop
                ++i;
                while (
                    i < std::ssize(symbols)
                    && (
                        symbols[i].depth > loop_depth
                        || !(sym = std::get_if<symbol::active::identifier>(&symbols[i].sym))
                        || sym->identifier != loop_id
                        )
                    )
                {
                    if (
                        skip_function_expression()
                        || skip_hidden_name(true)
                        )
                    {
                        continue;
                    }
                    ++i;
                }
                assert(sym && sym->identifier == loop_id && sym->is_deactivation());
                pos_ranges[loop_range].last = i;
            }
        }

        //  Walking backwards from a use to find the compounds that contain
        //  it, the end of a compound means an earlier sibling, which contains
        //  nothing we're looking for: skip to its start. A compound's end is
        //  one level deeper than its start, and the compounds nested inside
        //  it are deeper still, so its start is the first compound start one
        //  level up
        auto skip_ended_compound = [&]() {
            assert(
                std::get_if<symbol::active::compound>(&symbols[i].sym)
                && !symbols[i].start
                );
            auto start_depth = symbols[i].depth - 1;
            while (
                i > pos
                && !(
                    std::get_if<symbol::active::compound>(&symbols[i].sym)
                    && symbols[i].start
                    && symbols[i].depth == start_depth
                    )
                )
            {
                --i;
            }
            assert(i > pos && "A compound that ends after pos starts after it");
        };

        //  i is now at the end of id's scope, so start scanning backwards
        //  until we find the first definite last uses
        --i;
        //bool found = false;
        auto branch_depth = 0;
        while (i > pos)
        {
            //  Drop skipped ranges
            while (pos_ranges.back().first >= i) {
                pos_ranges.pop_back();
            }
            //  Skip ranges where a use of id would name another declaration
            while (
                pos_ranges.back().within(i)
                && pos_ranges.back().skip()
                )
            {
                i = pos_ranges.back().first;
                pos_ranges.pop_back();
            }

            //  If found in a branch and we are at its start,
            //  pop out of any containing scope of the branch.
            //  A plain block containing the branch doesn't end the branch's
            //  search, any more than the function body does, so pop past it
            if (compound_sym const* comp = nullptr;
                branch_depth != 0
                && (comp = std::get_if<symbol::active::compound>(&symbols[i].sym))
                && comp->kind_ == compound_sym::is_true
                && branch_depth + 1 == symbols[i].depth
                )
            {
                while (
                    i > pos
                    && (
                        !(comp = std::get_if<symbol::active::compound>(&symbols[i].sym))
                        || comp->kind_ == compound_sym::is_scope
                        || branch_depth <= symbols[i].depth
                        || !symbols[i].start
                        )
                    )
                {
                    if (comp && !symbols[i].start) {
                        skip_ended_compound();
                    }
                    --i;
                }

                //  If found in a branch,
                //  keep popping to its sibling (false branch)
                //  or to its containing scope (true branch)
                if (
                    i > pos
                    && comp
                    && (
                        comp->kind_ == compound_sym::is_false
                        || comp->kind_ == compound_sym::is_true
                        )
                    )
                {
                    branch_depth = symbols[i].depth - 1;
                }
                else
                {
                    branch_depth = 0;
                }
                continue;
            }

            auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym);

            if (!is_a_use(sym))
            {
                --i;
                continue;
            }

            //  If found in a loop, it wasn't a last use
            //  Set up to pop out of the scope containing the loop
            //  Ranges of function expressions and hidden names inside the loop
            //  lie above it, so look past them; they are dropped with it
            auto loop = std::find_if(
                pos_ranges.rbegin(),
                pos_ranges.rend(),
                [&](pos_range const& r) { return r.is_loop && r.within(i); }
                );
            if (loop != pos_ranges.rend())
            {
                i = loop->first; // The scope to pop is the scope of the loop
                pos_ranges.erase(std::prev(loop.base()), pos_ranges.end());
            }
            else
            {
                definite_last_uses.emplace_back(
                    sym->identifier,
                    pass == passing_style::forward,
                    sym->safe_to_move
                    && (
                        !pass
                        || pass == passing_style::copy
                        || pass == passing_style::move
                        || pass == passing_style::forward
                        )
                    );

                //  Continue from a capture's function expression, so the
                //  branches its body contains aren't taken for ours
                if (auto capture = std::find_if(
                        capture_positions.begin(),
                        capture_positions.end(),
                        [&](capture_pos const& c) { return c.use == i; }
                        );
                    capture != capture_positions.end()
                    )
                {
                    i = capture->function_expression;
                }
            }
            //found = true;

            compound_sym const* comp = nullptr;

            //  Pop out of any containing scope of the last use
            for (auto found_depth = symbols[i--].depth;
                i > pos
                && (
                    !(comp = std::get_if<symbol::active::compound>(&symbols[i].sym))
                    || comp->kind_ == compound_sym::is_scope
                    || found_depth <= symbols[i].depth
                    || !symbols[i].start
                    );
                --i
                )
            {
                if (comp && !symbols[i].start) {
                    skip_ended_compound();
                }
            }
            assert(i <= pos || (comp && symbols[i].start));

            //  If found in a branch, record its depth
            if (
                i > pos
                && comp
                && comp->kind_ != compound_sym::is_scope
                )
            {
                branch_depth = symbols[i].depth - 1;
            }
        }

        //  This warning is noisy until we fix a couple of bugs,
        //  so disable it at least temporarily
        // 
        ////  If we arrived back at the declaration without finding a use
        ////  and this is a user-named object (not 'this', 'that', or '_')
        //if (
        //    !found
        //    && *id != "this"
        //    && *id != "that"
        //    && *id != "_"
        //    )
        //{
        //    errors.emplace_back(
        //        id->position(),
        //        "local variable '" + id->to_string() + "' is not used; consider changing its name to '_' to make it explicitly anonymous, or removing it entirely if its side effects are not needed"
        //    );
        //}
    }


    //  Check that local variable *id is initialized before use on all paths
    //  starting at the given position and depth in the symbol/scope table
    //
    //  TODO: After writing the first version of this, I realized that it could be
    //        simplified a lot by using a sentinel value to represent the base case like
    //        the others instead of as a special case. It's tempting to rewrite this now
    //        to do that cleanup, but the code is working and fully localized, so
    //        rewriting it wouldn't give any benefit, and I need to resist the urge to
    //        be distracted by goldplating when I could be implementing a new feature.
    //
    auto ensure_definitely_initialized(
        declaration_sym const* decl,
        int                    pos,
        int                    depth
    ) const
        -> bool
    {
        assert(decl);
        auto name = decl->identifier->to_string();

        struct selection_stack_entry{
            int pos;    // start of this selection statement

            struct branch {
                int  start;
                bool result = false;

                branch(int s, bool r) : start{s}, result{r} { }
            };
            std::vector<branch> branches;

            selection_stack_entry(int p) : pos{p} { }

            auto debug_print(std::ostream& o) const -> void
            {
                o << "Selection stack entry: " << pos << "\n";
                for (auto const& e : branches) {
                    o << "  ( " << e.start << " , " << e.result << " )\n";
                }
            }
        };
        std::vector<selection_stack_entry> selection_stack;

        std::vector<source_position> loop_stack;    // start of each active loop


        auto record_result = [&](token const* t) -> bool {
                if (!loop_stack.empty()) {
                    errors.emplace_back(
                        t->position(),
                        "local variable " + name
                        + " cannot be initialized inside a loop"
                    );
                    return false;
                }
                definite_initializations.push_back(t);
                return true;
            };


        for (
            ;
            pos < std::ssize(symbols) && symbols[pos].depth >= depth;
            ++pos
            )
        {
            switch (symbols[pos].sym.index()) {

            break;case symbol::active::declaration: {
                auto const& sym = std::get<symbol::active::declaration>(symbols[pos].sym);
                if (
                    sym.start
                    && sym.identifier
                    && *sym.identifier == *decl->identifier
                    )
                {
                    errors.emplace_back(
                        sym.identifier->position(),
                        "local variable " + sym.identifier->to_string()
                            + " cannot have the same name as an uninitialized"
                              " variable in the same function");
                }
            }

            break;case symbol::active::identifier: {
                auto const& sym = std::get<symbol::active::identifier>(symbols[pos].sym);
                assert (sym.identifier);

                //  A postcondition reads a named return value or an 'out'
                //  parameter as it is on exit, when every path has set it;
                //  what it captures on entry is not yet set
                if (
                    sym.in_postcondition
                    && !sym.is_captured
                    && (
                        decl->return_param
                        || (decl->parameter && decl->parameter->pass == passing_style::out)
                        )
                    )
                {
                    break;
                }

                if (sym.is_use()
                    && is_definite_initialization(sym.identifier)
                    && !decl->return_param
                    )
                {
                    errors.emplace_back(
                        sym.identifier->position(),
                        "local variable " + name
                            + " must be initialized before " + sym.identifier->to_string()
                            + " (local variables must be initialized in the order they are declared)"
                    );
                    return false;
                }

                //  If we find a use of this identifier
                if (*sym.identifier == *decl->identifier) {

                    //  If we're not inside a selection statement, we're at the top level --
                    //  just return true if it's an assignment to it, else return false
                    if (std::ssize(selection_stack) == 0) {
                        if (sym.standalone_assignment_to) {
                            if (!record_result(sym.identifier)) {
                                return false;
                            }
                        }
                        else {
                            errors.emplace_back(
                                sym.identifier->position(),
                                "local variable " + name
                                    + " is used before it was initialized");
                        }
                        return sym.standalone_assignment_to;
                    }

                    //  Else if we're inside a selection statement but still in the condition
                    //  portion (there are no branches entered yet)
                    else if (std::ssize(selection_stack.back().branches) == 0) {
                        //  If this is a top-level selection statement, handle it the same as
                        //  if we weren't an a selection statement
                        if (std::ssize(selection_stack) == 1) {
                            if (sym.standalone_assignment_to) {
                                if (!record_result(sym.identifier)) {
                                    return false;
                                }
                            }
                            else {
                                errors.emplace_back(
                                    sym.identifier->position(),
                                    "local variable " + name
                                        + " is used in a condition before it was initialized");
                            }
                            return sym.standalone_assignment_to;
                        }
                        //  Else we can skip the rest of this selection statement, and record
                        //  this as the result of the next outer selection statement's current branch
                        else {
                            selection_stack.pop_back();
                            assert (std::ssize(selection_stack.back().branches) > 0);
                            selection_stack.back().branches.back().result = sym.standalone_assignment_to;

                            const int this_depth = symbols[pos].depth;
                            while (symbols[pos + 1].depth >= this_depth) {
                                ++pos;
                            }
                        }
                    }

                    //  Else we're in a selection branch and can skip the rest of this branch
                    //  and record this as the result for the current branch
                    else {
                        if (sym.standalone_assignment_to) {
                            if (!record_result(sym.identifier)) {
                                return false;
                            }
                        }
                        else {
                            errors.emplace_back(
                                sym.identifier->position(),
                                "local variable " + name
                                    + " is used in a branch before it was initialized");
                        }
                        selection_stack.back().branches.back().result = sym.standalone_assignment_to;

                        //  The depth of this branch should always be the depth of
                        //  the current selection statement + 1
                        const int branch_depth = symbols[selection_stack.back().pos].depth + 1;
                        while (symbols[pos + 1].depth > branch_depth) {
                            ++pos;
                        }
                    }

                }
            }

            break;case symbol::active::selection: {
                auto const& sym = std::get<symbol::active::selection>(symbols[pos].sym);

                //  If we're starting a new selection statement, add a stack entry for it
                if (sym.start) {
                    selection_stack.emplace_back( pos );
                }

                //  If we're ending a selection statement, look at the partial results --
                //  they must all be false or all true, if they're a mix we are missing
                //  initializations on some path(s)
                else {
                    assert (std::ssize(selection_stack) > 0);

                    auto true_branches  = std::string{};
                    auto false_branches = std::string{};
                    for (auto const& b : selection_stack.back().branches)
                    {
                        //  If this is not an implicit 'else' branch (i.e., if lineno > 0)
                        if (symbols[b.start].position().lineno > 0) {
                            (b.result ? true_branches : false_branches)
                                += "\n  branch starting at line "
                                    + std::to_string(symbols[b.start].position().lineno);
                        }
                        else {
                            (b.result ? true_branches : false_branches)
                                += "\n  implicit else branch";
                        }
                    }

                    //  If none of the branches was true
                    if (true_branches.length() == 0)
                    {
                        selection_stack.pop_back();
                        //  Nothing else to do, just continue
                    }

                    //  Else if all of the branches were true
                    else if (false_branches.length() == 0)
                    {
                        //  If this is a top-level selection statement, handle it the same as
                        //  if we weren't an a selection statement
                        if (std::ssize(selection_stack) == 1) {
                            return true;
                        }
                        //  Else pop this selection statement, and record this as the result
                        //  of the next outer selection statement's current branch
                        else {
                            selection_stack.pop_back();
                            assert (std::ssize(selection_stack.back().branches) > 0);
                            selection_stack.back().branches.back().result = true;

                            //  And skip the rest of this branch
                            auto skip_depth = symbols[pos].depth - 1;
                            while (symbols[pos + 1].depth >= skip_depth) {
                                ++pos;
                            }
                        }
                    }

                    //  Else we found a missing initializion, report it and return false
                    else
                    {
                        errors.emplace_back(
                            decl->identifier->position(),
                            "local variable " + name
                                    + " must be initialized on both branches or neither branch");

                        assert (symbols[selection_stack.back().pos].sym.index() == symbol::active::selection);
                        auto const& sym = std::get<symbol::active::selection>(symbols[pos].sym);
                        errors.emplace_back(
                            sym.selection->identifier->position(),
                            "\"" + sym.selection->identifier->to_string()
                                + "\" initializes " + name
                                + " on:" + true_branches
                                + "\nbut not on:" + false_branches
                        );

                        return false;
                    }

                }
            }

            break;case symbol::active::compound: {
                auto const& sym = std::get<symbol::active::compound>(symbols[pos].sym);

                //  Track loop entries/exits
                if (sym.kind_ == sym.is_loop)
                {
                    if (sym.start) {
                        loop_stack.push_back( sym.position() );
                    }
                    else {
                        assert (!loop_stack.empty());
                        loop_stack.pop_back();
                    }
                }

                //  Else if we're at a selection
                else if (std::ssize(selection_stack) > 0) {
                    //  If this is a compound start with the current selection's depth
                    //  plus one, it's the start of one of the branches of that selection
                    if (
                        sym.start
                        && symbols[pos].depth == symbols[selection_stack.back().pos].depth+1
                        )
                    {
                        selection_stack.back().branches.emplace_back( pos, false );
                    }
                }
            }

            break;default:
                assert (false && "ICE: illegal symbol");
            }

        }

        errors.emplace_back(
            decl->identifier->position(),
            name
            + " - variable must be initialized on every branch path");
        return false;
    }


public:
    //-----------------------------------------------------------------------
    //  Per-node sema rules
    //

    auto check(qualified_id_node const& n)
    {
        //  Check for some incorrect uses of .
        if (auto decl = get_declaration_of(n.get_first_token(), true);
            decl && std::ssize(n.ids) > 1
            )
        {
            assert (decl->declaration);

            if (
                decl->declaration->is_object()
                && n.ids[1].scope_op
                && n.ids[1].scope_op->type() == lexeme::Scope
                )
            {
                errors.emplace_back(
                    n.position(),
                    "use '" + decl->identifier->to_string() + ".' to refer to an object member"
                );
                return false;
            }
        }

        return true;
    }


    auto check(postfix_expression_node const& n)
    {
        //  Check for some incorrect uses of :: or .
        if (auto decl = get_declaration_of(n.get_first_token_ignoring_this(), true);
            decl && !n.ops.empty()
            )
        {
            assert (decl->declaration);

            if (
                decl->declaration->is_type()
                && n.ops[0].op
                && (n.ops[0].op->type() == lexeme::Dot || n.ops[0].op->type() == lexeme::DotDot)
                )
            {
                errors.emplace_back(
                    n.position(),
                    "use '" + decl->identifier->to_string() + "::' to refer to a type member"
                );
                return false;
            }
        }

        if (
            n.expr->to_string() == "std::move"
            && n.starts_with_function_call_with_n_parameters(1)
            )
        {
            errors.emplace_back(
                n.position(),
                "std::move(one_argument) is not needed in Cpp2 - use 'move' parameters/arguments instead"
            );
            return false;
        }

        return true;
    }


    auto check(parameter_declaration_node const& n)
        -> bool
    {
        assert(n.declaration);

        auto type_name = std::string{};
        if (n.declaration->has_declared_return_type()) {
            auto object_type = n.declaration->get_object_type();
            assert(object_type);
            type_name = object_type->to_string();
        }

        if (
            n.ordinal == 2
            && !n.has_name("that")
            && n.declaration->parent_declaration
            && n.declaration->parent_declaration->has_name("operator=")
            && n.declaration->parent_declaration->parent_declaration
            && n.declaration->parent_declaration->parent_declaration->name()
            && type_name == *n.declaration->parent_declaration->parent_declaration->name()
            )
        {
            errors.emplace_back(
                n.position(),
                "if an 'operator=' second parameter is of the same type (here '" + type_name + "'), it must be named 'that'"
            );
            return false;
        }

        return true;
    }

    auto check(
        declaration_node const& n,
        bool                    emit_errors = true  // pass false to validate checks only
    )
        -> bool
    {
        const std::function emit_error = [this](source_position pos, std::string_view msg) {
            errors.emplace_back(pos, msg);
        };
        const std::function skip_error = [](source_position, std::string_view){};

        const auto handle_error = emit_errors ? emit_error : skip_error;

        if (n.is_ghost) {
            if (
                !(n.is_function() || n.is_object())
                || n.parent_is_type()
                || n.is_statement_parameter()
                )
            {
                handle_error(
                    n.position(),
                    "'ghost' is supported on parameters, functions, and local and namespace-scope objects only, for now"
                );
                return false;
            }
            if (n.is_function())
            {
                auto const& type = *std::get<declaration_node::a_function>(n.type);
                for (auto const& p : type.parameters->parameters) {
                    if (p->pass != passing_style::in) {
                        handle_error(p->position(), "a ghost function takes 'in' parameters only");
                        return false;
                    }
                }
                if (!n.is_constexpr && type.returns.index() != function_type_node::empty) {
                    handle_error(n.position(), "a ghost function with a result is written with '=='");
                    return false;
                }
            }
        }

        if (n.is_trusted && !n.is_function()) {
            handle_error(
                n.position(),
                "'trusted' applies to functions only, for now"
            );
            return false;
        }

        if (n.has_name("operator")) {
            handle_error(
                n.position(),
                "the name 'operator' is incomplete - did you mean to write an overloaded operator name like 'operator*' or 'operator++'?"
            );
            return false;
        }

        //  A 'singleton'-declarated object is only allowed at function local scope (aka "magic static")
        if (
            n.is_static
            && (
                !n.is_object()
                || !n.parent_is_function()
                )
            )
        {
            handle_error(
                n.position(),
                "an object declared as 'static' must be in a function body scope"
            );
            return false;
        }

        //  An object of deduced type must have an initializer
        if (
            n.is_object()
            && n.has_wildcard_type()
            && !n.has_initializer()
            )
        {
            handle_error(
                n.position(),
                "an object with a deduced type must have an = initializer"
            );
            return false;
        }

        //  An object initializer must be an expression
        if (
            n.is_object()
            && n.initializer
            && !n.initializer->is_expression()
            )
        {
            handle_error(
                n.position(),
                "an object initializer must be an expression"
            );
            return false;
        }

        //  A namespace must be initialized with a compound expression
        if (
            n.is_namespace()
            && (
                !n.initializer
                || !n.initializer->is_compound()
                )
            )
        {
            handle_error(
                n.position(),
                "a namespace must be = initialized with a { } body containing declarations"
            );
            return false;
        }

        //  A function body must be an expression-statement or a compound-statement
        if (
            n.is_function()
            && n.initializer
            && n.initializer->is_return()
            )
        {
            handle_error(
                n.position(),
                "a function with a single-expression body doesn't need to say 'return' - either omit 'return' or write a full { }-enclosed function body"
            );
            return false;
        }

        //  A nonvirtual and nondefaultable function must have an initializer
        if (
            n.is_function()
            && !n.is_virtual_function()
            && !n.is_defaultable_function()
            && !n.has_initializer()
            )
        {
            handle_error(
                n.position(),
                "a function must have a body ('=' initializer), unless it is virtual (has a 'virtual this' parameter) or is defaultable (operator== or operator<=>)"
            );
            return false;
        }

        if (
            n.is_type()
            && !n.parent_is_namespace()
            && !n.parent_is_type()
            )
        {
            handle_error(
                n.position(),
                "(temporary alpha limitation) a type must be in a namespace or type scope - function-local types are not yet supported"
            );
            return false;
        }

        //  A type scope variable must have a declared type
        if (
            n.parent_is_type()
            && n.has_wildcard_type()
            )
        {
            handle_error(
                n.position(),
                "a type scope variable must have a declared type"
            );
            return false;
        }

        //  A 'this' declaration must be an ordinary parameter or a type-scope object
        if (n.identifier && *n.identifier->identifier == "this")
        {
            if (
                n.is_template_parameter()
                || (
                    !n.is_parameter()
                    && !n.parent_is_type()
                    )
                )
            {
                handle_error(
                    n.identifier->position(),
                    "'this' may only be declared as an ordinary function parameter or type-scope (base) object"
                );
                return {};
            }
        }

        {
            auto this_index = n.index_of_parameter_named("this");
            auto that_index = n.index_of_parameter_named("that");

            if (this_index >= 0) {
                if (!n.parent_is_type()) {
                    handle_error(
                        n.position(),
                        "'this' must be the first parameter of a type-scope function"
                    );
                    return false;
                }
                if (this_index != 0) {
                    handle_error(
                        n.position(),
                        "'this' must be the first parameter"
                    );
                    return false;
                }
            }

            if (that_index >= 0) {
                if (!n.parent_is_type()) {
                    handle_error(
                        n.position(),
                        "'that' must be the second parameter of a type-scope function"
                    );
                    return false;
                }
                if (that_index != 1) {
                    handle_error(
                        n.position(),
                        "'that' must be the second parameter"
                    );
                    return false;
                }
            }
        }

        if (
            n.is_object()
            && n.has_wildcard_type()
            && n.parent_is_namespace()
            )
        {
            handle_error(
                n.identifier->position(),
                "namespace scope objects must have a concrete type, not a deduced type"
            );
            return false;
        }

        if (
            n.has_name("_")
            && !n.is_object()
            && !n.is_namespace()
            && !n.is_object_alias()
            )
        {
            handle_error(
                n.identifier->position(),
                "'_' (wildcard) may not be the name of a function or type - it may only be used as the name of an anonymous object, object alias, or namespace"
            );
            return false;
        }

        if (
            n.has_name("this")
            && n.parent_is_type()
            )
        {
            if (!n.is_object()) {
                handle_error(
                    n.position(),
                    "a member named 'this' declares a base subobject, and must be followed by a base type name"
                );
                return false;
            }

            if (
                !n.is_public()
                && !n.is_default_access()
                )
            {
                handle_error(
                    n.position(),
                    "a base type must be public (the default)"
                );
                return false;
            }

            if (n.has_wildcard_type())
            {
                handle_error(
                    n.position(),
                    "a base type must be a specific type, not a deduced type (omitted or '_'-wildcarded)"
                );
                return false;
            }
        }

        if (
            n.is_export()
            && !n.parent_is_namespace()
            )
        {
            errors.emplace_back(
                n.position(),
                "an export declaration is only allowed at namespace scope"
            );
            return false;
        }
        else if (
            !n.is_export()
            && !n.is_default_access()
            && !n.parent_is_type()
            )
        {
            handle_error(
                n.position(),
                "an access-specifier is only allowed on a type-scope (member) declaration"
            );
            return false;
        }

        if (n.is_constructor())
        {
            auto& func = std::get<declaration_node::a_function>(n.type);
            assert(
                func->parameters->ssize() > 0
                && (*func->parameters)[0]->has_name("this")
            );
            if ((*func->parameters)[0]->is_polymorphic()) {
                handle_error(
                    n.position(),
                    "a constructor may not be declared virtual, override, or final"
                );
                return false;
            }
        }

        if (
            n.is_function()
            && n.has_name()
            && n.parent_is_function()
            )
        {
            assert (n.identifier->get_token());
            auto name = n.identifier->get_token()->to_string();
            handle_error(
                n.position(),
                "(temporary alpha limitation) local functions like '" + name + ": (/*params*/) = {/*body*/}' are not currently supported - write a local variable initialized with an unnamed function like '" + name + " := :(/*params*/) = {/*body*/};' instead (add '=' and ';')"
            );
            return false;
        }

        //  Ban overloading operators &&, ||, and , (comma)
        if (
            n.identifier
            && n.is_function()
            && (
                n.has_name("operator&&")
                || n.has_name("operator||")
                || (n.has_name("operator&") && n.parameter_count() < 2)
                || n.has_name("operator,")
                )
            )
        {
            handle_error(
                n.position(),
                "overloading '" + n.name()->to_string() + "' is not allowed"
            );
            return false;
        }

        //  Require that ~/comparison/assignment operators must be members
        if (
            n.identifier
            && !n.is_function_with_this()
            && (
                //  Note re comparisons: The reason I'm restricting comparisons to be members
                //  is because with comparison symmetry (since C++20, derived from Cpp2)
                //  there's no longer a need for a type author to write them as nonmembers,
                //  and I want to discourage that habit by banning nonmembers. However, there
                //  could be a motivation to write them as nonmembers in the case where the
                //  type author doesn't provide them -- if that turns out to be important we
                //  can remove the restriction on nonmember comparisons here
                n.is_comparison()

                //  The following would be rejected anyway by the Cpp1 compiler,
                //  but including them here gives nicer and earlier error messages
                || n.has_name("operator~")
                || n.is_compound_assignment()
                )
            )
        {
            handle_error(
                n.position(),
                n.name()->to_string() + " must have 'this' as the first parameter"
            );
            return false;
        }

        //  If this is the main function, it must be 'main: ()' or 'main: (args)'
        if (
            n.identifier
            && n.has_name("main")
            && n.is_function()
            && n.is_global()
            )
        {
            auto& func = std::get<declaration_node::a_function>(n.type);
            auto& params = func->parameters->parameters;

            //  It's more readable to express this as positive condition here...
            if (
                //  There are no parameters
                params.empty()
                //  Or there's a single wildcard in-param named 'args'
                || (
                    params.size() == 1
                    && params[0]->has_name("args")
                    && params[0]->pass == passing_style::in
                    && params[0]->declaration->is_object()
                    && std::get<declaration_node::an_object>(params[0]->declaration->type)->is_wildcard()
                    )
                )
            {
                ;   // ok
            }
            //  ... and if it isn't that, then complain
            else
            {
                handle_error(
                    params[0]->position(),
                    "'main' must be declared as 'main: ()' with zero parameters, or 'main: (args)' with one parameter named 'args' for which the type 'std::vector<std::string_view>' will be deduced"
                );
                return false;
            }
        }

        if (n.has_name("operator="))
        {
            if (!n.is_function())
            {
                handle_error(
                    n.position(),
                    "'operator=' must be a function"
                );
                return false;
            }
            auto& func = std::get<declaration_node::a_function>(n.type);

            if (func->has_declared_return_type())
            {
                handle_error(
                    func->parameters->parameters[0]->position(),
                    "'operator=' may not have a declared return type"
                );
                return false;
            }

            if (func->parameters->ssize() == 0)
            {
                handle_error(
                    n.position(),
                    "an operator= function must have a parameter"
                );
                return false;
            }
            else if (
                (*func->parameters)[0]->has_name("this")
                && (*func->parameters)[0]->pass != passing_style::inout
                && (*func->parameters)[0]->pass != passing_style::out
                && (*func->parameters)[0]->pass != passing_style::move
                )
            {
                handle_error(
                    n.position(),
                    "an operator= function's 'this' parameter must be inout, out, or move"
                );
                return false;
            }

            if (
                func->parameters->ssize() > 1
                && (*func->parameters)[1]->has_name("that")
                && (*func->parameters)[1]->pass != passing_style::in
                && (*func->parameters)[1]->pass != passing_style::move
                )
            {
                handle_error(
                    n.position(),
                    "an operator= function's 'that' parameter must be in or move"
                );
                return false;
            }

            if (
                func->parameters->ssize() > 1
                && (*func->parameters)[0]->has_name("this")
                && (*func->parameters)[0]->pass == passing_style::move
                )
            {
                handle_error(
                    n.position(),
                    "a destructor may not have other parameters besides 'this'"
                );
                return false;
            }
        }

        for (auto& decl : n.get_nested_declarations())
        {
            if (decl->has_name("that"))
            {
                handle_error(
                    n.position(),
                    "'that' may not be used as a type scope name"
                );
                return false;
            }
        }

        if (
            n.is_binary_comparison_function()
            && !n.has_bool_return_type()
            )
        {
            handle_error(
                n.position(),
                n.name()->to_string() + " must return bool"
            );
            return false;
        }

        if (n.has_name("operator<=>")) {
            auto return_name = n.unnamed_return_type_to_string();
            if (
                return_name != "_"
                && return_name.find("strong_ordering" ) == return_name.npos
                && return_name.find("weak_ordering"   ) == return_name.npos
                && return_name.find("partial_ordering") == return_name.npos
                )
            {
                handle_error(
                    n.position(),
                    "operator<=> must return std::strong_ordering, std::weak_ordering, or std::partial_ordering"
                );
                return false;
            }
        }

        if (n.is_type()) {
            auto compound_stmt = n.initializer->get_if<compound_statement_node>();
            assert (compound_stmt);
            bool seen_function = false;
            for (auto& stmt : compound_stmt->statements) {
                if (
                    !stmt->is_declaration()
                    && !stmt->is_using()
                    && !stmt->is_type_invariant()
                    )
                {
                    handle_error(
                        stmt->position(),
                        "a user-defined type body must contain only declarations or 'using' statements, not other code"
                    );
                    return false;
                }
                auto stmt_decl = stmt->get_if<declaration_node>();
                //  If this is a declaration, check if it's a function
                if (stmt_decl && stmt_decl->is_function()) {
                    seen_function = true;
                }

                //  If this is called 'this', then make sure we haven't seen any functions
                if (
                    stmt_decl
                    && stmt_decl->has_name("this")
                    && seen_function
                    )
                {
                    handle_error(
                        stmt->position(),
                        "a type cannot declare a parent after defining a function"
                    );
                    return false;
                }
            }
        }

        return true;
    }


    //  What a coroutine can't be: C++'s own rules, said in Cpp2's words, and
    //  those that keep its parameters and captures alive while it is suspended
    std::set<function_type_node const*> refused_coroutines;

    auto check_coroutine(function_type_node const& n)
        -> bool
    {
        auto const& decl = *n.my_decl;
        auto refuse = [&](std::string const& why) {
            //  A function is checked as it is declared and again as it is defined
            if (refused_coroutines.insert(&n).second) {
                errors.emplace_back(n.coroutine_keyword->position(), why);
            }
            return false;
        };

        if (n.is_constructor() || decl.has_name("operator=")) {
            return refuse("a constructor, assignment or destructor cannot be a coroutine");
        }
        if (!decl.get_parent() && decl.has_name("main")) {
            return refuse("'main' cannot be a coroutine");
        }
        if (decl.is_constexpr) {
            return refuse("a coroutine cannot be constexpr (declared with '==')");
        }
        if (n.returns.index() == function_type_node::list) {
            return refuse("a coroutine cannot have named return values - co_return a value instead");
        }
        if (n.has_deduced_return_type()) {
            return refuse("a coroutine must declare its return type, such as '-> task<int>'");
        }
        if (n.has_postconditions()) {
            return refuse("a coroutine cannot have a postcondition");
        }
        if (decl.initializer && !decl.initializer->is_compound()) {
            return refuse("a coroutine needs a body in braces");
        }
        if (!decl.identifier && !decl.captures.members.empty()) {
            return refuse("a coroutine lambda cannot capture ('$') - what it captures lives in the lambda object, which may be gone while the coroutine is suspended; pass the values as parameters");
        }

        for (auto const& parameter : n.parameters->parameters) {
            auto const pass = parameter->direction();
            if (
                !parameter->has_name("this")
                && (
                    pass == passing_style::inout
                    || pass == passing_style::out
                    || pass == passing_style::forward
                    || pass == passing_style::in_ref
                    )
                )
            {
                return refuse(
                    "a coroutine's parameter cannot be '" + std::string{to_string_view(pass)}
                    + "' - the caller's object may be gone when it resumes; take it by 'copy' or 'move'"
                );
            }
        }

        return true;
    }


    auto check(function_type_node const& n)
        -> bool
    {
        assert(n.parameters);

        //  An increment/decrement function must have a single 'inout' parameter,
        //  and if it's a member flag it if we know the type is not copyable
        if (n.is_increment_or_decrement())
        {
            if (
                (*n.parameters).ssize() != 1
                || (*n.parameters)[0]->direction() != passing_style::inout
                )
            {
                errors.emplace_back(
                    n.position(),
                    "a user-defined " + n.my_decl->name()->to_string() + " must have a single 'inout' parameter"
                );
                return false;
            }

            if (n.has_deduced_return_type()) {
                errors.emplace_back(
                    n.position(),
                    "a user-defined " + n.my_decl->name()->to_string() + " must have a specific (not deduced) return type"
                );
                return false;
            }
        }

        if (n.coroutine_keyword && !check_coroutine(n)) {
            return false;
        }

        //  If the first parameter is 'out this', it must be a constructor.
        if (
            !n.is_constructor()
            && (*n.parameters).ssize() > 0
            && (*n.parameters)[0]->has_name("this")
            && (*n.parameters)[0]->direction() == passing_style::out
            )
        {
            errors.emplace_back(
                n.position(),
                "a function with an 'out this' parameter must be a constructor"
            );
            return false;
        }

        return true;
    }


    auto check(statement_node const& n)
        -> bool
    {
        if (auto expr_stmt = n.get_if<expression_statement_node>();
            expr_stmt
            && n.compound_parent
            && (
                expr_stmt->expr->is_identifier()
                || expr_stmt->expr->is_id_expression()
                || expr_stmt->expr->is_literal()
                )
            )
        {
            errors.emplace_back(
                n.position(),
                "unused literal or identifier"
            );
            return false;
        }

        return true;
    }


    auto check(compound_statement_node const& n)
        -> bool
    {
        for (auto& h: n.handlers)
        {
            if (h.param->pass != passing_style::in)
            {
                errors.emplace_back(
                    n.position(),
                    "a catch handler handler must be an 'in' parameter"
                );
                return false;
            }
        }

        return true;
    }


    //-----------------------------------------------------------------------
    //  Visitor functions
    //
    int                               scope_depth                              = 0;
    int                               safe_to_move_context                     = 1;
    int                               function_expression_count                = 0;
    std::vector<int>                  function_expressions                     = {0};
    //  For each function expression being visited, the use scope it is
    //  written in, where its captures are evaluated
    std::vector<int>                  function_expression_scopes               = {};
    bool                              started_standalone_assignment_expression = false;
    bool                              started_postfix_expression               = false;
    std::vector<bool>                 started_postfix_operators_               = {false};
    bool                              started_prefix_operators                 = false;
    bool                              is_out_expression                        = false;
    bool                              inside_next_expression                   = false;
    std::vector<bool>                 inside_parameter_list                    = {};
    std::vector<bool>                 inside_parameter_identifier              = {};
    bool                              inside_returns_list                      = false;
    bool                              just_entered_for                         = false;
    token const*                      prev_token                               = nullptr;
    token const*                      prev2_token                              = nullptr;
    token const*                      accessed_member_for_ufcs                 = nullptr;
    parameter_declaration_node const* inside_out_parameter                     = {};
    std::vector<std::pair<int, int>>  uses_in_expression                       = {};
    std::vector<std::pair<int, int>>  uses_at_postfix_expression               = {};
    std::vector<std::vector<int>>     indices_of_uses_per_scope                = {{}};
    std::vector<std::vector<int>>     indices_of_activations_per_scope         = {{}};

    auto started_postfix_operators() -> bool
    {
        assert(!started_postfix_operators_.empty());
        return started_postfix_operators_.back();
    }

    auto push(std::vector<std::pair<int, int>>& uses) -> void
    {
        uses.emplace_back(
            unchecked_narrow<int>(std::ssize(indices_of_uses_per_scope) - 1),
            unchecked_narrow<int>(std::ssize(indices_of_uses_per_scope.back()))
        );
    }

    auto get(std::vector<std::pair<int, int>>& uses) -> std::span<const int>
    {
        assert(!uses.empty());
        auto [i, j] = uses.back();
        return std::span{indices_of_uses_per_scope[i]}.subspan(j);
    }

    //  Mark uses that are not safe to move: uses of one name in one expression
    //  whose order C++ doesn't fix, such as the operands of most operators
    //  and the arguments of a call (each starts a safe-to-move context), since
    //  moving at either may leave the other a moved-from value. A capture is
    //  evaluated with its function expression, so two function expressions
    //  capturing the name, or a capture beside a plain use, count too; only
    //  the captures of one closure are evaluated together
    auto pop_uses_in_expression() -> void
    {
        auto identifier = [](symbol& s) { return &std::get<symbol::active::identifier>(s.sym); };

        auto range = get(uses_in_expression);
        for (auto i : range)
        {
            auto x = identifier(symbols[i]);
            for (auto j : range)
            {
                auto y = identifier(symbols[j]);
                if (
                    i != j
                    && *x->identifier == *y->identifier
                    && x->safe_to_move_context != y->safe_to_move_context
                    && !(
                        x->is_captured
                        && y->is_captured
                        && x->function_expression == y->function_expression
                        )
                    )
                {
                    x->safe_to_move = false;
                    y->safe_to_move = false;
                }
            }
        }

        uses_in_expression.pop_back();
    }

    auto push_lifetime_scope() -> void
    {
        indices_of_uses_per_scope.emplace_back();
        indices_of_activations_per_scope.emplace_back();
        current_declarations.push_back( nullptr );  // represent a lifetime scope as a null declaration
    }

    auto push_use(identifier_sym sym) -> void
    {
        assert(!indices_of_uses_per_scope.empty());
        assert(sym.is_use());
        assert(sym.identifier);

        sym.in_postcondition = inside_postcondition;
        indices_of_uses_per_scope.back().push_back(cpp2::unchecked_narrow<int>(std::ssize(symbols)));
        symbols.emplace_back(scope_depth, sym);
    }

    auto push_activation(declaration_sym decl) -> void
    {
        assert(!indices_of_activations_per_scope.empty());
        assert(decl.start);

        if (
            decl.identifier
            && *decl.identifier != "_"
            )
        {
            indices_of_activations_per_scope.back().push_back(cpp2::unchecked_narrow<int>(std::ssize(symbols)));
        }
        symbols.emplace_back(scope_depth, decl);
    }

    auto push_activation(identifier_sym sym) -> void
    {
        assert(!indices_of_activations_per_scope.empty());
        assert(sym.is_using_declaration());
        assert(sym.identifier);

        indices_of_activations_per_scope.back().push_back(cpp2::unchecked_narrow<int>(std::ssize(symbols)));
        symbols.emplace_back(scope_depth, sym);
    }

    auto pop_lifetime_scope() -> void
    {
        assert(!indices_of_uses_per_scope.empty());
        assert(!indices_of_activations_per_scope.empty());

        for (auto i : indices_of_activations_per_scope.back()) {
            if (auto decl = std::get_if<symbol::active::declaration>(&symbols[i].sym))
            {
                symbols.emplace_back( scope_depth, identifier_sym( false, decl->identifier, identifier_sym::deactivation ) );
            }
            else if (auto sym = std::get_if<symbol::active::identifier>(&symbols[i].sym))
            {
                symbols.emplace_back( scope_depth, identifier_sym( false, sym->identifier, identifier_sym::deactivation ) );
            }
        }

        //  All the scope-local names stay active for lookup until the end of their scope
        while (
            !current_declarations.empty() 
            && current_declarations.back() != nullptr
            )
        {
            current_declarations.pop_back();
        }
        if (!current_declarations.empty()) {
            assert(current_declarations.back() == nullptr); // we're popping a lifetime scope
            current_declarations.pop_back();
        }

        indices_of_uses_per_scope.pop_back();
        indices_of_activations_per_scope.pop_back();
    }

    auto end(translation_unit_node const&, int) -> void
    {
        assert(uses_in_expression.empty());
        assert(uses_at_postfix_expression.empty());
        assert(started_postfix_operators_.size() == 1);
        assert(indices_of_uses_per_scope.size() == 1);
        assert(indices_of_activations_per_scope.size() == 1);
    }

    auto start(next_expression_tag const&, int) -> void
    {
        inside_next_expression = true;
    }

    auto end(next_expression_tag  const&, int) -> void
    {
        inside_next_expression = false;
    }

    auto start(parameter_declaration_list_node const& n, int) -> void
    {
        inside_parameter_list.push_back( true );
        if (
            !n.in_function_typeid 
            && !n.in_template_param_list
            ) 
        {
            push_lifetime_scope();
        }
    }

    auto end(parameter_declaration_list_node const&, int) -> void
    {
        assert (!inside_parameter_list.empty());
        inside_parameter_list.pop_back();
    }

    auto start(declaration_identifier_tag const&, int) -> void
    {
        inside_parameter_identifier.push_back( !inside_parameter_list.empty() );
    }

    auto end(declaration_identifier_tag const&, int) -> void
    {
        assert (!inside_parameter_identifier.empty());
        inside_parameter_identifier.pop_back();
    }

    auto start(parameter_declaration_node const& n, int) -> void
    {
        //  Ignore parameters in function type-ids and local templates
        if (
            n.is_in_function_typeid()
            || n.is_in_template_param_list()
            )
        {
            return;
        }

        if (
            //  If it's an 'out' parameter
            (
                !inside_returns_list
                && n.pass == passing_style::out
                )
            //  Or it's an uninitialized 'out' return value
            || (
                inside_returns_list
                && n.pass == passing_style::out
                && !n.declaration->initializer
                )
            )
        {
            inside_out_parameter = &n;
        }

        if (n.pass != passing_style::out) {
            push_activation( declaration_sym( true, n.declaration.get(), n.declaration->name(), n.declaration->initializer.get(), &n, false, inside_returns_list));
            current_declarations.push_back( &symbols.back().as_declaration() );
        }
    }

    auto end(parameter_declaration_node const&, int) -> void
    {
        inside_out_parameter = {};
    }

    auto start(expression_list_node::term const&n, int) -> void
    {
        is_out_expression = (n.pass == passing_style::out);
        //  Each argument is evaluated in no set order with the others
        ++safe_to_move_context;
    }

    auto start(function_returns_tag const&, int) -> void
    {
        inside_returns_list = true;
    }

    auto end(function_returns_tag const&, int) -> void
    {
        inside_returns_list = false;
    }

    auto start(contract_node const& n, int) -> void
    {
        inside_postcondition = *n.kind == "post";

        if (n.is_proof()) {
            if (candidates.open.empty()) {
                candidates.outside_functions.push_back(&n);
            }
            //  Every function around the contract opts in, so that a proof
            //  written inside a function expression is refused, not skipped
            for (auto i : candidates.open) {
                candidates.functions[i].proves = true;
            }
        }
    }

    auto end(contract_node const&, int) -> void
    {
        inside_postcondition = false;
    }

    auto start(iteration_statement_node const& n, int) -> void
    {
        active_iterations.push_back(&n);
        if (*n.identifier != "for") {
             symbols.emplace_back( scope_depth, identifier_sym( false, n.identifier ) );
        }
    }

    auto end(iteration_statement_node const& n, int) -> void
    {
        symbols.emplace_back( scope_depth, identifier_sym( false, n.identifier, identifier_sym::deactivation ) );
        active_iterations.pop_back();
    }

    auto start(loop_body_tag const& n, int) -> void
    {
        assert(*n.n->identifier == "for");
        symbols.emplace_back( scope_depth, identifier_sym( false, n.n->identifier ) );
        push_lifetime_scope();
        just_entered_for = true;
    }

    auto end(loop_body_tag const&, int) -> void
    {
        pop_lifetime_scope();
    }

    //  Whether a function opts in to verification, so it may hold ghost code
    auto proves(declaration_node const* function) const
        -> bool
    {
        if (!function || !function->identifier) {
            return false;   //  including a function expression
        }
        if (function->is_ghost) {
            return true;
        }
        for (auto const& c : candidates.functions) {
            if (c.decl == function) {
                return c.proves;
            }
        }
        return false;
    }

    static auto ghost_parameter_of(declaration_node const& function, token const& name)
        -> std::optional<bool>
    {
        if (!function.is_function()) {
            return {};
        }
        for (auto const& p : std::get<declaration_node::a_function>(function.type)->parameters->parameters) {
            if (p->has_name(name.as_string_view())) {
                return p->declaration->is_ghost;
            }
        }
        return {};
    }

    static auto has_ghost_parameter(declaration_node const& function)
        -> bool
    {
        if (!function.is_function()) {
            return false;
        }
        for (auto const& p : std::get<declaration_node::a_function>(function.type)->parameters->parameters) {
            if (p->declaration->is_ghost) {
                return true;
            }
        }
        return false;
    }

    //  Whether an unqualified name, used in 'function', names something ghost
    auto is_ghost_name(token const& name, declaration_node const* function) const
        -> bool
    {
        auto const found = get_declaration_of(name, true);
        auto const decl  = found ? found->declaration : nullptr;
        if (decl && !decl->is_parameter() && decl->is_object() && decl->parent_is_function()) {
            return decl->is_ghost;
        }
        if (function) {
            if (auto const p = ghost_parameter_of(*function, name)) {
                return *p;
            }
        }
        if (decl) {
            return decl->is_ghost;
        }
        return ghost_function_names.contains(name.as_string_view());
    }

    //  An assignment, '++' or '--' of something ghost, or a call of a ghost
    //  function, written as a statement: the C++ leaves it out
    auto is_ghost_statement(statement_node const& n, declaration_node const* function) const
        -> bool
    {
        if (n.statement.index() != statement_node::expression) {
            return false;
        }
        auto const& e = *std::get<statement_node::expression>(n.statement)->expr->expr;
        auto const  p = e.expr->get_postfix_expression_node();
        if (!p || p->expr->expr.index() != primary_expression_node::id_expression) {
            return false;
        }
        auto const name = p->expr->get_token();
        if (!name) {
            return false;
        }

        auto const whole = e.expr->to_string();
        auto const text  = name->to_string();

        if (p->ops.size() == 1 && p->ops.front().op->type() == lexeme::LeftParen) {
            return
                e.terms.empty()
                && whole.starts_with(text + "(")
                && whole.ends_with(")")
                && ghost_function_names.contains(text);
        }

        auto const assigns =
            p->ops.empty() && !e.terms.empty() && whole == text;
        auto const steps =
            p->ops.size() == 1 && e.terms.empty() && (whole == text + "++" || whole == text + "--");

        return (assigns || steps) && is_ghost_name(*name, function);
    }

    //  Whether a contract's condition names something ghost
    auto names_ghost(contract_node const& c, declaration_node const* function) const
        -> bool
    {
        auto names = identifier_finder{};
        c.condition->visit(names, 0);
        return std::ranges::any_of(names.found, [&](token const* t) {
            return is_ghost_name(*t, function);
        });
    }

    auto start(declaration_node const& n, int) -> void
    {
        if (n.is_function()) {
            candidates.open.push_back(candidates.functions.size());
            candidates.functions.push_back({ &n });
            if (n.is_ghost && n.identifier) {
                ghost_function_names.insert(n.identifier->to_string());
            }
            if (has_ghost_parameter(n) && n.identifier) {
                ghost_suffixed_names.insert(n.identifier.get());
            }
        }

        //  'name: type == value;' is an object alias
        if (n.is_object_alias() && n.identifier && n.parent_is_namespace()) {
            candidates.constants.push_back(&n);
        }

        if (n.is_type() && n.identifier && n.parent_is_namespace()) {
            candidates.types.push_back(&n);
        }

        if (n.is_function() && n.has_name("old")) {
            declares_function_named_old = true;
        }

        if (n.is_function_expression()) {
            function_expressions.push_back(++function_expression_count);
            function_expression_scopes.push_back(unchecked_narrow<int>(std::ssize(indices_of_uses_per_scope) - 1));
        }

        //  Skip the first declaration after entering a 'for',
        //  which is the for loop parameter - it's always
        //  guaranteed to be initialized by the language
        if (just_entered_for) {
            just_entered_for = false;
            return;
        }

        if (
            //  Skip aliases
            !n.is_alias()
            //  Skip type scope (member) variables
            && !(n.parent_is_type() && n.is_object())
            //  Skip unnamed variables
            && (
                n.identifier
                || n.is_function_expression()
                )
            //  Skip non-out parameters
            && (
                inside_parameter_list.empty()
                || inside_out_parameter
                )
            //  Skip local variables that are pointers/etc. to functions
            //&& !n.is_object_with_function_typeid()
            )
        {
            push_activation( declaration_sym( true, &n, n.name(), n.initializer.get(), inside_out_parameter, false, inside_returns_list ) );
            current_declarations.push_back( &symbols.back().as_declaration() );
            if (!n.is_object()) {
                ++scope_depth;
            }
        }
    }

    auto end(declaration_node const& n, int) -> void
    {
        if (n.is_function()) {
            candidates.open.pop_back();
        }

        if (n.is_function_expression()) {
            assert(std::ssize(function_expressions) > 1);
            function_expressions.pop_back();
            function_expression_scopes.pop_back();
        }

        if (auto f = std::get_if<declaration_node::a_function>(&n.type)) {
            if (std::get_if<function_type_node::list>(&(*f)->returns)) {
                pop_lifetime_scope();
            }
            pop_lifetime_scope();
        }

        if (
            //  Skip aliases
            !n.is_alias()
            //  Skip type scope (member) variables
            && !(n.parent_is_type() && n.is_object())
            //  Skip unnamed variables
            && (
                n.identifier
                || n.is_function_expression()
                )
            //  Skip non-out parameters
            && (
                inside_parameter_list.empty()
                || inside_out_parameter
                )
            //  Skip local variables that are pointers/etc. to functions
            //&& !n.is_object_with_function_typeid()
            )
        {
            symbols.emplace_back( scope_depth, declaration_sym( false, &n, nullptr, nullptr, inside_out_parameter, false, inside_returns_list ) );

            //  All scoped entities stay active for lookup until the end of their enclosing
            //  entity -- so we only remove nested entities, not the current entity
            while (
                !current_declarations.back()
                || current_declarations.back()->declaration != &n
                )
            {
                current_declarations.pop_back();
            }
            assert(
                current_declarations.back()
                && current_declarations.back()->declaration == &n   // we're popping the corresponding declaration
            );

            if (!n.is_object()) {
                --scope_depth;
            }
        }
    }

    auto is_binary_operator(lexeme l) -> bool {
        switch (l) {
        break;case lexeme::PlusPlus:
              case lexeme::MinusMinus:
              case lexeme::Arrow:
              case lexeme::Tilde:
              case lexeme::Not:         return false;
        break;case lexeme::Plus:
              case lexeme::Minus:       return !started_prefix_operators;
        break;case lexeme::Multiply:
              case lexeme::Ampersand:   return !started_postfix_operators();
        break;default:                  return is_operator(l);
        }
    }

    auto start(token const& t, int) -> void
    {
        //  By giving tokens an order during sema
        //  generated code can be equally checked
        t.set_global_token_order( global_token_counter );

        auto guard = finally([&]() {
            prev2_token = prev_token;
            prev_token = &t;
        });

        if (
            is_binary_operator(t.type())
            || (
                t.type() == cpp2::lexeme::Keyword
                && (
                    t == "is"
                    || t == "as"
                    )
                )
            )
        {
            ++safe_to_move_context;
        }

        //  Mark captures. A capture is also a use in the scope the function
        //  expression is written in, where it is evaluated, so the
        //  expression around the function expression sees it
        if (t.type() == lexeme::Dollar)
        {
            auto captured = std::vector<int>(
                get(uses_at_postfix_expression).begin(),
                get(uses_at_postfix_expression).end()
            );
            for (auto i : captured)
            {
                auto& sym = std::get<symbol::active::identifier>(symbols[i].sym);
                assert(sym.is_use());
                if (!sym.is_captured && !function_expression_scopes.empty()) {
                    indices_of_uses_per_scope[function_expression_scopes.back()].push_back(i);
                }
                sym.is_captured = true;
            }
        }

        //  Further look at variable identifiers only
        if (
            t.type() != lexeme::Identifier
            && t != "this"
            && !accessed_member_for_ufcs
            )
        {
            return;
        }

        //  If normal name lookup finds this name from here,
        //  remember its point of declaration
        auto in_current_function = true;
        auto found_this          = static_cast<declaration_sym const*>( nullptr );
        auto prev_token_was_this = false;
        auto i = current_declarations.rbegin();
        for (
            ;
            i != current_declarations.rend();
            ++i
            )
        {
            //  Ignore null == scope begin/end, that's a placeholder not a real declaration
            if (*i == nullptr) {
                continue;
            }

            //  If we're going beyond the initial named function, remember that
            if (
                (
                    (*i)->declaration->is_function()
                    || (*i)->declaration->is_type()
                    || (*i)->declaration->is_namespace()
                    )
                && (*i)->declaration->identifier
                )
            {
                in_current_function = false;
            }

            //  Else:
            //  If we found it exactly
            if ((*i)->declaration->has_name(t))
            {
                //  SUCCESS: Break and record it
                break;
            }

            //  Else:

            //  If we reached a 'move this' parameter, look it up in the type members
            if (
                !found_this
                && (*i)->declaration->has_name("this")
                && (*i)->parameter
                && (*i)->parameter->pass == passing_style::move // TODO: consider removing this
                )
            {
                if (auto n = (*i)->declaration;
                    (*i)->parameter
                    && (*i)->parameter->pass == passing_style::move
                    && n
                    && n->parent_is_function()
                    && (n = n->parent_declaration)->parent_is_type()
                    && n->my_statement
                    && n->my_statement->compound_parent
                    && std::any_of(
                            n->my_statement->compound_parent->statements.begin(),
                            n->my_statement->compound_parent->statements.end(),
                            [&t, n](std::unique_ptr<statement_node> const& s) mutable {
                                return s
                                        && s->statement.index() == statement_node::declaration
                                        && (n = &*std::get<statement_node::declaration>(s->statement))->identifier
                                        && n->identifier->to_string() == t;
                            })
                    )
                {
                    //  PARTIAL SUCCESS: Record the location of 'this' and keep going
                    //
                    found_this = *i;
                    prev_token_was_this = 
                        *prev2_token == "this"
                        && (prev_token->type() == lexeme::Dot || prev_token->type() == lexeme::DotDot)
                        ;
                }
            }
        }

        if (i != current_declarations.rend()) {
            declaration_of[&t] = {
                *i,
                in_current_function && (*i)->declaration->parent_is_function(),
                prev_token_was_this,
                found_this
            };
        }
        else if (found_this) {
            declaration_of[&t] = {
                nullptr,
                false,
                prev_token_was_this,
                found_this
            };
        }


        auto started_member_access =
            prev_token
            && (prev_token->type() == lexeme::Dot || prev_token->type() == lexeme::DotDot);
        auto started_this_member_access =
            started_member_access
            && prev2_token
            && *prev2_token == "this";

        //  If this is the first identifier since we started a new assignment,
        //  expression, then it's the left-hand side (target) of the assignment
        if (started_standalone_assignment_expression)
        {
            push_use( identifier_sym( true, &t ) );
            started_standalone_assignment_expression = false;   // we were the consumer for this information
        }

        //  If this is the first identifier since we saw an `out` expression,
        //  then it's the argument of the `out` expression
        //  TODO: for now we just take the first identifier, and we should make
        //  this an id-expression and add a sema rule to disallow complex expressions
        else if (is_out_expression)
        {
            push_use( identifier_sym( true, &t ) );
            is_out_expression = false;
        }

        //  Otherwise it's just an identifier use (if it's not a parameter name) and
        //  it's the first identifier of a postfix_expressions
        //  or the function name in a UFCS expression
        else if (
            started_postfix_expression
            || started_member_access
            || started_this_member_access
            || accessed_member_for_ufcs
            )
        {
            started_postfix_expression = false;
            if (inside_parameter_identifier.empty())
            {
                //  Put this into the table if it's a use of an object in scope
                //  or it's a 'copy' parameter (but to be a use it must be after
                //  the declaration, not the token in the decl's name itself)
                //  including an implicit 'this' access of a member name
                auto push_use = [&](token const* u, bool is_dot_access = false) {
                    auto use = identifier_sym(
                        false,
                        u,
                        {},
                        !inside_next_expression,
                        safe_to_move_context,
                        is_dot_access
                    );
                    use.function_expression = function_expressions.back();
                    this->push_use( use );
                };
                //  A member named like a local is a UFCS use of that local
                //  only if a call follows it. Any other token ends the member
                //  access and starts what comes next, which may itself be a
                //  use (r.x, then v in v.go()), so it is still looked up
                if (accessed_member_for_ufcs && t == "(") {
                    push_use(accessed_member_for_ufcs, true);
                    accessed_member_for_ufcs = nullptr;
                }
                else {
                    accessed_member_for_ufcs = nullptr;
                    if (auto decl = get_declaration_of(t, false, !started_this_member_access);
                        decl
                        && decl->declaration->name() != &t
                        )
                    {
                        if (!started_member_access) {
                            push_use(&t);
                        }
                        else {
                            accessed_member_for_ufcs = &t;
                        }
                    }
                }
            }
        }
    }

    auto end(statement_node const& n, int) -> void
    {
        if (n.parameters) {
            pop_lifetime_scope();
        }
    }

    auto start(using_statement_node const& n, int) -> void
    {
        //  An exported using, like an exported declaration, belongs at
        //  namespace scope: the nearest enclosing declaration (lifetime
        //  scopes, which a namespace's body opens too, don't count) is a
        //  namespace, or there is none
        if (n.export_)
        {
            auto enclosing = std::find_if(
                current_declarations.rbegin(),
                current_declarations.rend(),
                [](declaration_sym const* d) { return d != nullptr; }
                );
            if (
                enclosing != current_declarations.rend()
                && !(*enclosing)->declaration->is_namespace()
                )
            {
                errors.emplace_back(
                    n.position(),
                    "an export declaration is only allowed at namespace scope"
                );
            }
        }

        if (auto id = get_if<id_expression_node::qualified>(&n.id->id);
            !n.for_namespace()
            && id
            )
        {
            push_activation( identifier_sym( false, (*id)->ids.back().id->identifier, identifier_sym::using_declaration ) );
        }
    }

    auto start(selection_statement_node const& n, int) -> void
    {
        active_selections.push_back( &n );
        symbols.emplace_back( scope_depth, selection_sym{ true, active_selections.back() } );
        ++scope_depth;
    }

    auto end(selection_statement_node const&, int) -> void
    {
        symbols.emplace_back( scope_depth, selection_sym{ false, active_selections.back() } );
        active_selections.pop_back();
        --scope_depth;
    }

    auto kind_of(compound_statement_node const& n)
        -> compound_sym::kind
    {
        auto kind = compound_sym::is_scope;

        if (
            !active_iterations.empty()
            && active_iterations.back()->statements.get() == &n
            )
        {
            kind = compound_sym::is_loop;
        }

        else if (!active_selections.empty())
        {
            assert(active_selections.back()->true_branch);
            if (active_selections.back()->true_branch.get() == &n)
            {
                kind = compound_sym::is_true;
            }
            if (
                active_selections.back()->false_branch
                && active_selections.back()->false_branch.get() == &n
                )
            {
                kind = compound_sym::is_false;
            }
        }

        return kind;
    }

    auto start(compound_statement_node const& n, int) -> void
    {
        symbols.emplace_back(
            scope_depth,
            compound_sym{ true, &n, kind_of(n) }
        );
        ++scope_depth;
        push_lifetime_scope();
    }

    auto end(compound_statement_node const& n, int) -> void
    {
        pop_lifetime_scope();
        symbols.emplace_back(
            scope_depth,
            compound_sym{ false, &n, kind_of(n) }
        );
        --scope_depth;
    }

    template<typename T> auto start(T const&, int) -> void
        requires std::is_same_v<T, expression_node>
                 || std::is_same_v<T, logical_or_expression_node>
    {
        push(uses_in_expression);
    }

    template<typename T> auto end(T const&, int) -> void
        requires std::is_same_v<T, expression_node>
                 || std::is_same_v<T, logical_or_expression_node>
    {
        pop_uses_in_expression();
    }

    auto start(assignment_expression_node const& n, int) -> void
    {
        if (
            n.is_standalone_expression()
            && n.lhs_is_id_expression()
            && std::ssize(n.terms) > 0
            )
        {
            assert (n.terms.front().op);
            if (n.terms.front().op->type() == lexeme::Assignment) {
                started_standalone_assignment_expression = true;
            }
        }
    }

    auto start(bit_and_expression_node const&, int) -> void
    {
        started_postfix_operators_.push_back(false);
    }

    auto end(bit_and_expression_node const&, int) -> void
    {
        started_postfix_operators_.pop_back();
    }

    auto start(prefix_expression_node const&, int) -> void
    {
        started_prefix_operators = true;
    }

    auto start(postfix_expression_node const& n, int) -> void
    {
        if (n.old_token) {
            old_expressions.push_back(n.old_token);
        }

        started_prefix_operators = false;
        started_postfix_operators_.push_back(true);
        if (auto id = std::get_if<primary_expression_node::id_expression>(&n.expr->expr)) {
            started_postfix_expression = (*id)->is_unqualified();
        }
        push(uses_at_postfix_expression);
    }

    auto end(postfix_expression_node const&, int) -> void
    {
        started_postfix_operators_.pop_back();
        uses_at_postfix_expression.pop_back();
    }

    auto start(auto const&, int) -> void
    {
        //  Ignore other node types
    }

    auto end(auto const&, int) -> void
    {
        //  Ignore other node types
    }
};


//-----------------------------------------------------------------------
//
//  Use after move (helixsolara/cppfront fork)
//
//  After 'move x', where x is a local or parameter of the function, any
//  use of x is refused if every path to it moved x and gave it no new
//  value. A move on only some paths isn't reported, so that code whose
//  branches are correlated stays valid.
//
//-----------------------------------------------------------------------
//
class moved_from_checker
{
    //  Each local that has been moved from, and the 'move'd name
    using state = std::map<declaration_node const*, token const*>;

    //  Empty where no path arrives, as after 'return'
    using flow = std::optional<state>;

    struct use_of {
        token const*            name;
        declaration_node const* decl;
    };

    struct loop {
        token const* label;
        flow         breaks    = {};
        flow         continues = {};
    };

    sema const&                   names;
    std::vector<error_entry>&     errors;
    std::set<token const*>        reported;
    std::vector<loop>             loops;
    bool                          second_pass = false;

    //  What one full expression does with the function's locals
    //
    struct effects
    {
        moved_from_checker&     checker;
        std::vector<use_of>     uses;
        std::vector<use_of>     moves;
        std::vector<use_of>     revivals;
        std::set<token const*>  ignored;
        std::set<token const*>  conditional;
        int                     inside_lambda  = 0;
        int                     inside_inspect = 0;
        int                     inside_type    = 0;

        //  Finds the names that are moved, without asking anything of them
        struct move_finder
        {
            std::set<token const*>& found;

            auto start(expression_list_node::term const& n, int) -> void
            {
                if (n.pass == passing_style::move) {
                    if (auto name = solo_name(*n.expr)) {
                        found.insert(name);
                    }
                }
            }
            auto start(auto const&, int) -> void {}
            auto end  (auto const&, int) -> void {}
        };

        //  The name, when the expression is just an unqualified name
        static auto name_of(postfix_expression_node const* postfix)
            -> token const*
        {
            if (
                !postfix
                || postfix->expr->expr.index() != primary_expression_node::id_expression
                )
            {
                return {};
            }
            auto const& id = std::get<primary_expression_node::id_expression>(postfix->expr->expr);
            return
                id->is_unqualified()
                ? id->get_token()
                : nullptr;
        }

        static auto solo_name(expression_node const& n)
            -> token const*
        {
            auto postfix = n.expr->get_if_only_a_postfix_expression_node();
            return
                postfix && postfix->ops.empty()
                ? name_of(postfix)
                : nullptr;
        }

        //  The object this names, if it's a local or parameter of this function
        auto local(token const* name) const
            -> declaration_node const*
        {
            auto sym = checker.names.get_declaration_of(name, inside_lambda > 0);
            if (
                !sym
                || !sym->declaration
                || !sym->declaration->is_object()
                || sym->member
                || sym->declaration->is_variadic
                )
            {
                return {};
            }
            return sym->declaration;
        }

        auto start(token const& t, int) -> void
        {
            if (
                inside_lambda == 0
                && inside_type == 0
                && !ignored.contains(&t)
                )
            {
                if (auto decl = local(&t)) {
                    uses.push_back({ &t, decl });
                }
            }
        }

        auto start(expression_list_node::term const& n, int) -> void
        {
            if (
                inside_lambda > 0
                || (n.pass != passing_style::move && n.pass != passing_style::out)
                )
            {
                return;
            }
            auto name = solo_name(*n.expr);
            auto decl = name ? local(name) : nullptr;
            if (!decl) {
                return;
            }
            if (n.pass == passing_style::out) {
                ignored.insert(name);
                revivals.push_back({ name, decl });
            }
            else if (
                inside_inspect == 0
                && !conditional.contains(name)
                )
            {
                moves.push_back({ name, decl });
            }
        }

        //  A move on the right of '&&' or '||' may not happen
        template<typename Node>
        auto moves_on_the_right(Node const& n) -> void
        {
            auto finder = move_finder{ conditional };
            for (auto const& term : n.terms) {
                term.expr->visit(finder, 0);
            }
        }

        auto start(logical_or_expression_node  const& n, int) -> void { moves_on_the_right(n); }
        auto start(logical_and_expression_node const& n, int) -> void { moves_on_the_right(n); }

        auto start(assignment_expression_node const& n, int) -> void
        {
            if (
                inside_lambda > 0
                || std::ssize(n.terms) != 1
                || n.terms.front().op->type() != lexeme::Assignment
                )
            {
                return;
            }
            auto target = n.expr->get_if_only_a_postfix_expression_node();
            auto name   = name_of(target);
            if (!name) {
                return;
            }

            if (*name == "_") {
                //  '_ = x;' only says that x is meant to be unused
                auto right = n.terms.front().expr->get_if_only_a_postfix_expression_node();
                if (right && right->ops.empty()) {
                    ignored.insert(name_of(right));
                }
                return;
            }

            if (std::ranges::all_of(
                    target->ops,
                    [](auto const& op){ return op.op->type() == lexeme::Dot && !op.expr_list; }
                    ))
            {
                ignored.insert(name);
                if (auto decl = local(name); decl && target->ops.empty()) {
                    revivals.push_back({ name, decl });
                }
            }
        }

        auto start(postfix_expression_node const& n, int) -> void
        {
            //  Member names aren't uses of a local that shares them
            for (auto const& op : n.ops) {
                if (
                    (op.op->type() == lexeme::Dot || op.op->type() == lexeme::DotDot)
                    && op.id_expr
                    )
                {
                    ignored.insert(op.id_expr->get_token());
                }
            }

            //  These only name what they are given, moved from or not
            auto const called =
                n.expr->expr.index() == primary_expression_node::id_expression
                ? std::get<primary_expression_node::id_expression>(n.expr->expr)->to_string()
                : std::string{};
            if (
                called == "decltype"
                || called == "type_of"
                || called == "unchecked_moved_from"
                || called == "cpp2::unchecked_moved_from"
                )
            {
                for (auto const& op : n.ops) {
                    if (op.expr_list) {
                        for (auto const& argument : op.expr_list->expressions) {
                            if (auto inner = solo_name(*argument.expr)) {
                                ignored.insert(inner);
                            }
                        }
                    }
                }
                return;
            }

            auto name = name_of(&n);
            if (!name) {
                return;
            }

            if (n.ops.empty()) {
                return;
            }
            auto const first = n.ops.front().op->type();

            //  A capture, 'x$', reads x where the lambda is written
            if (inside_lambda > 0) {
                if (first == lexeme::Dollar) {
                    if (auto decl = local(name)) {
                        uses.push_back({ name, decl });
                    }
                }
                return;
            }

            //  Through '&' something may fill it, and these give it a new value
            auto refills =
                first == lexeme::Ampersand;
            if (
                !refills
                && first == lexeme::Dot
                && std::ssize(n.ops) > 1
                && n.ops[0].id_expr
                && n.ops[0].id_expr->get_token()
                && n.ops[1].op->type() == lexeme::LeftParen
                )
            {
                auto const member = n.ops[0].id_expr->get_token()->to_string();
                refills =
                    member == "clear"
                    || member == "reset"
                    || member == "assign"
                    || member == "emplace";
            }
            if (refills) {
                if (auto decl = local(name)) {
                    ignored.insert(name);
                    revivals.push_back({ name, decl });
                }
            }
        }

        auto start(declaration_node        const&, int) -> void { ++inside_lambda; }
        auto end  (declaration_node        const&, int) -> void { --inside_lambda; }
        auto start(inspect_expression_node const&, int) -> void { ++inside_inspect; }
        auto end  (inspect_expression_node const&, int) -> void { --inside_inspect; }
        auto start(type_id_node            const&, int) -> void { ++inside_type; }
        auto end  (type_id_node            const&, int) -> void { --inside_type; }

        auto start(auto const&, int) -> void {}
        auto end  (auto const&, int) -> void {}
    };

    //  Checks an expression's uses against what arrives, then moves and
    //  gives new values, in that order: 'x = f(move x);' leaves x usable
    //
    auto full_expression(auto& node, state& s)
        -> void
    {
        auto found = effects{ *this };
        node.visit(found, 0);

        for (auto const& use : found.uses) {
            auto moved = s.find(use.decl);
            if (moved == s.end()) {
                continue;
            }
            if (reported.insert(moved->second).second) {
                auto const name = use.name->to_string();
                errors.emplace_back(
                    use.name->position(),
                    second_pass
                    ? "'" + name + "' is moved from in a loop, so the next iteration would use a moved-from value - give it a new value before it is used again"
                    : "'" + name + "' is used after it was moved from on line " + std::to_string(moved->second->position().lineno)
                      + " - give it a new value first, or write 'unchecked_moved_from(" + name + ")' to look at what the move left"
                );
            }
            s.erase(moved);
        }
        for (auto const& move : found.moves) {
            s.insert_or_assign(move.decl, move.name);
        }
        for (auto const& revival : found.revivals) {
            s.erase(revival.decl);
        }
    }

    static auto starts_with_throw(expression_node const& n)
        -> bool
    {
        auto postfix = n.expr->get_if_only_a_postfix_expression_node();
        return
            postfix
            && postfix->expr->expr.index() == primary_expression_node::id_expression
            && std::get<primary_expression_node::id_expression>(postfix->expr->expr)->to_string() == "throw";
    }

    //  What is moved however control arrives
    static auto meet(flow a, flow const& b)
        -> flow
    {
        if (!a) {
            return b;
        }
        if (b) {
            std::erase_if(*a, [&](auto const& moved){ return !b->contains(moved.first); });
        }
        return a;
    }

    static auto forget(flow& in, parameter_declaration_node const* parameter)
        -> void
    {
        if (in && parameter) {
            in->erase(parameter->declaration.get());
        }
    }

    auto walk(compound_statement_node& n, flow in)
        -> flow
    {
        auto out = in;
        for (auto const& statement : n.statements) {
            out = walk(*statement, out);
        }

        if (n.handlers.empty()) {
            return out;
        }
        //  A handler may start anywhere in the block, so it has only what
        //  is moved both before and after it
        auto const at_handler = meet(in, out);
        for (auto const& handler : n.handlers) {
            out = meet(out, walk(*handler.statement, at_handler));
        }
        return out;
    }

    auto walk(iteration_statement_node& n, flow in)
        -> flow
    {
        assert(in && n.identifier);
        auto const kind = n.identifier->to_string();

        loops.push_back({ n.label });

        //  One time through the loop, from what arrives at its top
        auto body = [&](flow from) -> flow
        {
            if (!from) {
                return from;
            }
            if (kind == "while") {
                full_expression(*n.condition, *from);
            }
            forget(from, n.parameter.get());
            from =
                kind == "for"
                ? walk(*n.body, from)
                : walk(*n.statements, from);
            from = meet(from, loops.back().continues);
            if (from && n.next_expression) {
                full_expression(*n.next_expression, *from);
            }
            if (from && kind == "do") {
                full_expression(*n.condition, *from);
            }
            return from;
        };

        if (kind == "for") {
            full_expression(*n.range, *in);
        }

        auto back = body(in);

        auto const runs_once =
            kind == "do" && n.condition->to_string() == "false";
        if (back && !runs_once) {
            auto const was = std::exchange(second_pass, true);
            loops.back().continues = {};
            body(back);
            second_pass = was;
        }

        auto out = loops.back().breaks;
        if (kind != "do") {
            auto skipped = in;
            if (kind == "while") {
                full_expression(*n.condition, *skipped);
            }
            out = meet(meet(out, skipped), back);
        }
        else {
            out = meet(out, back);
        }

        loops.pop_back();
        return out;
    }

    auto walk(statement_node& n, flow in)
        -> flow
    {
        if (!in) {
            return in;
        }
        if (n.parameters) {
            for (auto const& parameter : n.parameters->parameters) {
                forget(in, parameter.get());
            }
        }

        switch (n.statement.index())
        {
        break;case statement_node::expression: {
            auto& expression = *std::get<statement_node::expression>(n.statement);
            full_expression(*expression.expr, *in);
            if (starts_with_throw(*expression.expr)) {
                return {};
            }
        }

        break;case statement_node::compound:
            return walk(*std::get<statement_node::compound>(n.statement), in);

        break;case statement_node::selection: {
            auto& selection = *std::get<statement_node::selection>(n.statement);
            full_expression(*selection.expression, *in);
            auto taken = walk(*selection.true_branch, in);
            return meet(
                taken,
                selection.false_branch ? walk(*selection.false_branch, in) : in
            );
        }

        break;case statement_node::declaration: {
            auto& declaration = *std::get<statement_node::declaration>(n.statement);
            if (declaration.initializer) {
                if (declaration.is_object()) {
                    in = walk(*declaration.initializer, in);
                }
            }
            if (declaration.is_function()) {
                full_expression(declaration, *in);
            }
            if (in) {
                in->erase(&declaration);
            }
        }

        break;case statement_node::return_: {
            auto& returned = *std::get<statement_node::return_>(n.statement);
            if (returned.expression) {
                full_expression(*returned.expression, *in);
            }
            return {};
        }

        break;case statement_node::iteration:
            return walk(*std::get<statement_node::iteration>(n.statement), in);

        break;case statement_node::contract:
            full_expression(*std::get<statement_node::contract>(n.statement), *in);

        break;case statement_node::inspect: {
            auto& inspect = *std::get<statement_node::inspect>(n.statement);
            full_expression(*inspect.expression, *in);
            for (auto const& alternative : inspect.alternatives) {
                walk(*alternative->statement, in);
            }
        }

        //  'using captures::x;' makes 'x' name something else from here on
        break;case statement_node::using_: {
            auto const& used = *std::get<statement_node::using_>(n.statement);
            if (!used.for_namespace()) {
                auto const name = used.id->to_string();
                std::erase_if(*in, [&](auto const& moved){
                    auto const* declared = moved.first->name();
                    return declared && name.ends_with("::" + declared->to_string());
                });
            }
        }

        break;case statement_node::jump: {
            auto const& jump = *std::get<statement_node::jump>(n.statement);
            for (auto target = loops.rbegin(); target != loops.rend(); ++target) {
                if (
                    !jump.label
                    || (target->label && target->label->to_string() == jump.label->to_string())
                    )
                {
                    auto& edge = *jump.keyword == "break" ? target->breaks : target->continues;
                    edge = meet(edge, in);
                    break;
                }
            }
            return {};
        }

        break;default:
            ;
        }

        return in;
    }

public:
    moved_from_checker(
        sema const&               names_,
        std::vector<error_entry>& errors_
    )
        : names{ names_ }
        , errors{ errors_ }
    {
    }

    //  Checks the body of each function, lambdas included
    auto check_all()
        -> void
    {
        for (auto i = 0; i < std::ssize(names.symbols); ++i) {
            auto sym = std::get_if<symbol::active::declaration>(&names.symbols[i].sym);
            if (
                sym
                && sym->start
                && sym->declaration
                && sym->declaration->is_function()
                && sym->declaration->initializer
                )
            {
                loops.clear();
                walk(*sym->declaration->initializer, state{});
            }
        }
    }
};


}

#endif
