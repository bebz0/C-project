/*
 * Task: Complex Numbers (Task 15)
 * Group: Comp-math
 * Student: Kudermin Roman
 * File: Complex.c
 * Description: Core implementation of the custom Complex number library.
 * Contains logic for basic arithmetic, root finding, and advanced mathematical
 * algorithms including Cardano's method for cubic equations and Ferrari's
 * method for quartic equations.
 */

#include "Complex.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif

// ========== Helper Functions ==========

Complex make_complex(double re, double im)
{
    Complex z;
    z.re = re;
    z.im = im;
    return z;
}

int complex_equal(Complex c1, Complex c2, double tolerance)
{
    // Check tolerance
    return (fabs(c1.re - c2.re) < tolerance) && (fabs(c1.im - c2.im) < tolerance);
}

// ========== Input/Output Functions ==========

Complex read_complex_file(FILE *fp)
{
    Complex z = {0.0, 0.0};
    char line[256];
    double re = 0.0, im = 0.0;

    // Read line
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        return make_complex(NAN, NAN);
    }

    // Trim whitespace
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' || line[len - 1] == ' '))
    {
        line[--len] = '\0';
    }

    // Try parsing different formats
    // First: complex formats a+bi or a-bi
    if (sscanf(line, "%lf+%lfi", &re, &im) == 2)
    {
        // Success: a+bi
    }
    else if (sscanf(line, "%lf-%lfi", &re, &im) == 2)
    {
        im = -im; // Success: a-bi
    }
    // Second: purely imaginary "5i"
    else if (sscanf(line, "%lfi", &im) == 1 && strchr(line, 'i') != NULL)
    {
        re = 0.0;
    }
    // Third: real number "5" (no 'i')
    else if (sscanf(line, "%lf", &re) == 1 && strchr(line, 'i') == NULL)
    {
        im = 0.0;
    }
    else
    {
        return make_complex(NAN, NAN);
    }

    z.re = re;
    z.im = im;
    return z;
}

Complex read_complex(void)
{
    printf("Enter a complex number (e.g., 3+4i, 5-2i, 6, 7i): ");
    return read_complex_file(stdin);
}

void print_complex(Complex c)
{
    // Check NaN
    if (isnan(c.re) || isnan(c.im))
    {
        printf("nan");
        return;
    }

    // Format output
    if (fabs(c.im) < 1e-9)
    {
        printf("%.6f", c.re);
    }
    else if (fabs(c.re) < 1e-9)
    {
        printf("%.6fi", c.im);
    }
    else if (c.im > 0)
    {
        printf("%.6f + %.6fi", c.re, c.im);
    }
    else
    {
        printf("%.6f - %.6fi", c.re, -c.im);
    }
}

void print_complex_file(FILE *fp, Complex c)
{
    // Check NaN
    if (isnan(c.re) || isnan(c.im))
    {
        fprintf(fp, "nan");
        return;
    }

    // Format output
    if (fabs(c.im) < 1e-9)
    {
        fprintf(fp, "%.6f", c.re);
    }
    else if (fabs(c.re) < 1e-9)
    {
        fprintf(fp, "%.6fi", c.im);
    }
    else if (c.im > 0)
    {
        fprintf(fp, "%.6f + %.6fi", c.re, c.im);
    }
    else
    {
        fprintf(fp, "%.6f - %.6fi", c.re, -c.im);
    }
}

// ========== Basic Operations ==========

Complex complex_add(Complex c1, Complex c2)
{
    Complex result;
    result.re = c1.re + c2.re;
    result.im = c1.im + c2.im;
    return result;
}

Complex complex_sub(Complex c1, Complex c2)
{
    Complex result;
    result.re = c1.re - c2.re;
    result.im = c1.im - c2.im;
    return result;
}

Complex complex_mul(Complex c1, Complex c2)
{
    Complex result;
    result.re = c1.re * c2.re - c1.im * c2.im;
    result.im = c1.re * c2.im + c1.im * c2.re;
    return result;
}

