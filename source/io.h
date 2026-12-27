
//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//  Modified in the helixsolara/cppfront fork (github.com/helixsolara/cppfront,
//  branch ena/modules); its commit history says what changed.
//  
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  Source loader
//===========================================================================

#ifndef CPP2_IO_H
#define CPP2_IO_H

#include "common.h"
#include <fstream>
#include <cctype>
#include <cstddef>
#include <span>


namespace cpp2 {

//---------------------------------------------------------------------------
//  move_next: advances i as long as p(line[i]) is true or the end of line
//
//  line    current line being processed
//  i       current index
//  p       predicate to apply
//
auto move_next(
    std::string const& line,
    int&               i,
    auto               p
)
    -> bool
{
    while (
        i < ssize(line)
        && line[i]
        && p(as_ctype(line[i]))     // p is usually a <cctype> classifier
        )
    {
        ++i;
    }
    return
        i < ssize(line)
        && line[i]
        ;
}


//---------------------------------------------------------------------------
//  peek_first_non_whitespace: returns the first non-whitespace char in line
//
//  line    current line being processed
//
auto peek_first_non_whitespace(std::string const& line)
    -> char
{
    auto i = 0;

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return '\0';
    }

    return line[i];
}


//---------------------------------------------------------------------------
//  is_preprocessor: returns whether this is a preprocessor line starting
//  with #, and whether it will be followed by another preprocessor line
//
//  line        current line being processed
//  first_line  whether this is supposed to be the first line (start with #)
//
struct is_preprocessor_ret {
    bool is_preprocessor;
    bool has_continuation;
};
auto is_preprocessor(
    std::string const& line,
    bool               first_line
)
    -> is_preprocessor_ret
{
    //  see if the first non-whitespace is #
    if (
        first_line
        && peek_first_non_whitespace(line) != '#'
        )
    {
        return { false, false };
    }

    //  return true iff last character is a \ continuation
    return { true, line.back() == '\\' };
}


//---------------------------------------------------------------------------
//  starts_with_tokens: returns whether the line starts with the tokens
//
//  line    current line being processed
//
auto starts_with_tokens(std::string const& line, std::initializer_list<std::string_view> const tokens)
    -> bool
{
    auto i = 0;

    for (auto token: tokens) {
        //  find first non-whitespace character
        if (!move_next(line, i, isspace)) {
            return false;
        }

        // now must begin with the token
        if (!std::string_view(line).substr(i).starts_with(token)) {
            return false;
        }

        // and not be immediately followed by an _identifier-continue_
        if (is_identifier_continue(line[i + token.size()])) {
            return false;
        }

        i += unchecked_narrow<int>(token.size());
    }

    return true;
}


//---------------------------------------------------------------------------
//  starts_with_whitespace_slash_slash: is this a "// comment" line
//
//  line    current line being processed
//
auto starts_with_whitespace_slash_slash(std::string const& line)
    -> bool
{
    auto i = 0;

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return false;
    }

    return
        i < ssize(line)-1
        && line[i] == '/'
        && line[i+1] == '/'
        ;
}


//---------------------------------------------------------------------------
//  starts_with_whitespace_slash_star_and_no_star_slash: is this a "/* comment" line
//
//  line    current line being processed
//
auto starts_with_whitespace_slash_star_and_no_star_slash(std::string const& line)
    -> bool
{
    auto i = 0;

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return false;
    }

    if (
        i < ssize(line) - 1
        && line[i] == '/'
        && line[i + 1] == '*'
        )
    {
        return line.find("*/", i) == line.npos;
    }
    else {
        return false;
    }
}


