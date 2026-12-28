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
  method parses(source: View') returns (result': bool)
    ensures true
  {
    var r: reader := reader'new(source);
    var ok: bool;
    r, ok := reader'read_value(r);
    var ignored'1 := r;
    result' := ok;
    return;
  }
  function reader'new(source: View'): reader
    ensures true
  {
    var at: u64 := 0;
    var depth: u64 := 0;
    var text: View' := source;
    reader(text, at, depth)
  }
  method reader'skip_space(this'in: reader) returns (this': reader)
    ensures (((this'.at >= this'in.at) && (this'.depth == this'in.depth)) && (this'.text == this'in.text))
  {
    var text: View' := this'in.text;
    var at: u64 := this'in.at;
    var depth: u64 := this'in.depth;
    ghost var from: u64 := at;
    ghost var level: u64 := depth;
    ghost var all: View' := text;
    while ((at < |text|) && ((text[at] == 32) || (text[at] == 10)))
      invariant ((((from <= at) && (at <= |text|)) && (depth == level)) && (text == all))
    {
      at := Add'U64(at, 1);
    }
    this' := reader(text, at, depth);
  }
  method reader'read_array(this'in: reader) returns (this': reader, result': bool)
    requires ((this'in.at < |this'in.text|) && (this'in.depth < max_depth))
    ensures (((this'.at >= this'in.at) && (this'.depth == this'in.depth)) && (this'.text == this'in.text))
    decreases Sub'U64(max_depth, this'in.depth), Sub'U64(|this'in.text|, this'in.at), 0
  {
    var text: View' := this'in.text;
    var at: u64 := this'in.at;
    var depth: u64 := this'in.depth;
    ghost var from: u64 := at;
    ghost var level: u64 := depth;
    ghost var all: View' := text;
    at := Add'U64(at, 1);
    depth := Add'U64(depth, 1);
    while true
      invariant ((from < at) && (at <= |text|))
      invariant (((depth == Add'U64(level, 1)) && (level < max_depth)) && (text == all))
      decreases Sub'U64(|text|, at)
    {
      var this'1: reader;
      this'1 := reader'skip_space(reader(text, at, depth));
      text := this'1.text;
      at := this'1.at;
      depth := this'1.depth;
      if (at >= |text|)
      {
        break;
      }
      if (text[at] == 93)
      {
        at := Add'U64(at, 1);
        depth := Sub'U64(depth, 1);
        result' := true;
        this' := reader(text, at, depth);
        return;
      }
      var before: u64 := at;
      var read: bool;
      var this'2: reader;
      this'2, read := reader'read_value(reader(text, at, depth));
      text := this'2.text;
      at := this'2.at;
      depth := this'2.depth;
      if !(read)
      {
        break;
      }
      if (at <= before)
      {
        break;
      }
    }
    depth := Sub'U64(depth, 1);
    result' := false;
    this' := reader(text, at, depth);
    return;
    this' := reader(text, at, depth);
  }
  method reader'read_value(this'in: reader) returns (this': reader, result': bool)
    ensures (((this'.at >= this'in.at) && (this'.depth == this'in.depth)) && (this'.text == this'in.text))
    decreases Sub'U64(max_depth, this'in.depth), Sub'U64(|this'in.text|, this'in.at), 1
  {
    var text: View' := this'in.text;
    var at: u64 := this'in.at;
    var depth: u64 := this'in.depth;
    var this'1: reader;
    this'1 := reader'skip_space(reader(text, at, depth));
    text := this'1.text;
    at := this'1.at;
    depth := this'1.depth;
    if (at >= |text|)
    {
      result' := false;
      this' := reader(text, at, depth);
      return;
    }
    if (text[at] == 91)
    {
      if (depth >= max_depth)
      {
        result' := false;
        this' := reader(text, at, depth);
        return;
      }
      var this'2: reader;
      this'2, result' := reader'read_array(reader(text, at, depth));
      text := this'2.text;
      at := this'2.at;
      depth := this'2.depth;
      this' := reader(text, at, depth);
      return;
    }
    if ((Char'Value(48) <= Char'Value(text[at])) && (Char'Value(text[at]) <= Char'Value(57)))
    {
      at := Add'U64(at, 1);
      result' := true;
      this' := reader(text, at, depth);
      return;
    }
    result' := false;
    this' := reader(text, at, depth);
    return;
    this' := reader(text, at, depth);
  }
  datatype reader'raw = reader(text: View', at: u64, depth: u64)
  type reader = this': reader'raw | (((this'.at <= |this'.text|) && (this'.depth <= max_depth))) witness *
  const max_depth: u64 := 128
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
