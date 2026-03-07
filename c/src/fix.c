#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>

static void print_rational_decimal(mpq_t val, unsigned int digits)
{
    mpf_t f;
    mpf_init2(f, digits * 4);
    mpf_set_q(f, val);
    gmp_printf("%.*Ff", digits, f);
    mpf_clear(f);
}

int main(void)
{
    printf("Fixing floating-point errors with GMP (GNU Multiple Precision)\n");
    printf("===============================================================\n\n");

    mpq_t a, b, s, expected, acc, tenth, one, x, y, three;
    mpq_t p, q, r, left, right;

    /* 1) 0.1 + 0.2 = 0.3 */
    mpq_inits(a, b, s, expected, NULL);
    mpq_set_ui(a, 1, 10);       /* a = 1/10 */
    mpq_set_ui(b, 2, 10);       /* b = 2/10 = 1/5 */
    mpq_add(s, a, b);           /* s = a + b */
    mpq_set_ui(expected, 3, 10);

    gmp_printf("1) 1/10 + 2/10 = %Qd = ", s);
    print_rational_decimal(s, 20);
    printf("\n");
    printf("   Equal to 3/10? %s\n\n", mpq_equal(s, expected) ? "yes" : "no");
    mpq_clears(a, b, s, expected, NULL);

    /* 2) 0.1 added 10 times */
    mpq_inits(acc, tenth, one, NULL);
    mpq_set_ui(acc, 0, 1);
    mpq_set_ui(tenth, 1, 10);
    mpq_set_ui(one, 1, 1);

    for (int i = 0; i < 10; i++)
        mpq_add(acc, acc, tenth);

    gmp_printf("2) 1/10 added 10 times = %Qd = ", acc);
    print_rational_decimal(acc, 20);
    printf("\n");
    printf("   Equal to 1? %s\n\n", mpq_equal(acc, one) ? "yes" : "no");
    mpq_clears(acc, tenth, one, NULL);

    /* 3) (1/3) * 3 */
    mpq_inits(x, y, three, one, NULL);
    mpq_set_ui(x, 1, 3);
    mpq_set_ui(three, 3, 1);
    mpq_mul(y, x, three);
    mpq_set_ui(one, 1, 1);

    gmp_printf("3) (1/3) * 3 = %Qd = ", y);
    print_rational_decimal(y, 20);
    printf("\n");
    printf("   Equal to 1? %s\n\n", mpq_equal(y, one) ? "yes" : "no");
    mpq_clears(x, y, three, one, NULL);

    /* 4) Associativity */
    mpq_inits(p, q, r, left, right, NULL);
    mpq_set_ui(p, 1, 10000000);  /* 1e-7 */
    mpq_set_ui(q, 1, 1);
    mpq_set_si(r, -1, 1);

    mpq_add(left, p, q);
    mpq_add(left, left, r);     /* (p + q) + r */

    mpq_add(right, q, r);
    mpq_add(right, p, right);   /* p + (q + r) */

    printf("4) Associativity: (a + b) + c  vs  a + (b + c)\n");
    gmp_printf("   (a + b) + c = %Qd\n", left);
    gmp_printf("   a + (b + c) = %Qd\n", right);
    printf("   Equal? %s\n", mpq_equal(left, right) ? "yes" : "no");
    mpq_clears(p, q, r, left, right, NULL);

    return 0;
}
