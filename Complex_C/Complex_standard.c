/*
 * Task: Complex Numbers (Task 15)
 * Group: Comp-math
 * Student: Kudermin Roman
 * File: Complex_standard.c
 * Description: Standalone program utilizing the C99 standard library <complex.h>.
 * Used as a reference implementation to demonstrate standard complex number
 * capabilities and mathematical functions provided by the compiler.
 */

#include <stdio.h>
#include <complex.h>
#include <tgmath.h>
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif

// ========== Input/Output Functions ==========

void print_complex_standard(double complex z)
{
    double re = creal(z);
    double im = cimag(z);

    // Check zero
    if (fabs(im) < 1e-9)
    {
        printf("%.6f", re);
    }
    else if (fabs(re) < 1e-9)
    {
        printf("%.6fi", im);
    }
    else if (im > 0)
    {
        printf("%.6f + %.6fi", re, im);
    }
    else
    {
        printf("%.6f - %.6fi", re, -im);
    }
}

// ========== Comparison Tests ==========

void test_basic_operations(void)
{
    printf("\n=== Test 1: Basic Operations (Standard Library) ===\n");

    // Init vars
    double complex c1 = 3.0 + 4.0 * I;
    double complex c2 = 1.0 - 2.0 * I;

    printf("c1 = ");
    print_complex_standard(c1);
    printf("\n");

    printf("c2 = ");
    print_complex_standard(c2);
    printf("\n");

    // Arithmetic ops
    printf("c1 + c2 = ");
    print_complex_standard(c1 + c2);
    printf("\n");

    printf("c1 - c2 = ");
    print_complex_standard(c1 - c2);
    printf("\n");

    printf("c1 * c2 = ");
    print_complex_standard(c1 * c2);
    printf("\n");

    printf("c1 / c2 = ");
    print_complex_standard(c1 / c2);
    printf("\n");

    printf("conj(c1) = ");
    print_complex_standard(conj(c1));
    printf("\n");
}

void test_properties(void)
{
    printf("\n=== Test 2: Modulus and Argument (Standard Library) ===\n");

    double complex c = 3.0 + 4.0 * I;

    printf("c = ");
    print_complex_standard(c);
    printf("\n");

    // Polar info
    printf("Modulus |c| = %.6f (using cabs)\n", cabs(c));
    printf("Argument arg(c) = %.6f rad (using carg)\n", carg(c));
    printf("Argument in degrees = %.2f°\n", carg(c) * 180.0 / PI);
}

void test_polynomial(void)
{
    printf("\n=== Test 3: Polynomial Evaluation (Standard Library) ===\n");

    // P(z) definition
    // P(z) = 1 + (2+i)z + (1-i)z^2
    double complex coeffs[3] = {
        1.0 + 0.0 * I,
        2.0 + 1.0 * I,
        1.0 - 1.0 * I};

    double complex z = 1.0 + 1.0 * I;

    // Horner's method
    double complex result = coeffs[2];
    for (int i = 1; i >= 0; i--)
    {
        result = result * z + coeffs[i];
    }

    printf("P(z) = 1 + (2+i)z + (1-i)z^2\n");
    printf("z = ");
    print_complex_standard(z);
    printf("\n");
    printf("P(z) = ");
    print_complex_standard(result);
    printf("\n");
}

void test_quadratic_solver(void)
{
    printf("\n=== Test 4: Quadratic Solver (Standard Library) ===\n");

    double complex a = 1.0 + 1.0 * I;
    double complex b = 2.0 - 1.0 * I;
    double complex c = 1.0 + 2.0 * I;

    printf("Equation: (1+i)z^2 + (2-i)z + (1+2i) = 0\n");

    // Calc discriminant
    double complex discriminant = b * b - 4.0 * a * c;
    double complex sqrt_disc = csqrt(discriminant);

    // Find roots
    double complex root1 = (-b + sqrt_disc) / (2.0 * a);
    double complex root2 = (-b - sqrt_disc) / (2.0 * a);

    printf("Root 1: ");
    print_complex_standard(root1);
    printf("\n");

    printf("Root 2: ");
    print_complex_standard(root2);
    printf("\n");
}

