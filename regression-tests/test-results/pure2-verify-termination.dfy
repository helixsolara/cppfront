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
  import opened Cpp2
  method count(n: i32) returns (result': i32)
    requires (0 <= n)
    ensures true
    decreases n
  {
    if (n == 0)
    {
      result' := 0;
      return;
    }
    result' := count(Sub'I32(n, 1));
    return;
  }
  function is_even(n: i32): bool
    requires (0 <= n)
    decreases n
  {
    if (n == 0)
    then
      true
    else
      is_odd(Sub'I32(n, 1))
  }
  function is_odd(n: i32): bool
    requires (0 <= n)
    decreases n
  {
    if (n == 0)
    then
      false
    else
      is_even(Sub'I32(n, 1))
  }
  method ackermann_shape(a: i32, b: i32)
    requires ((0 <= a) && ((0 <= b) && (b <= 10)))
    ensures true
    decreases a, b
  {
    if (b > 0)
    {
      ackermann_shape(a, Sub'I32(b, 1));
    }
    else
    {
      if (a > 0)
      {
        ackermann_shape(Sub'I32(a, 1), 10);
      }
    }
  }
  method use() returns (result': bool)
    ensures true
  {
    result' := is_even(4);
  }
}