//---------------------------------------------------------------------------
//  starts_with_operator: returns whether the line starts with the string "operator"
//  followed by the symbols of an operator
//
//  line    current line being processed
//
auto starts_with_operator(std::string_view s)
    -> int
{
    if (s.starts_with("operator"))
    {
        auto j = 8;

        //  skip any spaces
        while (
            j < std::ssize(s)
            && isspace(as_ctype(s[j]))
            )
        {
            ++j;
        }
        if (j >= std::ssize(s)) {
            return 0;
        }

        auto c1 = [&]{ if (j   < std::ssize(s)) { return s[j  ]; } return '\0'; }();
        auto c2 = [&]{ if (j+1 < std::ssize(s)) { return s[j+1]; } return '\0'; }();
        auto c3 = [&]{ if (j+2 < std::ssize(s)) { return s[j+2]; } return '\0'; }();

        switch (c1)
        {
            //  /= /
            //  == =
            //  ! !=
            //  *= *
            //  %= %
            //  ^= ^
            //  ~= ~
        break;case '/':
              case '=':
              case '!':
              case '*':
              case '%':
              case '^':
              case '~':
            if (c2 == '=') { return j+2; }
            return j+1;

            //  ++ += +
        break;case '+':
            if (c2 == '=' || c2 == '+') { return j+2; }
            return j+1;

            //  -- -= -> -
        break;case '-':
            if (c2 == '=' || c2 == '-' || c2 == '>') { return j+2; }
            return j+1;

            //  ||= || |= |
            //  &&= && &= &
        break;case '|':
              case '&':
            if (c2 == c1 && c3 == '=') { return j+3; }
            if (c2 == c1 || c2 == '=') { return j+2; }
            return j+1;

            //  >>= >> >= >
        break;case '>':
            if (c2 == '>' && c3 == '=') { return j + 3; }
            if (c2 == '>' || c2 == '=') { return j + 2; }
            return j+1;

            //  <<= << <=> <= <
        break;case '<':
            if (c2 == '<' && c3 == '=') { return j + 3; }
            if (c2 == '=' && c3 == '>') { return j + 3; }
            if (c2 == '<' || c2 == '=') { return j + 2; }
            return j+1;

        break;default:
            ;
        }
    }

    return 0;
}

//---------------------------------------------------------------------------
//  starts_with_private_module_fragment: whether the line is 'module :private;',
//  which looks like a Cpp2 declaration ('module: private') but isn't one
//
auto starts_with_private_module_fragment(std::string const& line)
    -> bool
{
    //  starts_with_tokens doesn't take a token followed by an identifier
    //  character, so ':private' is matched as one token, or ':' and 'private'
    //  when there's space between them
    return
        starts_with_tokens(line, {"module", ":private", ";"})
        || starts_with_tokens(line, {"module", ":", "private", ";"})
        ;
}


//---------------------------------------------------------------------------
//  starts_with_identifier_colon: returns whether the line starts with an
//  identifier followed by one colon (not ::) (possibly preceded by an access specifier)
//
//  line    current line being processed
//
auto starts_with_identifier_colon(std::string const& line)
    -> bool
{
    auto i = 0;

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return false;
    }

    //  see if it's an access-specifier
    auto s = std::string_view( &line[i], std::ssize(line) - i );
    auto j = 0;
    assert (!isspace(as_ctype(s[j])));
    if (s.starts_with("public")) {
        j += 6;
    }
    else if (s.starts_with("protected")) {
        j += 9;
    }
    else if (s.starts_with("private")) {
        j += 7;
    }
    else if (s.starts_with("export")) {
      j += 6;
    }
    while (
        j < std::ssize(s)
        && isspace(as_ctype(s[j]))
        )
    {
        ++j;
    }
    s.remove_prefix(j);
    i += j;

    //  skip the 'ghost' and 'trusted' specifiers, which a name must follow
    //  (either order, so look for each twice)
    for (std::string_view specifier : {"ghost", "trusted", "ghost", "trusted"}) {
        if (
            !s.starts_with(specifier)
            || std::ssize(s) <= std::ssize(specifier)
            || !isspace(as_ctype(s[specifier.size()]))
            )
        {
            continue;
        }
        auto k = std::ssize(specifier);
        while (k < std::ssize(s) && isspace(as_ctype(s[k]))) {
            ++k;
        }
        if (k < std::ssize(s) && s[k] != ':') {
            s.remove_prefix(k);
            i += k;
        }
    }

    //  see if it's an "operator @" name
    j = starts_with_operator(s);
    //  else see if it's a single identifier
    if (j == 0) {
        j = starts_with_identifier(s);
    }
    //  if it's neither, bail
    if (j == 0) {
        return false;
    }
    auto is_operator_name = starts_with_operator(s) != 0;
    i += j;

    if (!move_next(line, i, isalnum)) {
        return false;
    }

    //  A template specialization's name can be qualified and carry template
    //  arguments, as in 'std::hash<widget>: <> type = ...', so after an
    //  identifier accept '::identifier' parts and balanced '<...>' lists
    //  (on one line)
    auto is_specialization_name = false;
    while (!is_operator_name)
    {
        auto k = i;
        while (k < ssize(line) && isspace(as_ctype(line[k]))) {
            ++k;
        }
        if (
            k+1 < ssize(line)
            && line[k] == ':'
            && line[k+1] == ':'
            )
        {
            k += 2;
            while (k < ssize(line) && isspace(as_ctype(line[k]))) {
                ++k;
            }
            auto id_length = starts_with_identifier(std::string_view(line).substr(k));
            if (id_length == 0) {
                return false;
            }
            i = k + id_length;
            is_specialization_name = true;
        }
        else if (
            k < ssize(line)
            && line[k] == '<'
            && (k+1 == ssize(line) || line[k+1] != '<')
            )
        {
            //  Skip to the matching '>', counting nested '<' '>', and ignoring
            //  them inside parentheses (as in 'decltype(p->size())')
            auto angles = 0;
            auto parens = 0;
            for (; k < ssize(line); ++k) {
                if      (line[k] == '(') { ++parens; }
                else if (line[k] == ')') { --parens; }
                else if (parens == 0 && line[k] == '<') { ++angles; }
                else if (parens == 0 && line[k] == '>') { --angles; }
                if (angles == 0 && parens == 0) {
                    break;
                }
            }
            if (k == ssize(line)) {
                return false;
            }
            i = k + 1;
            is_specialization_name = true;
        }
        else {
            break;
        }
    }

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return false;
    }

    //  it's Cpp2 iff what's here is : not followed by another :
    //  (e.g., not a Cpp1 "using ::something")
    assert (i < ssize(line));
    if (
        line[i] != ':'
        || (i < ssize(line)-1 && line[i+1] == ':')
        )
    {
        return false;
    }

    //  A qualified or templated name is a specialization only if what follows
    //  the ':' is what a specialization declares: a template parameter list,
    //  a metafunction, or 'type'/'final type'. Otherwise the line is Cpp1, as
    //  in a conditional operator 'cond ? std::x::y : 0' continued on its own line
    if (is_specialization_name)
    {
        auto rest = std::string_view(line).substr(i+1);
        while (!rest.empty() && isspace(as_ctype(rest.front()))) {
            rest.remove_prefix(1);
        }
        auto starts_with_word = [&](std::string_view word) {
            return
                rest.starts_with(word)
                && (rest.size() == word.size() || !is_identifier_continue(rest[word.size()]))
                ;
        };
        return
            rest.starts_with("<")
            || rest.starts_with("@")
            || starts_with_word("type")
            || starts_with_word("final")
            ;
    }
    return true;
}