void test_series_comparison(void)
{
    printf("\n=== Test 5: Series vs Standard Functions ===\n");

    double complex z = 0.5 + 0.3 * I;
    double epsilon = 1e-6;

    printf("z = ");
    print_complex_standard(z);
    printf("\n");

    // Manual ln(1+z)
    double complex sum_ln = 0.0;
    double complex term = z;
    int sign = 1;
    int terms_ln = 0;

    for (int n = 1; n <= 5000; n++)
    {
        double complex term_to_add = term / (double)n * sign;

        if (cabs(term_to_add) < epsilon)
            break;

        sum_ln += term_to_add;
        terms_ln++;

        term *= z;
        sign = -sign;
    }

    double complex clog_result = clog(1.0 + z);

    printf("\nln(1+z) series result: ");
    print_complex_standard(sum_ln);
    printf(" (%d terms)\n", terms_ln);

    printf("clog(1+z) from <complex.h>: ");
    print_complex_standard(clog_result);
    printf("\n");

    printf("Difference: %.10f\n", cabs(sum_ln - clog_result));

    // Manual arctan
    double complex sum_atan = 0.0;
    double complex z_sq = z * z;
    term = z;
    sign = 1;
    int terms_atan = 0;

    for (int n = 0; n <= 5000; n++)
    {
        int denom = 2 * n + 1;
        double complex term_to_add = term / (double)denom * sign;

        if (cabs(term_to_add) < epsilon)
            break;

        sum_atan += term_to_add;
        terms_atan++;

        term *= z_sq;
        sign = -sign;
    }

    double complex catan_result = catan(z);

    printf("\narctan(z) series result: ");
    print_complex_standard(sum_atan);
    printf(" (%d terms)\n", terms_atan);

    printf("catan(z) from <complex.h>: ");
    print_complex_standard(catan_result);
    printf("\n");

    // Show diff
    printf("Difference: %.10f\n", cabs(sum_atan - catan_result));
}

void test_roots(void)
{
    printf("\n=== Test 6: Roots (Standard Library) ===\n");

    double complex c1 = 4.0 + 0.0 * I;
    double complex c2 = -1.0 + 0.0 * I;
    double complex c3 = 0.0 + 1.0 * I;
    double complex c4 = -8.0 + 0.0 * I;

    // Sqrt tests
    printf("sqrt(4) = ");
    print_complex_standard(csqrt(c1));
    printf("\n");

    printf("sqrt(-1) = ");
    print_complex_standard(csqrt(c2));
    printf("\n");

    printf("sqrt(i) = ");
    print_complex_standard(csqrt(c3));
    printf("\n");

    // Cube root
    printf("cbrt(-8) = ");
    print_complex_standard(cpow(c4, 1.0 / 3.0));
    printf("\n");
}

void test_exponential(void)
{
    printf("\n=== Test 7: Exponential and Trigonometric (Standard Library) ===\n");

    double complex z = 1.0 + 1.0 * I;

    printf("z = ");
    print_complex_standard(z);
    printf("\n");

    // Trig functions
    printf("exp(z) = ");
    print_complex_standard(cexp(z));
    printf("\n");

    printf("sin(z) = ");
    print_complex_standard(csin(z));
    printf("\n");

    printf("cos(z) = ");
    print_complex_standard(ccos(z));
    printf("\n");

    printf("tan(z) = ");
    print_complex_standard(ctan(z));
    printf("\n");

    printf("sinh(z) = ");
    print_complex_standard(csinh(z));
    printf("\n");

    printf("cosh(z) = ");
    print_complex_standard(ccosh(z));
    printf("\n");
}

void test_additional_functions(void)
{
    printf("\n=== Test 8: Additional Standard Functions ===\n");

    double complex z = 0.5 + 0.5 * I;

    printf("z = ");
    print_complex_standard(z);
    printf("\n\n");

    // Inverse trig
    printf("clog(z) = ");
    print_complex_standard(clog(z));
    printf("\n");

    printf("catan(z) = ");
    print_complex_standard(catan(z));
    printf("\n");

    printf("casin(z) = ");
    print_complex_standard(casin(z));
    printf("\n");

    printf("cacos(z) = ");
    print_complex_standard(cacos(z));
    printf("\n");

    printf("ctanh(z) = ");
    print_complex_standard(ctanh(z));
    printf("\n");

    printf("casinh(z) = ");
    print_complex_standard(casinh(z));
    printf("\n");

    printf("cacosh(1+i) = ");
    print_complex_standard(cacosh(1.0 + 1.0 * I));
    printf("\n");

    printf("catanh(0.5+0.5i) = ");
    print_complex_standard(catanh(0.5 + 0.5 * I));
    printf("\n");
}

