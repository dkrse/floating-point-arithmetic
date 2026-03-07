# Floating-Point Arithmetic Errors

*Author: krse*

Simple examples in C, Haskell, and Python demonstrating that even basic arithmetic
with small decimal numbers produces incorrect results on computers.

## Why is 0.1 + 0.2 not 0.3?

The answer lies in how computers store decimal numbers internally — using the
**IEEE 754** standard.

## IEEE 754 Standard

The IEEE 754 (Institute of Electrical and Electronics Engineers, 1985) is the
universal standard for representing floating-point numbers in binary. Nearly every
modern CPU implements it.

A floating-point number is stored as three components:

```
(-1)^sign × mantissa × 2^exponent
```

For a 32-bit `float` (single precision):

```
┌───────┬──────────┬───────────────────────┐
│ sign  │ exponent │       mantissa        │
│ 1 bit │  8 bits  │       23 bits         │
└───────┴──────────┴───────────────────────┘
```

For a 64-bit `double` (double precision):

```
┌───────┬──────────┬──────────────────────────────────────────────────┐
│ sign  │ exponent │                   mantissa                       │
│ 1 bit │ 11 bits  │                   52 bits                        │
└───────┴──────────┴──────────────────────────────────────────────────┘
```

### Mantissa (Significand)

The mantissa stores the significant digits of the number. It is always normalized
so that the leading bit is 1 (and therefore not stored — this is called the
"implicit bit"), giving effectively 24 bits of precision for `float` and 53 bits
for `double`.

This means a `float` can represent approximately 7 decimal digits of precision,
and a `double` approximately 15–16 digits.

## Step by Step: How a Decimal Number Becomes Binary (and Where the Error Appears)

Let us trace, in full detail, how the computer converts the innocent-looking
number **0.1** into IEEE 754 binary. This is where the error is born.

### Step 1 — Converting 0.1 to Binary (by Hand)

To convert a decimal fraction to binary, we repeatedly **multiply by 2** and
take the integer part:

```
0.1 × 2 = 0.2  → integer part: 0
0.2 × 2 = 0.4  → integer part: 0
0.4 × 2 = 0.8  → integer part: 0
0.8 × 2 = 1.6  → integer part: 1
0.6 × 2 = 1.2  → integer part: 1
0.2 × 2 = 0.4  → integer part: 0  ← we are back to 0.2 — the cycle repeats!
0.4 × 2 = 0.8  → integer part: 0
0.8 × 2 = 1.6  → integer part: 1
0.6 × 2 = 1.2  → integer part: 1
0.2 × 2 = 0.4  → integer part: 0  ← cycle again...
...
```

Reading the integer parts top to bottom:

```
0.1 (decimal) = 0.0001100110011001100110011... (binary)
                      ╰──────╯╰──────╯
                       "0011"   "0011"  ← repeating group, forever
```

**This is the fundamental problem.** The number 0.1 in binary is like 1/3 in
decimal (0.333...): it never ends. But the computer has a **finite** number of
bits to store it.

### Step 2 — Normalizing to Scientific Notation (Binary)

Just as we write 0.001 in decimal as 1.0 × 10⁻³, the binary value is normalized:

```
0.00011001100110011... = 1.1001100110011... × 2⁻⁴
                         ▲
                         this leading 1 is always there (implicit bit)
```

Now we can identify the three IEEE 754 components:

| Component | Value |
|-----------|-------|
| **Sign** | 0 (positive) |
| **Exponent** | -4 (stored with a bias: -4 + 127 = 123 for float, -4 + 1023 = 1019 for double) |
| **Mantissa** | 1001100110011001100110011... (the part after the leading "1.") |

### Step 3 — Truncation: Where the Error Is Born

The mantissa has only a **finite** number of bits available:

- **float (32-bit):** 23 bits for the mantissa
- **double (64-bit):** 52 bits for the mantissa