//---------------------------------------------------------------------------
//  braces_tracker: to track brace depth
//
//  Normally we don't emit diagnostics for Cpp1 code, but we do for a
//  brace mismatch since we're relying on balanced {()} to find Cpp2 code
//
class braces_tracker
{
    //  to track preprocessor #if brace depth and brace counts
    //
    class pre_if_depth_info
    {
        int  if_net_braces   = 0;
        bool found_else      = false;
        int  else_net_braces = 0;

    public:
        auto found_open_brace() -> void {
            if (!found_else) { ++if_net_braces;   }
            else             { ++else_net_braces; }
        }

        auto found_close_brace() -> void {
            if (!found_else) { --if_net_braces;   }
            else             { --else_net_braces; }
        }

        auto found_preprocessor_else_was_there_another() -> bool {
            if (found_else) {
                return true; 
            }
            found_else = true;
            return false;
        }

        //  If the "if" and "else" branches opened/closed the same net number
        //  of unbalanced braces, they were double-counted in the brace
        //  matching and to try to keep going we can apply this adjustment
        auto braces_to_ignore() -> int {
            if (
                if_net_braces >= 0
                && if_net_braces == else_net_braces
                )
            {
                return if_net_braces;
            }
            else {
                return 0;
            }
        }
    };
    std::vector<pre_if_depth_info> preprocessor = { {} };  // sentinel
    char                           current_open_type = ' ';
    std::vector<lineno_t>          open_braces;
    std::vector<error_entry>&      errors;

public:
    braces_tracker( std::vector<error_entry>& errors )
        : errors{errors}
    { }

    //  --- Brace matching functions - { and }, or ( and )

    auto found_open_brace(lineno_t lineno, char brace) -> void {
        assert(std::ssize(preprocessor) > 0);
        if (open_braces.empty()) {
            current_open_type = brace;
        }
        if (current_open_type == brace) {
            open_braces.push_back(lineno);
            preprocessor.back().found_open_brace();
        }
    }

