"""Fixing floating-point errors using decimal and fractions libraries."""

from decimal import Decimal, getcontext
from fractions import Fraction


def main():
    print("Fixing floating-point errors")
    print("============================")
    print()

    # --- Method 1: decimal.Decimal ---
    print("=== Method 1: decimal.Decimal ===")
    print()

    getcontext().prec = 50

    # 1) 0.1 + 0.2
    a = Decimal("0.1")
    b = Decimal("0.2")
    s = a + b
    print(f"1) 0.1 + 0.2 = {s}")
    print(f"   Equal to 0.3? {'yes' if s == Decimal('0.3') else 'no'}")
    print()

    # 2) 0.1 added 10 times
    acc = Decimal("0.0")
    for _ in range(10):
        acc += Decimal("0.1")
    print(f"2) 0.1 added 10 times = {acc}")
    print(f"   Equal to 1.0? {'yes' if acc == Decimal('1.0') else 'no'}")
    print()

    # 3) (1/3) * 3
    x = Decimal(1) / Decimal(3)
    y = x * 3
    print(f"3) (1/3) * 3 = {y}")
    print(f"   Equal to 1.0? {'yes' if y == Decimal('1.0') else 'no'}")
    print(f"   (Decimal still truncates 1/3 — it has finite precision too)")
    print()

    # 4) Associativity
    p = Decimal("1e-16")
    q = Decimal("1.0")
    r = Decimal("-1.0")
    print(f"4) Associativity: (a + b) + c  vs  a + (b + c)")
    print(f"   (a + b) + c = {(p + q) + r}")
    print(f"   a + (b + c) = {p + (q + r)}")
    print()

    # --- Method 2: fractions.Fraction ---
    print("=== Method 2: fractions.Fraction ===")
    print()

    # 1) 0.1 + 0.2
    a = Fraction(1, 10)
    b = Fraction(2, 10)
    s = a + b
    print(f"1) 1/10 + 2/10 = {s} = {float(s)}")
    print(f"   Equal to 3/10? {'yes' if s == Fraction(3, 10) else 'no'}")
    print()

    # 2) 0.1 added 10 times
    acc = Fraction(0)
    for _ in range(10):
        acc += Fraction(1, 10)
    print(f"2) 1/10 added 10 times = {acc} = {float(acc)}")
    print(f"   Equal to 1? {'yes' if acc == 1 else 'no'}")
    print()

    # 3) (1/3) * 3
    x = Fraction(1, 3)
    y = x * 3
    print(f"3) (1/3) * 3 = {y} = {float(y)}")
    print(f"   Equal to 1? {'yes' if y == 1 else 'no'}")
    print()

    # 4) Associativity
    p = Fraction(1, 10**16)
    q = Fraction(1)
    r = Fraction(-1)
    print(f"4) Associativity: (a + b) + c  vs  a + (b + c)")
    print(f"   (a + b) + c = {(p + q) + r} = {float((p + q) + r)}")
    print(f"   a + (b + c) = {p + (q + r)} = {float(p + (q + r))}")


if __name__ == "__main__":
    main()
