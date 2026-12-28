module Cpp2 {
  function Abs(a: int): int { if a < 0 then -a else a }
  function CDiv(a: int, b: int): int requires b != 0
  { if (a < 0) == (b < 0) then Abs(a) / Abs(b) else -(Abs(a) / Abs(b)) }
  function CRem(a: int, b: int): int requires b != 0
  { if a < 0 then -(Abs(a) % Abs(b)) else Abs(a) % Abs(b) }
  lemma MulGrows(q: int, b: int) requires 0 <= q && 1 <= b ensures q <= q * b
    decreases b
  { if b > 1 { MulGrows(q, b - 1); assert q * b == q * (b - 1) + q; } }
  lemma DivLe(a: int, b: int) requires 0 <= a && 0 < b ensures 0 <= a / b <= a
  {
    assert a == b * (a / b) + a % b;
    if a / b < 0 { MulGrows(-(a / b), b); assert b * (a / b) == -((-(a / b)) * b); }
    MulGrows(a / b, b);
  }
  predicate InI8(x: int) { -0x80 <= x < 0x80 }
  type i8 = x: int | -0x80 <= x < 0x80
  function Conv'I8(a: int): int requires InI8(a) { a }
  predicate InU8(x: int) { 0 <= x < 0x100 }
  type u8 = x: int | 0 <= x < 0x100
  function Conv'U8(a: int): int requires InU8(a) { a }
  predicate InI16(x: int) { -0x8000 <= x < 0x8000 }
  type i16 = x: int | -0x8000 <= x < 0x8000
  function Conv'I16(a: int): int requires InI16(a) { a }
  predicate InU16(x: int) { 0 <= x < 0x1_0000 }
  type u16 = x: int | 0 <= x < 0x1_0000
  function Conv'U16(a: int): int requires InU16(a) { a }
  predicate InI32(x: int) { -0x8000_0000 <= x < 0x8000_0000 }
  type i32 = x: int | -0x8000_0000 <= x < 0x8000_0000
  function Conv'I32(a: int): int requires InI32(a) { a }
  function Add'I32(a: int, b: int): int requires InI32(a + b) { a + b }
  function Sub'I32(a: int, b: int): int requires InI32(a - b) { a - b }
  function Mul'I32(a: int, b: int): int requires InI32(a * b) { a * b }
  function Div'I32(a: int, b: int): (r: int)
    requires InI32(a) && InI32(b) && b != 0 && !(a == -0x8000_0000 && b == -1)
    ensures InI32(r) && r == CDiv(a, b)
  { DivLe(Abs(a), Abs(b)); CDiv(a, b) }
  function Rem'I32(a: int, b: int): (r: int)
    requires InI32(a) && InI32(b) && b != 0 && !(a == -0x8000_0000 && b == -1)
    ensures InI32(r) && r == CRem(a, b)
  { DivLe(Abs(a), Abs(b)); CRem(a, b) }
  function Neg'I32(a: int): int requires InI32(-a) { -a }
  predicate InU32(x: int) { 0 <= x < 0x1_0000_0000 }
  type u32 = x: int | 0 <= x < 0x1_0000_0000
  function Conv'U32(a: int): int requires InU32(a) { a }
  function Add'U32(a: int, b: int): int requires InU32(a + b) { a + b }
  function Sub'U32(a: int, b: int): int requires InU32(a - b) { a - b }
  function Mul'U32(a: int, b: int): int requires InU32(a * b) { a * b }
  function Div'U32(a: int, b: int): (r: int)
    requires InU32(a) && InU32(b) && b != 0
    ensures InU32(r) && r == CDiv(a, b)
  { DivLe(Abs(a), Abs(b)); CDiv(a, b) }
  function Rem'U32(a: int, b: int): (r: int)
    requires InU32(a) && InU32(b) && b != 0
    ensures InU32(r) && r == CRem(a, b)
  { DivLe(Abs(a), Abs(b)); CRem(a, b) }
  function Neg'U32(a: int): int requires InU32(-a) { -a }
  predicate InI64(x: int) { -0x8000_0000_0000_0000 <= x < 0x8000_0000_0000_0000 }
  type i64 = x: int | -0x8000_0000_0000_0000 <= x < 0x8000_0000_0000_0000
  function Conv'I64(a: int): int requires InI64(a) { a }
  function Add'I64(a: int, b: int): int requires InI64(a + b) { a + b }
  function Sub'I64(a: int, b: int): int requires InI64(a - b) { a - b }
  function Mul'I64(a: int, b: int): int requires InI64(a * b) { a * b }
  function Div'I64(a: int, b: int): (r: int)
    requires InI64(a) && InI64(b) && b != 0 && !(a == -0x8000_0000_0000_0000 && b == -1)
    ensures InI64(r) && r == CDiv(a, b)
  { DivLe(Abs(a), Abs(b)); CDiv(a, b) }
  function Rem'I64(a: int, b: int): (r: int)
    requires InI64(a) && InI64(b) && b != 0 && !(a == -0x8000_0000_0000_0000 && b == -1)
    ensures InI64(r) && r == CRem(a, b)
  { DivLe(Abs(a), Abs(b)); CRem(a, b) }
  function Neg'I64(a: int): int requires InI64(-a) { -a }
  predicate InU64(x: int) { 0 <= x < 0x1_0000_0000_0000_0000 }
  type u64 = x: int | 0 <= x < 0x1_0000_0000_0000_0000
  function Conv'U64(a: int): int requires InU64(a) { a }
  function Add'U64(a: int, b: int): int requires InU64(a + b) { a + b }
  function Sub'U64(a: int, b: int): int requires InU64(a - b) { a - b }
  function Mul'U64(a: int, b: int): int requires InU64(a * b) { a * b }
  function Div'U64(a: int, b: int): (r: int)
    requires InU64(a) && InU64(b) && b != 0
    ensures InU64(r) && r == CDiv(a, b)
  { DivLe(Abs(a), Abs(b)); CDiv(a, b) }
  function Rem'U64(a: int, b: int): (r: int)
    requires InU64(a) && InU64(b) && b != 0
    ensures InU64(r) && r == CRem(a, b)
  { DivLe(Abs(a), Abs(b)); CRem(a, b) }
  function Neg'U64(a: int): int requires InU64(-a) { -a }
}
module Program {
  import opened Cpp2 import opened Cpp2'Std
  method app'make() returns (b: app'box)
    ensures true
  {
    b := app'box'new();
    b := app'box'fill(b, Double'Zero);
    return;
  }
  method {:axiom} app'checker'why(this': app'checker) returns (result': Str')
  method app'checker'next(this'in: app'checker) returns (this': app'checker, result': Exp'<i32, Str'>)
    ensures true
  {
    var at: i32 := this'in.at;
    if (at == app'limit)
    {
      var result'1: Str';
      result'1 := app'checker'why(app'checker(at));
      result' := Exp'<i32, Str'>.Exp'Err(result'1);
      this' := app'checker(at);
      return;
    }
    at := Add'I32(at, 1);
    result' := Exp'<i32, Str'>.Exp'Ok(at);
    this' := app'checker(at);
    return;
    this' := app'checker(at);
  }
  function app'box'new(): app'box
  {
    var value: Double' := Double'Zero;
    var count: i32 := 0;
    app'box(value, count)
  }
  method {:axiom} app'box'fill(this'in: app'box, x: Double') returns (this': app'box)
  datatype app'box = app'box(value: Double', count: i32)
  datatype app'checker'raw = app'checker(at: i32)
  type app'checker = this': app'checker'raw | (((0 <= this'.at) && (this'.at <= app'limit))) witness *
  const app'limit: i32 := 10
}
module Cpp2'Std {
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