    auto found_close_brace(source_position pos, char brace) -> void {
        assert(std::ssize(preprocessor) > 0);

        if (
            (current_open_type == '{' && brace == '}')
            || (current_open_type == '(' && brace == ')')
            )
        {
            if (std::ssize(open_braces) < 1) {
                errors.emplace_back(
                    pos,
                    "closing } does not match a prior {"
                );
            }
            else {
                open_braces.pop_back();
            }

            preprocessor.back().found_close_brace();
        }
    }

    auto found_eof(source_position pos) const -> void {
        //  Emit diagnostic if braces didn't match
        //
        if (current_depth() != 0) {
            std::string unmatched_brace_lines;
            for (auto i = 0; i < std::ssize(open_braces); ++i) {
                if (i > 0 && std::size(open_braces)>2)       { unmatched_brace_lines += ","; };
                if (i > 0 && i == std::ssize(open_braces)-1) { unmatched_brace_lines += " and"; };
                unmatched_brace_lines += " " + std::to_string(open_braces[i]);
            }
            errors.emplace_back(
                pos,
                std::string("end of file reached with ")
                + std::to_string(current_depth())
                + " missing } to match earlier { on line"
                + (current_depth() > 1 ? "s" : "")
                + unmatched_brace_lines
            );
        }
    }

    auto current_depth() const -> int {
        return unchecked_narrow<int>(std::ssize(open_braces));
    }

    //  --- Preprocessor matching functions - #if/#else/#endif

    //  Entering an #if
    auto found_pre_if(lineno_t) -> void {
        preprocessor.push_back({});
    }

    //  Encountered an #else
    auto found_pre_else(lineno_t lineno) -> void {
        if (std::ssize(preprocessor) < 2) {
            errors.emplace_back(
                lineno,
                "#else does not match a prior #if"
            );
        }

        if (preprocessor.back().found_preprocessor_else_was_there_another()) {
            //  If this is the second or subsequent #else, it doesn't match
            //  the prior #if, so report an error
            errors.emplace_back(
                lineno,
                "#else already encountered for this #if"
            );
        };
    }

    //  Exiting an #endif
    auto found_pre_endif(lineno_t lineno) -> void {
        if (std::ssize(preprocessor) < 2) {
            errors.emplace_back(
                lineno,
                "#endif does not match a prior #if"
            );
        }

        //  If the #if/#else/#endif introduced the same net number of braces,
        //  then we will have recorded that number too many open braces, and
        //  braces_to_ignore() will be the positive number of those net open braces
        //  that this loop will now throw away
        for (auto i = 0; i < preprocessor.back().braces_to_ignore(); ++i) {
            found_close_brace( source_position{}, current_open_type == '{' ? '}' : ')' );
        }

        preprocessor.pop_back();
    }
};


//---------------------------------------------------------------------------
//  starts_with_preprocessor_if_else_endif: the line starts with a preprocessor conditional
//
//  line    current line being processed
//
enum class preprocessor_conditional : u8 {
    none = 0, pre_if, pre_else, pre_endif
};
auto starts_with_preprocessor_if_else_endif(
    std::string const& line
)
    -> preprocessor_conditional
{
    auto i = 0;

    //  find first non-whitespace character
    if (!move_next(line, i, isspace)) {
        return preprocessor_conditional::none;
    }

    //  if it's not #, this isn't an #if/#else/#endif
    if (line[i] != '#') {
        return preprocessor_conditional::none;
    }

    //  find next non-whitespace character
    ++i;
    if (!move_next(line, i, isspace)) {
        return preprocessor_conditional::none;
    }

    if (line.substr(i).starts_with("if")) {
        return preprocessor_conditional::pre_if;
    }
    else if (line.substr(i).starts_with("else")) {
        return preprocessor_conditional::pre_else;
    }
    else if (line.substr(i).starts_with("endif")) {
        return preprocessor_conditional::pre_endif;
    }
    else {
        return preprocessor_conditional::none;
    }
}