Complex complex_div(Complex c1, Complex c2)
{
    Complex result;
    double denom = c2.re * c2.re + c2.im * c2.im;

    // Check zero
    if (fabs(denom) < 1e-15)
    {
        fprintf(stderr, "Error: Division by zero\n");
        result.re = result.im = NAN;
        return result;
    }
    result.re = (c1.re * c2.re + c1.im * c2.im) / denom;
    result.im = (c1.im * c2.re - c1.re * c2.im) / denom;
    return result;
}

Complex complex_conj(Complex c)
{
    return make_complex(c.re, -c.im);
}

Complex complex_pow(Complex c, int n)
{
    // Base case
    if (n == 0)
    {
        return make_complex(1.0, 0.0);
    }

    Complex result = make_complex(1.0, 0.0);
    Complex base = c;
    int exp = abs(n);

    // Binary exponentiation
    while (exp > 0)
    {
        if (exp % 2 == 1)
        {
            result = complex_mul(result, base);
        }
        base = complex_mul(base, base);
        exp /= 2;
    }

    // Handle negative
    if (n < 0)
    {
        Complex one = make_complex(1.0, 0.0);
        result = complex_div(one, result);
    }

    return result;
}

// ========== Properties ==========

double complex_abs(Complex c)
{
    return sqrt(c.re * c.re + c.im * c.im);
}

double complex_arg(Complex c)
{
    return atan2(c.im, c.re);
}

// ========== Roots ==========

Complex complex_sqrt(Complex c)
{
    // Positive real
    if (fabs(c.im) < 1e-15 && c.re >= 0)
    {
        return make_complex(sqrt(c.re), 0.0);
    }

    // Negative real
    if (fabs(c.im) < 1e-15 && c.re < 0)
    {
        return make_complex(0.0, sqrt(-c.re));
    }

    // General case
    double r = complex_abs(c);
    double theta = complex_arg(c);
    double sqrt_r = sqrt(r);
    Complex result;
    result.re = sqrt_r * cos(theta / 2.0);
    result.im = sqrt_r * sin(theta / 2.0);
    return result;
}

Complex complex_cbrt(Complex c)
{
    // Real numbers
    if (fabs(c.im) < 1e-15)
    {
        if (c.re >= 0)
        {
            return make_complex(cbrt(c.re), 0.0);
        }
        else
        {
            return make_complex(cbrt(c.re), 0.0); // cbrt handles negative numbers
        }
    }

    // General case
    double r = complex_abs(c);
    double theta = complex_arg(c);
    double cbrt_r = cbrt(r);
    Complex result;
    result.re = cbrt_r * cos(theta / 3.0);
    result.im = cbrt_r * sin(theta / 3.0);
    return result;
}

// ========== Polynomial Evaluation ==========

Complex eval_polynomial(Complex *coeffs, int degree, Complex z)
{
    // Horner's method
    Complex result = coeffs[degree];
    for (int i = degree - 1; i >= 0; i--)
    {
        result = complex_mul(result, z);
        result = complex_add(result, coeffs[i]);
    }
    return result;
}

// ========== Equation Solvers ==========

int solve_quadratic(Complex a, Complex b, Complex c, Complex roots[2])
{
    // Discriminant
    Complex b_sq = complex_mul(b, b);
    Complex four_ac = complex_mul(make_complex(4.0, 0.0), complex_mul(a, c));
    Complex discriminant = complex_sub(b_sq, four_ac);
    Complex sqrt_disc = complex_sqrt(discriminant);

    // Calc roots
    Complex two_a = complex_mul(make_complex(2.0, 0.0), a);
    Complex neg_b = make_complex(-b.re, -b.im);

    roots[0] = complex_div(complex_add(neg_b, sqrt_disc), two_a);
    roots[1] = complex_div(complex_sub(neg_b, sqrt_disc), two_a);

    return 2;
}