Let us see what happens with a 32-bit float. We need to fit the infinitely
repeating pattern `10011001100110011...` into exactly 23 bits:

```
Full:     1.10011001100110011001100|11001100110011... (infinite)
                                   ▲
                                   cut here — only 23 bits fit

Truncated (raw): 1.10011001100110011001100
                                         ▲
                                         23rd bit is 0

Stored (rounded): 1.10011001100110011001101
                                         ▲
                                         changed to 1 — rounded UP
```

**Why was the last bit rounded up?** The IEEE 754 standard uses "round to
nearest, ties to even" by default. After cutting at 23 bits, the computer
looks at the discarded bits — the ones that did not fit:

```
Kept:       ...001100
Discarded:  11001100110011... (infinite)
            ▲
            This is the "guard" bit — it is 1.
```

The discarded portion starts with `1`, which means the truncated value is
**more than halfway** to the next representable number. Think of it like
decimal rounding: if you truncate 2.7 to a whole number, you get 2, but
the discarded part (.7) is more than half, so you round **up** to 3.

The same logic applies here. The discarded bits (`11001100...`) represent
a value greater than half of the last kept bit's weight, so the last bit
is bumped from 0 to 1. This gives the closest possible 23-bit
approximation to the true infinite value.

The stored mantissa is `10011001100110011001101` — notice the final `01` instead
of the true `00`. This tiny rounding changes the value.

But **how exactly** do we get from this binary back to a decimal number, and where
does the error appear? Let us convert bit by bit.

### Step 3b — Converting the Stored Binary Back to Decimal (Where You Can SEE the Error)

The stored value for 0.1 (float) is:

```
1.10011001100110011001101 × 2⁻⁴ = 0.000110011001100110011001101 (binary)
```

Each binary digit after the point represents a negative power of 2. We only
sum the positions where the bit is **1** — each one contributes a value of
2⁻ⁿ, where *n* is its position after the decimal point:

| Position (*n*) | Binary weight | Decimal value | Running total |
|---|---|---|---|
| 4 | 2⁻⁴ | 0.0625 | 0.0625 |
| 5 | 2⁻⁵ | 0.03125 | 0.09375 |
| 8 | 2⁻⁸ | 0.00390625 | 0.09765625 |
| 9 | 2⁻⁹ | 0.001953125 | 0.099609375 |
| 12 | 2⁻¹² | 0.000244140625 | 0.099853515625 |
| 13 | 2⁻¹³ | 0.0001220703125 | 0.0999755859375 |
| 16 | 2⁻¹⁶ | 0.0000152587890625 | 0.0999908447265625 |
| 17 | 2⁻¹⁷ | 0.00000762939453125 | 0.09999847412109375 |
| 20 | 2⁻²⁰ | 0.00000095367431640625 | 0.09999942779541015625 |
| 21 | 2⁻²¹ | 0.000000476837158203125 | 0.09999990463256835937 |
| 24 | 2⁻²⁴ | 0.000000059604644775390625 | 0.09999996423721313476 |
| 25 | 2⁻²⁵ | 0.0000000298023223876953125 | 0.09999999403953552246 |
| 27 | 2⁻²⁷ | 0.000000007450580596923828125 | **0.10000000149011611938** |

Notice how the running total creeps closer and closer to 0.1 with each
additional bit. After position 25, the sum is 0.09999999403... — just
**below** 0.1. The final bit at position 27 is there because the rounding
step (Step 3) rounded the last mantissa bit **up** — it pushes the total
past 0.1 to 0.10000000149..., overshooting by a tiny amount.

```
TOTAL (stored):  0.100000001490116119384765625
TRUE VALUE:      0.100000000000000000000000000
                          ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲
                          DIFFERENCE = +0.000000001490116...
```

**Here it is — the error laid bare.** The sum of the finite binary bits gives
`0.10000000149...` instead of `0.1`. The difference
(`+0.0000000015...`) is tiny, but it is **not zero**.

