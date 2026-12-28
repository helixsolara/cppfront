//  Copyright 2022-2026 Herb Sutter
//  SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//  Part of the Cppfront Project, under the Apache License v2.0 with LLVM Exceptions.
//  See https://github.com/hsutter/cppfront/blob/main/LICENSE for license information.


//===========================================================================
//  The verifier's models of the C++ library (helixsolara/cppfront fork)
//
//  Everything here is trusted: a proof rests on it being true of C++. Which
//  members can be used on which model is in to_dafny.h.
//===========================================================================

#ifndef CPP2_DAFNY_MODELS_H
#define CPP2_DAFNY_MODELS_H

namespace cpp2::dafny {

inline constexpr auto models = R"dfy(module Cpp2'Std {
  //  A char is its byte; whether char is signed is left open, so that a
  //  proof holds either way
  type char' = x: int | 0 <= x < 0x100
  const Char'Signed: bool
  function Char'Value(c: char'): int { if Char'Signed && c >= 0x80 then c - 0x100 else c }

  //  std::string, std::string_view and std::vector are their elements. No
  //  size is over PTRDIFF_MAX (written out: a named bound isn't assumed)
  type Str' = s: seq<char'> | |s| <= 0x7fff_ffff_ffff_ffff
  type View' = s: seq<char'> | |s| <= 0x7fff_ffff_ffff_ffff
  type Vec'<T> = s: seq<T> | |s| <= 0x7fff_ffff_ffff_ffff witness []

  datatype Opt'<T> = Opt'None | Opt'Some(value: T)
  datatype Exp'<T, E> = Exp'Ok(value: T) | Exp'Err(error: E)

  //  What would throw is a precondition
  function Value'Opt<T>(o: Opt'<T>): T requires o.Opt'Some? { o.value }
  function Value'Exp<T, E>(o: Exp'<T, E>): T requires o.Exp'Ok? { o.value }
  function Error'Exp<T, E>(o: Exp'<T, E>): E requires o.Exp'Err? { o.error }

  //  std::string_view::substr: throws past the end, and takes what there is
  function Substr'(s: View', pos: int, n: int): View'
    requires 0 <= pos <= |s| && 0 <= n
  { if n <= |s| - pos then s[pos..pos + n] else s[pos..] }

  //  Adding to a string or vector either succeeds or throws, so a proof
  //  says nothing of a run that runs out of memory. Only for code that
  //  runs: in ghost code these would prove anything
  method {:axiom} PushBack'Str(s: Str', c: char') returns (r: Str') ensures r == s + [c]
  method {:axiom} PushBack'Vec<T>(s: Vec'<T>, x: T) returns (r: Vec'<T>) ensures r == s + [x]
  method {:axiom} Append'Str(s: Str', t: seq<char'>) returns (r: Str') ensures r == s + t

  //  Nothing is known of a double: it is kept and passed on
  type Double'(==, 0)
  const Double'Zero: Double'

  //  Of bit operations on two values only the result's range is known
  function {:axiom} And'U32(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000
  function {:axiom} Or'U32(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000
  function {:axiom} Xor'U32(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000
  function {:axiom} And'U64(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000_0000_0000
  function {:axiom} Or'U64(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000_0000_0000
  function {:axiom} Xor'U64(a: int, b: int): (r: int) ensures 0 <= r < 0x1_0000_0000_0000_0000
}
)dfy";

}

#endif