void test_power_functions(void)
{
    printf("\n=== Test 9: Power and Root Functions ===\n");

    double complex z = 2.0 + 2.0 * I;

    printf("z = ");
    print_complex_standard(z);
    printf("\n\n");

    // Powers
    printf("z^2 = ");
    print_complex_standard(cpow(z, 2.0));
    printf("\n");

    printf("z^3 = ");
    print_complex_standard(cpow(z, 3.0));
    printf("\n");

    printf("z^0.5 (sqrt) = ");
    print_complex_standard(cpow(z, 0.5));
    printf("\n");

    printf("z^(1/3) (cbrt) = ");
    print_complex_standard(cpow(z, 1.0 / 3.0));
    printf("\n");

    printf("z^i = ");
    print_complex_standard(cpow(z, 1.0 * I));
    printf("\n");

    printf("z^(1+i) = ");
    print_complex_standard(cpow(z, 1.0 + 1.0 * I));
    printf("\n");

    // Euler identity
    printf("\ne^(i*pi) + 1 (Euler's identity) = ");
    print_complex_standard(cexp(I * PI) + 1.0);
    printf("\n");
}

void test_projection_and_phase(void)
{
    printf("\n=== Test 10: Projection and Phase Functions ===\n");

    double complex z1 = 3.0 + 4.0 * I;
    double complex z2 = INFINITY + 2.0 * I;
    double complex z3 = 1.0 + INFINITY * I;

    printf("z1 = ");
    print_complex_standard(z1);
    printf("\n");
    printf("cproj(z1) = ");
    print_complex_standard(cproj(z1));
    printf("\n");
    printf("creal(z1) = %.6f\n", creal(z1));
    printf("cimag(z1) = %.6f\n", cimag(z1));

    printf("\nz2 = inf + 2i\n");
    printf("cproj(z2) = ");
    print_complex_standard(cproj(z2));
    printf("\n");

    printf("\nz3 = 1 + inf*i\n");
    printf("cproj(z3) = ");
    print_complex_standard(cproj(z3));
    printf("\n");
}

void test_euler_formula(void)
{
    printf("\n=== Test 11: Euler's Formula Verification ===\n");

    double theta = PI / 4.0; // 45 degrees

    printf("Euler's formula: e^(i*theta) = cos(theta) + i*sin(theta)\n");
    printf("theta = pi/4 = %.6f rad\n\n", theta);

    // Calculate terms
    double complex euler = cexp(I * theta);
    double complex trig = cos(theta) + I * sin(theta);

    printf("e^(i*theta) = ");
    print_complex_standard(euler);
    printf("\n");

    printf("cos(theta) + i*sin(theta) = ");
    print_complex_standard(trig);
    printf("\n");

    printf("Difference: %.10f\n", cabs(euler - trig));
}

void test_de_moivre(void)
{
    printf("\n=== Test 12: De Moivre's Formula ===\n");

    double r = 2.0;
    double theta = PI / 6.0;
    int n = 3;

    printf("De Moivre: (r*e^(i*theta))^n = r^n * e^(i*n*theta)\n");
    printf("r = %.1f, theta = pi/6, n = %d\n\n", r, n);

    // Calc both sides
    double complex z = r * cexp(I * theta);
    double complex direct = cpow(z, n);
    double complex formula = pow(r, n) * cexp(I * n * theta);

    printf("Direct: z^%d = ", n);
    print_complex_standard(direct);
    printf("\n");

    printf("Formula: r^%d * e^(i*%d*theta) = ", n, n);
    print_complex_standard(formula);
    printf("\n");

    printf("Difference: %.10f\n", cabs(direct - formula));
}

// ========== Main ==========

int main(void)
{
    // Entry point
    printf("=== Complex Numbers using C99 Standard Library ===\n");
    printf("Using <complex.h> and <tgmath.h>\n");

    test_basic_operations();
    test_properties();
    test_polynomial();
    test_quadratic_solver();
    test_series_comparison();
    test_roots();
    test_exponential();

    printf("\n=== All tests completed ===\n");
    printf("Compare these results with your custom Complex implementation!\n");

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}