The same conversion for a 64-bit double (52-bit mantissa):

```
TOTAL (stored):  0.1000000000000000055511151231257827021181583404541015625
TRUE VALUE:      0.1000000000000000000000000000000000000000000000000000000
                                    ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲
                                    DIFFERENCE = +0.00000000000000000555...
```

The error is smaller (more bits available), but it is still there.

### The Error in One Picture

```
WHAT WE WANT:     0.1

WHAT IS STORED:   sum of: 1/16 + 1/32 + 1/256 + 1/512 + 1/4096 + ...
                  (a finite number of power-of-2 fractions)

                  ┌─────────────────────────────────────────────────┐
                  │ 0.1000000000000000000000000000  ← true 0.1      │
                  │ 0.1000000014901161193847656250  ← stored float  │
                  │         ▲                                       │
                  │         │                                       │
                  │    These digits SHOULD be all zeros,            │
                  │    but the binary sum does not land exactly     │
                  │    on 0.1 — it OVERSHOOTS by 0.0000000015...    │
                  │                                                 │
                  │    WHY? Because 1/10 cannot be built from       │
                  │    a finite sum of 1/2 + 1/4 + 1/8 + ...        │
                  │    It requires INFINITELY many terms.           │
                  │    The computer only has 23 bits (float)        │
                  │    or 52 bits (double), so the sum is           │
                  │    always slightly wrong.                       │
                  └─────────────────────────────────────────────────┘
```

### Step 4 — The Same Happens to 0.2

```
0.2 × 2 = 0.4  → 0
0.4 × 2 = 0.8  → 0
0.8 × 2 = 1.6  → 1
0.6 × 2 = 1.2  → 1
0.2 × 2 = 0.4  → 0  ← cycle!
...

0.2 (decimal) = 0.001100110011001100110011... (binary)
                     ╰──────╯╰──────╯
                      "0011"   "0011"  ← same repeating group
```

Normalized: `1.1001100110011... × 2⁻³`

Again truncated to 23 (or 52) bits, again rounded, again **not exact**.

### Step 5 — Adding Two Wrong Numbers

Now the CPU adds the two imprecise stored values:

```
  Stored 0.1 = 0.100000001490116119384765625      (float)
+ Stored 0.2 = 0.200000002980232238769531250      (float)
─────────────────────────────────────────────
  Result     = 0.300000011920928955078125000      (float)
  True 0.3   = 0.300000000000000000000000000
                       ▲▲▲▲▲▲▲▲▲
                       the error from both operands combined
```

For a 64-bit double (Python):

```
  Stored 0.1 = 0.10000000000000000555...
+ Stored 0.2 = 0.20000000000000001110...
────────────────────────────────────────
  Result     = 0.30000000000000004441...
  True 0.3   = 0.30000000000000000000...
                                 ▲▲▲▲
                                 combined error
```

**This is why `0.1 + 0.2 != 0.3`.** Both operands carry a small error, and the
sum carries the combined error. The result is the closest representable
floating-point number to the true answer — but it is not the true answer.

### Step 6 — The Full Bit Layout of 0.1 (float, 32-bit)

```
0 01111011 10011001100110011001101
│ ╰──┬───╯ ╰──────────┬──────────╯
│    │                 │
│    │                 └─ mantissa: 10011001100110011001101
│    │                              (repeating 0011 pattern, truncated + rounded)
│    │
│    └─ exponent: 01111011 = 123 decimal, minus bias 127 = -4
│
└─ sign: 0 (positive)

Value = (-1)^0 × 1.10011001100110011001101 × 2^(-4)
      = 0.000110011001100110011001101 (binary)
      = 0.100000001490116119384765625 (decimal)
      ≠ 0.1
```

### Visual Summary