int solve_cubic_cardano(Complex a, Complex b, Complex c, Complex d, Complex roots[3])
{
    // Normalize equation: a z^3 + b z^2 + c z + d = 0 -> z^3 + b_norm z^2 + c_norm z + d_norm = 0
    Complex a_inv = complex_div(make_complex(1.0, 0.0), a);
    Complex b_norm = complex_mul(b, a_inv);
    Complex c_norm = complex_mul(c, a_inv);
    Complex d_norm = complex_mul(d, a_inv);

    // Depressed form: z = y - b/3
    Complex one_third = make_complex(1.0 / 3.0, 0.0);
    Complex b_third = complex_mul(b_norm, one_third);

    // p = c - b^2 / 3
    Complex b_sq = complex_mul(b_norm, b_norm);
    Complex three = make_complex(3.0, 0.0);
    Complex p = complex_sub(c_norm, complex_div(b_sq, three));

    // q = 2 b^3 / 27 - b c / 3 + d
    Complex b_cube = complex_mul(b_sq, b_norm);
    Complex two = make_complex(2.0, 0.0);
    Complex twenty_seven = make_complex(27.0, 0.0);
    Complex term1 = complex_div(complex_mul(two, b_cube), twenty_seven);
    Complex term2 = complex_div(complex_mul(b_norm, c_norm), three);
    Complex q = complex_add(complex_sub(term1, term2), d_norm);

    // Discriminant: Δ = (q/2)^2 + (p/3)^3
    Complex q_half = complex_div(q, make_complex(2.0, 0.0));
    Complex p_third = complex_div(p, three);
    Complex p_third_cube = complex_mul(p_third, complex_mul(p_third, p_third));
    Complex disc = complex_add(complex_mul(q_half, q_half), p_third_cube);

    // Cubic roots
    Complex sqrt_disc = complex_sqrt(disc);

    Complex neg_q_half = make_complex(-q_half.re, -q_half.im);
    Complex u = complex_cbrt(complex_add(neg_q_half, sqrt_disc));
    Complex v = complex_cbrt(complex_sub(neg_q_half, sqrt_disc));

    // Roots of unity
    Complex omega = make_complex(-0.5, sqrt(3.0) / 2.0);
    Complex omega_sq = complex_mul(omega, omega);

    roots[0] = complex_sub(complex_add(u, v), b_third);
    roots[1] = complex_sub(complex_add(complex_mul(u, omega), complex_mul(v, omega_sq)), b_third);
    roots[2] = complex_sub(complex_add(complex_mul(u, omega_sq), complex_mul(v, omega)), b_third);

    return 3;
}