//---------------------------------------------------------------------------
//  process_cpp_line: just enough to know what to skip over
//
//  line                current line being processed
//  in_comment          track whether we're in a comment
//  in_string_literal   track whether we're in a string literal
//
struct process_line_ret {
    bool all_comment_line;
    bool empty_line;
    bool all_rawstring_line;
};
auto process_cpp_line(
    std::string const&  line,
    bool&               in_comment,
    bool&               in_string_literal,
    bool&               in_raw_string_literal,
    std::string&        raw_string_closing_seq,
    braces_tracker&     braces,
    lineno_t            lineno
)
    -> process_line_ret
{
    if (
        !in_comment
        && !in_string_literal
        && !in_raw_string_literal
        )
    {
        if (starts_with_whitespace_slash_slash(line)) {
            return { true, false, false };
        }
        else if (starts_with_whitespace_slash_star_and_no_star_slash(line)) {
            in_comment = true;
            return { true, false, false };
        }
    }

    struct process_line_ret r { in_comment, true , in_raw_string_literal};

    auto prev = ' ';
    auto prev2 = ' ';
    for (auto i = colno_t{0}; i < ssize(line); ++i)
    {
        //  Local helper functions for readability
        //  Note: in_literal is for { and } and so doesn't have to work for escaped ' characters
        //
        auto peek       = [&](int num) {  return (i+num < std::ssize(line)) ? line[i+num] : '\0';  };
        auto in_literal = [&]          {  return in_string_literal || in_raw_string_literal || (prev == '\'' && peek(1) == '\'');  };

        //  Process this source character
        //
        if (!isspace(as_ctype(line[i]))) {
            r.empty_line = false;
        }

        if (
            in_comment
            && !in_string_literal
            && !in_raw_string_literal
            )
        {
            switch (line[i]) {
                break;case '/': if (prev == '*') { in_comment = false; }
                break;default: ;
            }
        }
        else if (in_raw_string_literal) {
            auto end_pos = line.find(raw_string_closing_seq, i);
            if (end_pos == line.npos) {
                return r;
            }
            in_raw_string_literal = false;
            i = unchecked_narrow<int>(end_pos+raw_string_closing_seq.size()-1);
        }
        else {
            r.all_comment_line = false;
            r.all_rawstring_line = false;
            switch (line[i]) {
                break;case 'R':
                    if (
                        !in_comment
                        && !in_string_literal
                        && !in_raw_string_literal
                        && peek(1) == '"'
                        )
                    {
                        i+=2;
                        if (i < ssize(line) - 1)
                        {
                            if (auto paren_pos = line.find('(', i);
                                paren_pos != line.npos
                                )
                            {
                                raw_string_closing_seq = ")"+line.substr(i, paren_pos-i)+"\"";
                                in_raw_string_literal = true;
                            }
                        }
                    }

                break;case '\"':
                    //  If this isn't an escaped quote, toggle string literal state
                    if (
                        !in_comment
                        && (prev != '\\' || prev2 == '\\')
                        && (in_string_literal || prev != '\'')
                        && !in_raw_string_literal
                        )
                    {
                        in_string_literal = !in_string_literal;
                    }

                break;case '{':
                    if (!in_literal()) {
                        braces.found_open_brace(lineno, '{');
                    }

                break;case '}':
                    if (!in_literal()) {
                        braces.found_close_brace(source_position(lineno, i), '}');
                    }

                break;case '*':
                    if (
                        !in_string_literal
                        && !in_raw_string_literal
                        && prev == '/'
                        )
                    {
                        in_comment = true;
                    }

                break;case '/':
                    if (
                        !in_string_literal
                        && !in_raw_string_literal
                        && prev == '/'
                        )
                    {
                        in_comment = false;
                        return r;
                    }

                break;default: ;
            }
        }

        prev2 = prev;
        prev = line[i];
    }

    return r;
}