```
       DECIMAL                        BINARY (IEEE 754)
    ┌──────────┐      multiply       ┌──────────────────────────────────┐
    │   0.1    │  ──── by 2 ────►    │ 0.00011001100110011001100110...  │
    └──────────┘      repeatedly     │         (infinite, repeating)    │
                                     └────────────────┬─────────────────┘
                                                      │
                                               truncate to 23/52 bits
                                               + round last bit
                                                      │
                                                      ▼
                                     ┌──────────────────────────────────┐
                                     │ 0.00011001100110011001101        │
                                     │  = 0.10000000149... (NOT 0.1)    │
                                     └──────────────────────────────────┘
                                                      │
                                                ERROR IS HERE
                                     The infinite pattern was cut short.
                                     The stored number is an approximation.
```

### Why Exactly These Numbers?

Not all decimal numbers have this problem. The rule is simple:

- A decimal fraction can be stored **exactly** in binary only if its denominator
  is a **power of 2**.
- 0.5 = 1/2 → exact (denominator is 2¹)
- 0.25 = 1/4 → exact (denominator is 2²)
- 0.75 = 3/4 → exact (denominator is 2²)
- 0.1 = 1/10 → **not exact** (10 = 2 × 5, the factor 5 causes infinite repetition)
- 0.2 = 1/5 → **not exact** (5 is not a power of 2)
- 0.3 = 3/10 → **not exact**

Any fraction with a factor of 5 (or any odd prime) in the denominator will
produce an infinitely repeating binary expansion, which must be truncated,
which introduces error.

## Results

### C (32-bit float)

```
1) 0.1 + 0.2 = 0.30000001192092895508
   Expected:    0.30000000000000000000
   Equal to 0.3? yes  (both sides rounded to the same imprecise value)

2) 0.1 added 10 times = 1.00000011920928955078
   Expected:             1.00000000000000000000
   Equal to 1.0? no

3) (1/3) * 3 = 1.00000000000000000000
   Equal to 1.0? yes  (lucky rounding)

4) Associativity: (a + b) + c  vs  a + (b + c)
   a=1e-7, b=1.0, c=-1.0
   (a + b) + c = 0.00000011920928955078
   a + (b + c) = 0.00000010000000116861
```

### Haskell (32-bit Float)

```
1) 0.1 + 0.2 = 0.30000000000000000000
   Equal to 0.3? yes

2) 0.1 added 10 times = 1.00000010000000000000
   Equal to 1.0? no

3) (1/3) * 3 = 1.00000000000000000000
   Equal to 1.0? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 0.00000011920929000000
   a + (b + c) = 0.00000010000000000000
```

### Python (64-bit float)

```
1) 0.1 + 0.2 = 0.30000000000000004441
   Expected:    0.30000000000000000000
   Equal to 0.3? no

2) 0.1 added 10 times = 0.99999999999999988898
   Expected:             1.00000000000000000000
   Equal to 1.0? no

3) (1/3) * 3 = 1.00000000000000000000
   Equal to 1.0? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   a=1e-16, b=1.0, c=-1.0
   (a + b) + c = 0.00000000000000000000
   a + (b + c) = 0.00000000000000010000
```

## What These Errors Demonstrate

| Error | Cause |
|---|---|
| 0.1 + 0.2 != 0.3 | 0.1 and 0.2 cannot be represented exactly in binary |
| 0.1 × 10 != 1.0 | Rounding errors accumulate with repeated operations |
| (1/3) × 3 = 1.0 | Sometimes errors cancel out — but you cannot rely on it |
| (a+b)+c != a+(b+c) | Floating-point addition is **not associative** |

## Why Simple Arithmetic Is Not Enough

For any computation where **exact** results matter — financial calculations,
scientific simulations, equality comparisons — standard floating-point arithmetic
is unreliable. The alternatives are:

- **Arbitrary-precision libraries** — e.g. GMP (C), `Decimal` (Python),
  `Data.Scientific` (Haskell) — store numbers with as many digits as needed.
- **Fixed-point arithmetic** — represent values as integers scaled by a known
  factor (e.g. store cents instead of dollars).
