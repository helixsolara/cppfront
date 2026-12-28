
//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  Finding and running Dafny, and mapping what it says back to the Cpp2
//
//  Added by the helixsolara/cppfront fork.
//===========================================================================

#ifndef CPP2_DAFNY_RUN_H
#define CPP2_DAFNY_RUN_H

#include "to_dafny.h"

#include <cstdio>
#include <cstdlib>
#ifndef _WIN32
    #include <sys/wait.h>
#endif


namespace cpp2::dafny {

//  Messages, columns and exit codes are read as this version writes them
inline auto const required_version = std::string_view{"4.11.0"};

//  A deterministic limit on the solver's work for each proof
inline auto const resource_limit = std::string_view{"10000000"};


struct run_result {
    int         exit_code = -1;
    std::string output;
};

inline auto quoted(std::string const& argument)
    -> std::optional<std::string>
{
#ifdef _WIN32
    if (argument.find_first_of("\"%\r\n") != argument.npos) {
        return {};
    }
    return "\"" + argument + "\"";
#else
    auto ret = std::string{"'"};
    for (auto c : argument) {
        if (c == '\'') {
            ret += "'\\''";
        }
        else {
            ret += c;
        }
    }
    return ret + "'";
#endif
}

inline auto run(std::vector<std::string> const& arguments)
    -> std::optional<run_result>
{
    auto command = std::string{};
    for (auto const& a : arguments) {
        auto q = quoted(a);
        if (!q) {
            return {};
        }
        command += (command.empty() ? "" : " ") + *q;
    }
    command += " 2>&1";

#ifdef _WIN32
    //  cmd.exe strips the outermost pair of quotes
    command = "\"" + command + "\"";
    auto pipe = _popen(command.c_str(), "r");
#else
    auto pipe = popen(command.c_str(), "r");
#endif
    if (!pipe) {
        return {};
    }

    auto ret    = run_result{};
    auto buffer = std::array<char, 4096>{};
    while (std::fgets(buffer.data(), unchecked_narrow<int>(buffer.size()), pipe)) {
        ret.output += buffer.data();
    }

#ifdef _WIN32
    ret.exit_code = _pclose(pipe);
#else
    auto const status = pclose(pipe);
    ret.exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
#endif
    return ret;
}


//  The '-dafny' path, else CPPFRONT_DAFNY, else 'dafny' on PATH
inline auto find_dafny(std::string const& given)
    -> std::string
{
    if (!given.empty()) {
        return given;
    }
#ifdef _MSC_VER
    #pragma warning(suppress: 4996)
#endif
    if (auto const set = std::getenv("CPPFRONT_DAFNY"); set && *set) {
        return set;
    }
#ifdef _MSC_VER
    #pragma warning(suppress: 4996)
#endif
    auto const path = std::getenv("PATH");
    if (!path) {
        return {};
    }
#ifdef _WIN32
    auto const separator = ';';
    auto const file      = "dafny.exe";
#else
    auto const separator = ':';
    auto const file      = "dafny";
#endif
    std::istringstream folders{path};
    for (auto folder = std::string{}; std::getline(folders, folder, separator); ) {
        auto const candidate = std::filesystem::path{folder} / file;
        auto error = std::error_code{};
        if (!folder.empty() && std::filesystem::is_regular_file(candidate, error)) {
            return candidate.string();
        }
    }
    return {};
}


//-----------------------------------------------------------------------
//  Where in the Cpp2 the Dafny at (line, col) came from
//
//  A call's mark says something only of an error about the call
inline auto find_mark(std::vector<mark> const& marks, int line, int col, bool about_a_call)
    -> mark const*
{
    //  The marks are in order, so this is the last one at or before the place
    auto ret = static_cast<mark const*>(nullptr);
    for (auto const& m : marks) {
        if (!about_a_call && !m.callee.empty()) {
            continue;
        }
        if (m.line < line || (m.line == line && m.col <= col)) {
            if (!ret || m.line > ret->line || (m.line == ret->line && m.col >= ret->col)) {
                ret = &m;
            }
        }
    }
    return ret;
}

struct diagnostic {
    int         line;
    int         col;
    std::string kind;       //  "Error", "Related location" or "Warning"
    std::string message;
};

inline auto parse_diagnostic(std::string const& s)
    -> std::optional<diagnostic>
{
    for (auto const kind : { "Error", "Related location", "Warning" })
    {
        auto const tag = "): " + std::string{kind} + ": ";
        auto const at  = s.find(tag);
        if (at == s.npos) {
            continue;
        }
        auto const open  = s.rfind('(', at);
        auto const comma = s.find(',', open);
        if (open == s.npos || comma == s.npos || comma > at) {
            continue;
        }
        auto d = diagnostic{ 0, 0, kind, s.substr(at + tag.size()) };
        d.line = std::atoi(s.substr(open + 1, comma - open - 1).c_str());
        d.col  = std::atoi(s.substr(comma + 1, at - comma - 1).c_str());
        return d;
    }
    return {};
}


//-----------------------------------------------------------------------
//  Run Dafny on the file and report what it couldn't prove, as errors at
//  the Cpp2 positions. No errors means everything was proved.
//
inline auto verify(
    translation const& t,
    std::string const& dfy_file,
    std::string const& given_dafny
)
    -> std::vector<error_entry>
{
    auto errors = std::vector<error_entry>{};
    auto const fail = [&](source_position pos, std::string const& message) {
        errors.emplace_back(pos, message);
    };
    auto const nowhere = source_position(-1, -1);

    auto const dafny = find_dafny(given_dafny);
    auto const need  = "-verify needs Dafny " + std::string{required_version};
    if (dafny.empty()) {
        fail(nowhere, need + ": not found (use -dafny, set CPPFRONT_DAFNY, or put it on PATH)");
        return errors;
    }

    auto const version = run({ dafny, "--version" });
    if (!version || version->exit_code != 0 || !version->output.starts_with(std::string{required_version} + "+")) {
        fail(nowhere, need + ": '" + dafny + "' is not it");
        return errors;
    }

    auto const result = run({
        dafny, "verify", dfy_file,
        "--show-snippets", "false",
        //  Warnings are reported as errors here, so the exit code keeps
        //  meaning only that Dafny couldn't read the file
        "--allow-warnings",
        "--error-limit", "0",
        "--resource-limit", std::string{resource_limit},
        "--verification-time-limit", "600"
    });
    if (!result) {
        fail(nowhere, "-verify couldn't run Dafny on '" + dfy_file + "'");
        return errors;
    }

    auto summary   = std::string{};
    auto last      = std::size_t{0};    //  the error that related locations add to
    auto lines     = std::istringstream{result->output};
    for (auto s = std::string{}; std::getline(lines, s); )
    {
        if (!s.empty() && s.back() == '\r') {
            s.pop_back();
        }
        if (s.starts_with("Dafny program verifier finished with ")) {
            summary = s;
            continue;
        }

        auto const d = parse_diagnostic(s);
        if (!d) {
            continue;
        }
        auto const about_a_call =
            d->message.find("precondition") != d->message.npos
            || d->message.starts_with("cannot prove termination")
            || d->message.starts_with("decreases ");
        auto const m   = find_mark(t.marks, d->line, d->col, d->kind != "Related location" && about_a_call);
        auto const pos = m ? m->source : nowhere;

        if (d->kind == "Related location") {
            if (!errors.empty() && m && m->source.lineno > 0) {
                errors[last].msg +=
                    (m->what.empty() || m->what.starts_with("the ")
                        ? std::string{" (see"}
                        : " (see the " + m->what + " at")
                    + " line " + std::to_string(m->source.lineno) + ")";
            }
            continue;
        }

        auto message = d->message;
        if (message.starts_with("Verification out of resource") || message.starts_with("Verification timed out")) {
            message = "couldn't prove this within the verifier's limit, so it is not verified";
        }
        if (d->kind == "Warning" && message.find("trigger") != message.npos) {
            message = "this quantifier has no trigger, so the proof would be brittle; "
                      "make its condition call a function of the bound name";
        }
        else if (
            m && !m->callee.empty()
            && (message.starts_with("cannot prove termination") || message.starts_with("decreases "))
            )
        {
            message = "the call of '" + m->callee + "' might not end: " + message;
        }
        else if (
            m && !m->what.empty()
            //  Blamed on the whole of a '==' function's result
            && !message.starts_with("a postcondition could not be proved")
            )
        {
            if (message.starts_with("function precondition could not be proved")) {
                message = m->what;
            }
            else if (message.starts_with("a precondition for this call")) {
                message = m->what;
            }
            else if (message.starts_with("value does not satisfy the subset constraints")) {
                message = m->what;
            }
            else if (message.starts_with("index out of range")) {
                message = m->what;
            }
            else {
                message = m->what + ": " + message;
            }
        }
        last = errors.size();
        fail(pos, message);
    }

    //  Anything but a clean, complete run is a failure
    auto const proved =
        result->exit_code == 0
        && summary.find(" 0 errors") != summary.npos
        && summary.find("out of resource") == summary.npos
        && summary.find("timed out") == summary.npos;

    if (result->exit_code == 1 || result->exit_code == 2) {
        fail(nowhere, "internal error: Dafny rejected the generated '" + dfy_file + "'\n" + result->output);
    }
    else if (!proved && errors.empty()) {
        fail(nowhere, "not verified, and Dafny's output couldn't be read:\n" + result->output);
    }

    return errors;
}

}

#endif
