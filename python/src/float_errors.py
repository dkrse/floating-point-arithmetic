"""Floating-point arithmetic errors with small numbers."""


def main():
    print("Floating-point arithmetic errors with small numbers")
    print("===================================================")
    print()

    # Addition: 0.1 + 0.2 != 0.3
    a = 0.1
    b = 0.2
    s = a + b
    print(f"1) 0.1 + 0.2 = {s:.20f}")
    print(f"   Expected:    0.30000000000000000000")
    print(f"   Equal to 0.3? {'yes' if s == 0.3 else 'no'}")
    print()

    # Repeated addition vs multiplication
    acc = 0.0
    for _ in range(10):
        acc += 0.1
    print(f"2) 0.1 added 10 times = {acc:.20f}")
    print(f"   Expected:             1.00000000000000000000")
    print(f"   Equal to 1.0? {'yes' if acc == 1.0 else 'no'}")
    print()

    # Subtraction cancellation
    x = 1.0 / 3.0
    y = x * 3.0
    print(f"3) (1/3) * 3 = {y:.20f}")
    print(f"   Equal to 1.0? {'yes' if y == 1.0 else 'no'}")
    print()

    # Associativity failure
    p = 1e-16
    q = 1.0
    r = -1.0
    print(f"4) Associativity: (a + b) + c  vs  a + (b + c)")
    print(f"   a=1e-16, b=1.0, c=-1.0")
    print(f"   (a + b) + c = {(p + q) + r:.20f}")
    print(f"   a + (b + c) = {p + (q + r):.20f}")


if __name__ == "__main__":
    main()