- **Rational arithmetic** — store numbers as exact fractions (numerator and
  denominator), avoiding decimal conversion entirely. Available in Haskell
  (`Data.Ratio`) and Python (`fractions.Fraction`).
- **Epsilon comparison** — instead of `a == b`, use `|a - b| < epsilon` to
  compare floating-point numbers within a tolerance.

The IEEE 754 standard is an excellent engineering tradeoff — it is fast, compact,
and sufficient for most purposes. But it is a **finite approximation** of infinite
mathematics, and understanding its limits is essential for writing correct software.

## How the Fix Libraries Work

The fix programs in this project demonstrate how to get **exact** results using
libraries that avoid IEEE 754 binary representation entirely.

### The Core Idea

The fundamental problem is that IEEE 754 stores numbers as sums of powers of 2.
Since 1/10 cannot be expressed as a finite sum of powers of 2, it is stored
approximately. The fix libraries avoid this by **never converting to binary
floating-point** in the first place:

| Approach | How it stores 0.1 | Exact? |
|---|---|---|
| IEEE 754 `float`/`double` | `1.10011001100...` × 2⁻⁴ (truncated binary) | No |
| **Decimal** (Python) | Digits `1`, exponent `-1` (base 10) | Yes |
| **Rational / Fraction** | Numerator `1`, denominator `10` | Yes |
| **GMP rational** (C) | `mpq_t` storing `1/10` as two integers | Yes |

### Python: `decimal.Decimal`

Stores numbers in **base 10** with arbitrary precision. Since 0.1 is exact in
base 10, there is no rounding error. However, numbers like 1/3 still cannot
be represented exactly (just like in pen-and-paper decimal arithmetic).

```python
from decimal import Decimal
Decimal("0.1") + Decimal("0.2") == Decimal("0.3")  # True
```

### Python: `fractions.Fraction`

Stores numbers as exact **ratios of integers** (numerator/denominator). Every
rational number is represented exactly — including 1/3. No rounding ever occurs.

```python
from fractions import Fraction
Fraction(1, 10) + Fraction(2, 10) == Fraction(3, 10)  # True
Fraction(1, 3) * 3 == 1                                # True
```

### Haskell: `Data.Ratio` (Rational)

The same idea as Python's `Fraction` — exact rational arithmetic built into the
standard library.

```haskell
import Data.Ratio ((%))
(1 % 10) + (2 % 10) == (3 % 10)  -- True
(1 % 3) * 3 == 1                   -- True
```

### C: GMP (`libgmp`) — `mpq_t` rational type

The GNU Multiple Precision library provides `mpq_t` — rational numbers stored
as pairs of arbitrary-precision integers. All arithmetic is exact.

```c
#include <gmp.h>
mpq_t a, b, sum;
mpq_set_ui(a, 1, 10);   /* a = 1/10 */
mpq_set_ui(b, 2, 10);   /* b = 2/10 */
mpq_add(sum, a, b);      /* sum = 3/10 (exact) */
```

**Note:** GMP requires the `-lgmp` linker flag and the `libgmp-dev` package.

### Fix Results

All four original errors are corrected:

| Test | IEEE 754 result | Fix library result |
|---|---|---|
| 0.1 + 0.2 = 0.3? | No (Python), Yes* (C/Haskell) | **Yes** (all) |
| 0.1 × 10 = 1.0? | No | **Yes** |
| (1/3) × 3 = 1.0? | Yes (lucky rounding) | **Yes** (Fraction/Rational), No (Decimal†) |
| (a+b)+c = a+(b+c)? | No | **Yes** (all) |

\* C and Haskell `float` comparison says "yes" because both sides round to the
same imprecise value — the result is still wrong, just equally wrong.

† `Decimal` uses finite base-10 precision, so 1/3 is still truncated (0.333...),
just like writing it by hand in decimal. Only true rational arithmetic
(Fraction, Data.Ratio, GMP `mpq_t`) can represent 1/3 exactly.