int solve_quartic_ferrari(double a, double b, double c, double d, double e, Complex roots[4])
{
    // Normalize
    double B = b / a;
    double C = c / a;
    double D = d / a;
    double E = e / a;

    // Depressed quartic
    double p = C - 3.0 * B * B / 8.0;
    double q = D - B * C / 2.0 + B * B * B / 8.0;
    double r = E - B * D / 4.0 + B * B * C / 16.0 - 3.0 * B * B * B * B / 256.0;

    // Auxiliary cubic
    Complex cubic_roots[3];
    Complex ca = make_complex(1.0, 0.0);
    Complex cb = make_complex(p, 0.0);
    Complex cc = make_complex(p * p / 4.0 - r, 0.0);
    Complex cd = make_complex(-q * q / 8.0, 0.0);
    solve_cubic_cardano(ca, cb, cc, cd, cubic_roots);

    Complex m = cubic_roots[0];
    Complex sqrt_2m = complex_sqrt(complex_mul(make_complex(2.0, 0.0), m));

    // Solve quadratics
    Complex quad_roots1[2], quad_roots2[2];
    Complex qa1 = make_complex(1.0, 0.0);
    Complex qb1 = sqrt_2m;
    Complex qc1 = complex_add(m, make_complex(p / 2.0, 0.0));

    if (complex_abs(sqrt_2m) > 1e-15)
    {
        qc1 = complex_add(qc1, complex_div(make_complex(q, 0.0),
                                           complex_mul(make_complex(2.0, 0.0), sqrt_2m)));
    }

    solve_quadratic(qa1, qb1, qc1, quad_roots1);

    Complex qb2 = make_complex(-sqrt_2m.re, -sqrt_2m.im);
    Complex qc2 = complex_add(m, make_complex(p / 2.0, 0.0));

    if (complex_abs(sqrt_2m) > 1e-15)
    {
        qc2 = complex_sub(qc2, complex_div(make_complex(q, 0.0),
                                           complex_mul(make_complex(2.0, 0.0), sqrt_2m)));
    }

    solve_quadratic(qa1, qb2, qc2, quad_roots2);

    // Apply shift
    double shift = B / 4.0;
    roots[0] = make_complex(quad_roots1[0].re - shift, quad_roots1[0].im);
    roots[1] = make_complex(quad_roots1[1].re - shift, quad_roots1[1].im);
    roots[2] = make_complex(quad_roots2[0].re - shift, quad_roots2[0].im);
    roots[3] = make_complex(quad_roots2[1].re - shift, quad_roots2[1].im);

    return 4;
}

// ========== Series Computation ==========

Complex compute_ln_series(Complex z, double epsilon, int *terms_count)
{
    *terms_count = 0;
    Complex sum = make_complex(0.0, 0.0);
    Complex term = z;
    int sign = 1;

    // Taylor series
    for (int n = 1; n <= 5000; n++)
    {
        Complex term_to_add = complex_div(term, make_complex((double)n, 0.0));
        term_to_add = complex_mul(make_complex((double)sign, 0.0), term_to_add);

        if (complex_abs(term_to_add) < epsilon)
        {
            break;
        }

        sum = complex_add(sum, term_to_add);
        (*terms_count)++;

        term = complex_mul(term, z);
        sign = -sign;
    }

    if (*terms_count >= 5000)
    {
        fprintf(stderr, "Warning: compute_ln_series reached max iterations\n");
    }

    return sum;
}

Complex compute_arctan_series(Complex z, double epsilon, int *terms_count)
{
    *terms_count = 0;
    Complex sum = make_complex(0.0, 0.0);
    Complex z_sq = complex_mul(z, z);
    Complex term = z;
    int sign = 1;

    // Taylor series
    for (int n = 0; n <= 5000; n++)
    {
        int denom = 2 * n + 1;
        Complex term_to_add = complex_div(term, make_complex((double)denom, 0.0));
        term_to_add = complex_mul(make_complex((double)sign, 0.0), term_to_add);

        if (complex_abs(term_to_add) < epsilon)
        {
            break;
        }

        sum = complex_add(sum, term_to_add);
        (*terms_count)++;

        term = complex_mul(term, z_sq);
        sign = -sign;
    }

    if (*terms_count >= 5000)
    {
        fprintf(stderr, "Warning: compute_arctan_series reached max iterations\n");
    }

    return sum;
}

// ========== All Roots Helpers ==========

int complex_sqrt_all(Complex c, Complex roots[2])
{
    Complex root1 = complex_sqrt(c);
    roots[0] = root1;
    roots[1] = make_complex(-root1.re, -root1.im);
    return 2;
}

int complex_cbrt_all(Complex c, Complex roots[3])
{
    double r = complex_abs(c);
    double theta = complex_arg(c);
    double cbrt_r = cbrt(r);

    // Rotate roots
    for (int k = 0; k < 3; k++)
    {
        double angle = (theta + 2.0 * PI * k) / 3.0;
        roots[k].re = cbrt_r * cos(angle);
        roots[k].im = cbrt_r * sin(angle);
    }

    return 3;
}