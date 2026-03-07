#include <stdio.h>

int main(void)
{
    float a = 0.1f;
    float b = 0.2f;
    float sum = a + b;

    printf("Floating-point arithmetic errors with small numbers\n");
    printf("===================================================\n\n");

    /* Addition: 0.1 + 0.2 != 0.3 */
    printf("1) 0.1 + 0.2 = %.20f\n", sum);
    printf("   Expected:    0.30000000000000000000\n");
    printf("   Equal to 0.3? %s\n\n", (sum == 0.3f) ? "yes" : "no");

    /* Repeated addition vs multiplication */
    float acc = 0.0f;
    for (int i = 0; i < 10; i++)
        acc += 0.1f;

    printf("2) 0.1 added 10 times = %.20f\n", acc);
    printf("   Expected:             1.00000000000000000000\n");
    printf("   Equal to 1.0? %s\n\n", (acc == 1.0f) ? "yes" : "no");

    /* Subtraction cancellation */
    float x = 1.0f / 3.0f;
    float y = x * 3.0f;
    printf("3) (1/3) * 3 = %.20f\n", y);
    printf("   Equal to 1.0? %s\n\n", (y == 1.0f) ? "yes" : "no");

    /* Associativity failure */
    float p = 1e-7f;
    float q = 1.0f;
    float r = -1.0f;
    printf("4) Associativity: (a + b) + c  vs  a + (b + c)\n");
    printf("   a=1e-7, b=1.0, c=-1.0\n");
    printf("   (a + b) + c = %.20f\n", (p + q) + r);
    printf("   a + (b + c) = %.20f\n\n", p + (q + r));

    return 0;
}