### A Note on Display vs. Computation

Even when using exact arithmetic libraries, the **display** of results may
sometimes reintroduce floating-point artifacts. For example, if a program
converts an exact rational value (like `3/10`) to a hardware `double` for
printing (e.g. via `printf("%.20f", mpq_get_d(x))`), the displayed number
may show errors like `0.29999999999999998890` — even though the internal
value is exactly `3/10`.

This is purely a **display problem**, not a computation problem. The rational
libraries store and compare values exactly. The error only appears when the
exact value is converted back to an IEEE 754 `double` for formatting. The fix
programs in this project avoid this by using the libraries' own printing
functions (GMP's `mpf_set_q` + `gmp_printf`, Python's native `Decimal`/`Fraction`
`__str__`, Haskell's `show` for `Rational`).

If you see unexpected digits in the output of a fix program, check whether the
value is being printed through a `float`/`double` conversion — the computation
itself is almost certainly exact.

### Fix Results — Full Output

#### C (GMP rational arithmetic)

```
1) 1/10 + 2/10 = 3/10 = 0.30000000000000000000
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 = 1.00000000000000000000
   Equal to 1? yes

3) (1/3) * 3 = 1 = 1.00000000000000000000
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1/10000000
   a + (b + c) = 1/10000000
   Equal? yes
```

#### Haskell (Data.Ratio)

```
1) 1/10 + 2/10 = 3 % 10 = 0.30000000000000000000
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 % 1 = 1.00000000000000000000
   Equal to 1? yes

3) (1/3) * 3 = 1 % 1 = 1.00000000000000000000
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1 % 10000000
   a + (b + c) = 1 % 10000000
```

#### Python (Decimal)

```
1) 0.1 + 0.2 = 0.3
   Equal to 0.3? yes

2) 0.1 added 10 times = 1.0
   Equal to 1.0? yes

3) (1/3) * 3 = 0.99999999999999999999999999999999999999999999999999
   Equal to 1.0? no
   (Decimal still truncates 1/3 — it has finite precision too)

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1E-16
   a + (b + c) = 1E-16
```

#### Python (Fraction)

```
1) 1/10 + 2/10 = 3/10 = 0.3
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 = 1.0
   Equal to 1? yes

3) (1/3) * 3 = 1 = 1.0
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1/10000000000000000 = 1e-16
   a + (b + c) = 1/10000000000000000 = 1e-16
```

### The Tradeoff

| | IEEE 754 | Decimal | Rational |
|---|---|---|---|
| **Speed** | Hardware-accelerated | ~10-100× slower | ~10-100× slower |
| **Memory** | 4 or 8 bytes | Variable | Variable (grows with complexity) |
| **Exact for 0.1?** | No | Yes | Yes |
| **Exact for 1/3?** | No | No | Yes |
| **Use case** | General computation, graphics, ML | Finance, currency | Symbolic math, exact proofs |

## Project Structure

```
aritmetika/
├── README.md
├── c/
│   ├── Makefile
│   └── src/
│       ├── main.c          ← demonstrates float errors
│       └── fix.c           ← fixes errors using GMP rational arithmetic
├── haskell/
│   ├── Makefile
│   └── src/
│       ├── Main.hs         ← demonstrates float errors
│       └── Fix.hs          ← fixes errors using Data.Ratio
└── python/
    └── src/
        ├── float_errors.py ← demonstrates float errors
        └── float_fix.py    ← fixes errors using Decimal and Fraction
```

## How to Run

```bash
# C — error demonstration
cd c && make run

# C — fix with GMP (requires libgmp-dev)
cd c && make run-fix

# Haskell — error demonstration
cd haskell && make run

# Haskell — fix with Data.Ratio
cd haskell && make run-fix

# Python — error demonstration
python3 python/src/float_errors.py

# Python — fix with Decimal and Fraction
python3 python/src/float_fix.py
```