//---------------------------------------------------------------------------
//  process_cpp2_line: to find the end of a Cpp2 definition
//      - find first of ; and {
//          - if ; we're done
//          - if { find matching }
//      - then there must be nothing else on the last line
//
//  line        current line being processed
//  in_comment  whether this line begins inside a multi-line comment
//
//  Returns:    whether additional lines should be inspected
//
auto process_cpp2_line(
    std::string const&        line,
    bool&                     in_comment,
    braces_tracker&           braces,
    lineno_t                  lineno,
    std::vector<error_entry>& errors
)
    -> bool
{
    auto found_end = false;

    auto prev = ' ';
    auto prev2 = ' ';
    auto in_string_literal = false;
    auto in_char_literal   = false;

    for (auto i = colno_t{0}; i < ssize(line); ++i)
    {
        if (in_comment)
        {
            switch (line[i]) {
            break;case '/': if (prev == '*') { in_comment = false; }
            break;default: ;
            }
        }
        else if (in_string_literal)
        {
            switch (line[i]) {
            break;case '"': if (prev != '\\' || prev2 == '\\') { in_string_literal = false; }
            break;default: ;
            }
        }
        else if (in_char_literal)
        {
            switch (line[i]) {
            break;case '\'': if (prev != '\\' || prev2 == '\\') { in_char_literal = false; }
            break;default: ;
            }
        }
        else if (
            auto j = is_encoding_prefix_and(line, i, '\'');
            j > 1
            )
        {
            in_char_literal = true;
            i += j-1;
            prev = line[i-1];
        }
        else
        {
            switch (line[i])
            {
            //  For finding Cpp2 definition endings, count () as {}
            break;case '{':
                  case '(':
                braces.found_open_brace( lineno, line[i] );

            break;case '}':
                  case ')':
                braces.found_close_brace( source_position(lineno, i), line[i]);
                if (braces.current_depth() < 1 && line[i] != ')') {
                    found_end = true;
                }

            break;case ';':
                if (braces.current_depth() < 1) { found_end = true; }

            break;case '*':
                if (prev == '/') {
                    in_comment = true;
                    if (found_end) {
                        errors.emplace_back(
                            source_position(lineno, i),
                            std::string("alpha limitation:"
                                " after the closing ; or } of a definition, the rest"
                                " of the line cannot begin a /*...*/ comment")
                        );
                        return false;
                    }
                }

            break;case '/':
                if (prev == '/') { in_comment = false; return found_end; }

            break;case '"':
                if (prev != '\\' || prev2 == '\\') { in_string_literal = true; }

            break;case '\'':
                if (prev != '\\' || prev2 == '\\') {
                    //  Also check that this isn't a digit separator
                    in_char_literal = !is_hexadecimal_digit(prev);
                }

            break;default: ;
            }
        }

        prev2 = prev;
        prev = line[i];
    }

    if (in_char_literal) {
        errors.emplace_back(
            source_position(lineno, unchecked_narrow<colno_t>(ssize(line))),
            std::string("line ended before character literal was terminated")
        );
        return false;
    }

    return found_end;
}


//-----------------------------------------------------------------------
//
//  source: Represents a program source file
//
//-----------------------------------------------------------------------
//
class source
{
    std::vector<error_entry>& errors;
    std::vector<source_line>  lines;
    std::ptrdiff_t            module_lines           = 0;
    std::ptrdiff_t            leading_import_lines   = 0;   // in a file that isn't a module unit
    bool                      module_directive_found = false;
    lineno_t                  private_fragment_line  = 0;   // 'module :private;', or 0
    bool                      cpp1_found             = false;
    bool                      cpp2_found             = false;

    static const int max_line_len = 90'000;
        //  do not reduce this - I encountered an 80,556-char
        //  line in real world code during testing
    char buf[max_line_len] {0};

public:
    //-----------------------------------------------------------------------
    //  Constructor
    //
    //  errors      error list
    //
    source(
        std::vector<error_entry>& errors_
    )
        : errors{ errors_ }
        , lines( 1 )        // extra blank to avoid off-by-one everywhere
    {
    }


    //-----------------------------------------------------------------------
    //  is_module: Returns true if this file is a module unit
    //  (note: module, export, and import lines don't count toward Cpp1 or Cpp2)
    //
    auto is_module() const -> bool {
        return module_lines != 0;
    }


    //-----------------------------------------------------------------------
    //  has_module_directive: Returns true if this file has a module directive
    //  (note: module, export, and import lines don't count toward Cpp1 or Cpp2)
    //
    auto has_module_directive() const -> bool {
        return module_directive_found;
    }


    //-----------------------------------------------------------------------
    //  get_private_fragment_line: Returns the line of 'module :private;',
    //  which starts the private module fragment, or 0 if there is none.
    //  In a file with Cpp2, the line's position doesn't matter: the marker
    //  is emitted before the Cpp2 function bodies importers don't need
    //  (see phase 2 in to_cpp1.h), and Cpp1 code may not follow it
    //
    auto get_private_fragment_line() const -> lineno_t {
        return private_fragment_line;
    }


    //-----------------------------------------------------------------------
    //  has_cpp1: Returns true if this file has some Cpp1/preprocessor lines
    //  (note: module, export, and import lines don't count toward Cpp1 or Cpp2)
    //
    auto has_cpp1() const -> bool {
        return cpp1_found;
    }


    //-----------------------------------------------------------------------
    //  has_cpp2: Returns true if this file has some Cpp2 lines
    //  (note: module, export, and import lines don't count toward Cpp1 or Cpp2)
    //
    auto has_cpp2() const -> bool {
        return cpp2_found;
    }


    //-----------------------------------------------------------------------
    //  load: Read a line-by-line view of 'filename', preserving line breaks
    //
    //  filename                the source file to be loaded
    //  source                  program textual representation
    //
    auto load(
        std::string const&  filename
    )
        -> bool
    {
        //  If filename is stdin, we read from stdin, otherwise we try to read the file
        //
        auto is_stdin = filename == "stdin";
        std::ifstream fss;
        if (!is_stdin) 
        {
            fss.open(filename);
            if( !fss.is_open()) { return false; }
        }
        std::istream& in = is_stdin ? std::cin : fss;
    
        auto in_comment            = false;
        auto in_string_literal     = false;
        auto in_raw_string_literal = false;
        std::string raw_string_closing_seq;

        auto braces = braces_tracker(errors);

        auto add_preprocessor_line = [&] {
            lines.push_back({ &buf[0], source_line::category::preprocessor });
            if (auto pre = starts_with_preprocessor_if_else_endif(lines.back().text);
                pre != preprocessor_conditional::none
                )
            {
                switch (pre) {
                break;case preprocessor_conditional::pre_if:
                    braces.found_pre_if( cpp2::unchecked_narrow<lineno_t>(std::ssize(lines)) );
                break;case preprocessor_conditional::pre_else:
                    braces.found_pre_else( cpp2::unchecked_narrow<lineno_t>(std::ssize(lines)) );
                break;case preprocessor_conditional::pre_endif:
                    braces.found_pre_endif( cpp2::unchecked_narrow<lineno_t>(std::ssize(lines)) );
                break;default:
                    assert(false);
                }
            }
        };

        //  Reads the next line into buf without its line ending. getline drops
        //  the \n; a file saved with CRLF endings still leaves its \r on
        //  systems that don't translate them (all but Windows), so drop that too
        auto read_line = [&]() -> bool {
            if (!in.getline(&buf[0], max_line_len)) {
                return false;
            }
            auto const length = std::char_traits<char>::length(&buf[0]);
            if (length > 0 && buf[length - 1] == '\r') {
                buf[length - 1] = '\0';
            }
            return true;
        };

        auto first_line = true;
        while (read_line()) {

            //  Drop a UTF-8 byte order mark, which editors such as Visual Studio
            //  may write at the start of a file; it isn't part of the source
            if (std::exchange(first_line, false)) {
                auto const text = std::string_view(&buf[0]);
                if (text.starts_with("\xEF\xBB\xBF")) {
                    //  Shift the rest of the line left, with its terminating null
                    std::copy(&buf[3], &buf[0] + text.size() + 1, &buf[0]);
                }
            }

            //  Handle preprocessor source separately, they're outside the language
            //
            if (auto pre = is_preprocessor(buf, true);
                pre.is_preprocessor
                && !in_comment
                && !in_raw_string_literal
                )
            {
                cpp1_found = true;
                add_preprocessor_line();
                while (
                    pre.has_continuation
                    && read_line()
                    )
                {
                    add_preprocessor_line();
                    pre = is_preprocessor(buf, false);
                }
            }

            else
            {
                lines.push_back({ &buf[0], source_line::category::cpp1 });

                auto starts_with_import = [&](auto& text) {
                  return starts_with_tokens(text, {"import"})
                         || starts_with_tokens(text, {"export", "import"});
                };

                //  Switch to cpp2 mode if we're not in a comment, not inside nested { },
                //  and the line starts with "nonwhitespace :" but not "::"
                //
                if (!in_comment
                    && !in_raw_string_literal
                    && braces.current_depth() < 1
                    && starts_with_identifier_colon(lines.back().text)
                    && !starts_with_import(lines.back().text) // For a _module-partition_.
                    && !starts_with_private_module_fragment(lines.back().text)  // Not 'module: private'
                    )
                {
                    cpp2_found= true;

                    //  Mark this line, and preceding comment/blank source, as cpp2
                    lines.back().cat = source_line::category::cpp2;
                    if (std::ssize(lines) > 1) {
                        auto prev = --std::end(lines);
                        while (
                            --prev != std::begin(lines)
                            && (prev->cat == source_line::category::empty
                                || prev->cat == source_line::category::comment)
                            )
                        {
                            prev->cat = source_line::category::cpp2;
                        }
                    }

                    //  Find the end of the definition:
                    while (
                        !process_cpp2_line(
                            lines.back().text,
                            in_comment,
                            braces,
                            unchecked_narrow<lineno_t>(std::ssize(lines)-1),
                            errors
                        )
                        && read_line()
                        )
                    {
                        lines.push_back({ &buf[0], source_line::category::cpp2 });
                    }
                }

                //  Else still in Cpp1 code, but could be a comment, empty, module, export, or import
                //
                else
                {
                    if (starts_with_tokens(lines.back().text, {"module", ";"})) {
                        lines.back().cat = source_line::category::module_directive;
                        module_directive_found = true;
                    }
                    //  'module :private;' starts the private module fragment. It isn't
                    //  a module declaration (those are emitted first, with the module
                    //  lines): the code after it in the source goes after it
                    else if (starts_with_private_module_fragment(lines.back().text))
                    {
                        lines.back().cat = source_line::category::module_private_fragment;
                        if (private_fragment_line != 0) {
                            errors.emplace_back(
                                source_position(unchecked_narrow<lineno_t>(std::ssize(lines) - 1), 1),
                                "a module unit can have only one 'module :private;'"
                            );
                            return false;
                        }
                        private_fragment_line = unchecked_narrow<lineno_t>(std::ssize(lines) - 1);
                    }
                    else if (
                        starts_with_tokens(lines.back().text, {"module"})
                        || starts_with_tokens(lines.back().text, {"export", "module"})
                    ) {
                        lines.back().cat = source_line::category::module_declaration;
                        module_lines = std::ssize(lines);
                    }
                    else if (starts_with_import(lines.back().text)) {
                        lines.back().cat = source_line::category::import;
                        if (is_module()) {
                            module_lines = std::ssize(lines);
                        }
                        //  Imports before any other code in a file that isn't a
                        //  module unit, which are emitted ahead of the forward
                        //  declarations, since those can name what they import
                        else if (!cpp1_found && !cpp2_found) {
                            leading_import_lines = std::ssize(lines);
                        }
                    }
                    else {
                        auto stats = process_cpp_line(
                            lines.back().text,
                            in_comment,
                            in_string_literal,
                            in_raw_string_literal,
                            raw_string_closing_seq,
                            braces,
                            unchecked_narrow<lineno_t>(std::ssize(lines)-1)
                        );
                        if (stats.all_comment_line) {
                            lines.back().cat = source_line::category::comment;
                        }
                        else if (stats.all_rawstring_line) {
                            lines.back().cat = source_line::category::rawstring;
                        }
                        else if (stats.empty_line) {
                            lines.back().cat = source_line::category::empty;
                        }
                        else {
                            cpp1_found = true;
                        }
                    }
                }

            }
        }

        //  Because I encountered very long lines in real-world code during testing
        //
        if (in.gcount() >= max_line_len-1)
        {
            errors.emplace_back(
                source_position(lineno_t(std::ssize(lines)), 0),
                std::string("source line too long - length must be less than ")
                    + std::to_string(max_line_len)
            );
            return false;
        }

        //  This shouldn't be possible, so check it anyway
        //
        if (!in.eof())
        {
            errors.emplace_back(
                source_position(lineno_t(std::ssize(lines)), 0),
                std::string("unexpected error reading source lines - did not reach EOF"),
                false,
                true    // a noisy fallback error
            );
            return false;
        }

        braces.found_eof( source_position(lineno_t(std::ssize(lines)), 0) );

        return true;
    }


    //-----------------------------------------------------------------------
    //  get_lines: Access the source lines
    //
    auto get_lines() -> std::vector<source_line>&
    {
        return lines;
    }

    auto get_lines() const -> std::vector<source_line> const&
    {
        return lines;
    }

    auto get_module_lines() const -> std::span<const source_line>
    {
        return {lines.data(), lines.data() + module_lines};
    }

    auto get_non_module_lines() const -> std::span<const source_line>
    {
        return {lines.data() + module_lines, lines.data() + lines.size()};
    }

    //  In a file that isn't a module unit, the lines up to the last import
    //  that comes before any other code, the comments and blank lines among
    //  them included; empty in a module unit, whose imports are module lines
    auto get_leading_import_lines() const -> std::span<const source_line>
    {
        return {lines.data(), lines.data() + leading_import_lines};
    }

    //-----------------------------------------------------------------------
    //  debug_print
    //
    auto debug_print(std::ostream& o) const -> void
    {
        for (auto lineno = 0; auto const& line : lines) {
            //  Skip dummy first entry
            if (lineno > 0) {
                if (line.all_tokens_are_densely_spaced) {
                    o << "+";
                }
                else {
                    o << " ";
                }
                o << line.prefix() << line.text << '\n';
            }
            ++lineno;
        }
    }

    //  No copying
    //
    source(source const&)            = delete;
    source& operator=(source const&) = delete;
    source(source&&)                 = delete;
    source& operator=(source&&)      = delete;
};

}

#endif
