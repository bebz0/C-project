/*
 * Task: Complex Numbers (Task 15)
 * Group: Comp-math
 * Student: Kudermin Roman
 * File: Complex.h
 * Description: Header file defining the custom 'Complex' structure and function
 * prototypes. Includes declarations for arithmetic operations, polar form
 * conversions, polynomial evaluation, series expansions (ln, arctan),
 * and algebraic equation solvers (Quadratic, Cardano, Ferrari).
 */

#ifndef COMPLEX_H
#define COMPLEX_H

#include <stdio.h>
#include <math.h>

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef PI
#define PI 3.14159265358979323846
#endif

    // Complex number structure
    typedef struct
    {
        double re; // Real part
        double im; // Imaginary part
    } Complex;

    // ========== Input/Output Functions ==========

    /**
     * Read complex number from console
     * Format: "a+bi" or "a-bi"
     */
    Complex read_complex(void);

    /**
     * Read complex number from file
     */
    Complex read_complex_file(FILE *fp);

    /**
     * Print complex number to console
     */
    void print_complex(Complex c);

    /**
     * Print complex number to file
     */
    void print_complex_file(FILE *fp, Complex c);

    // ========== Basic Operations ==========

    /**
     * Addition: c1 + c2
     */
    Complex complex_add(Complex c1, Complex c2);

    /**
     * Subtraction: c1 - c2
     */
    Complex complex_sub(Complex c1, Complex c2);

    /**
     * Multiplication: c1 * c2
     */
    Complex complex_mul(Complex c1, Complex c2);

    /**
     * Division: c1 / c2
     */
    Complex complex_div(Complex c1, Complex c2);

    /**
     * Complex conjugate
     */
    Complex complex_conj(Complex c);

    /**
     * Power: c^n
     */
    Complex complex_pow(Complex c, int n);

    // ========== Properties ==========

    /**
     * Calculate modulus (absolute value) of complex number
     * |z| = sqrt(re^2 + im^2)
     */
    double complex_abs(Complex c);

    /**
     * Calculate argument (angle) of complex number
     * arg(z) = atan2(im, re)
     */
    double complex_arg(Complex c);

    // ========== Polynomial Evaluation ==========

    /**
     * Evaluate polynomial with complex coefficients at complex point
     * P(z) = a0 + a1*z + a2*z^2 + ... + an*z^n
     * coeffs[0] = a0, coeffs[1] = a1, etc.
     */
    Complex eval_polynomial(Complex *coeffs, int degree, Complex z);

    // ========== Quadratic Equation Solver ==========

    /**
     * Solve quadratic equation: a*z^2 + b*z + c = 0
     * Returns number of roots (0, 1, or 2)
     * Roots stored in roots array
     */
    int solve_quadratic(Complex a, Complex b, Complex c, Complex roots[2]);

    // ========== Series Computation ==========

    /**
     * Compute ln(1+z) series: sum of (-1)^n * z^n / n for |z| < 1
     * Sums terms while |term| >= epsilon
     */
    Complex compute_ln_series(Complex z, double epsilon, int *terms_count);

    /**
     * Compute arctan(z) series: sum of (-1)^n * z^(2n+1) / (2n+1)
     * Sums terms while |term| >= epsilon
     */
    Complex compute_arctan_series(Complex z, double epsilon, int *terms_count);

    // ========== Cubic Equation Solver (Cardano's Formula) ==========

    /**
     * Solve cubic equation: a*z^3 + b*z^2 + c*z + d = 0
     * Returns number of roots (always 3 for complex)
     */
    int solve_cubic_cardano(Complex a, Complex b, Complex c, Complex d,
                            Complex roots[3]);

    // ========== Quartic Equation Solver (Ferrari's Formula) ==========

    /**
     * Solve quartic equation: a*x^4 + b*x^3 + c*x^2 + d*x + e = 0
     * Note: Uses real coefficients but finds complex roots
     * Returns number of roots (always 4 for complex)
     */
    int solve_quartic_ferrari(double a, double b, double c, double d, double e,
                              Complex roots[4]);

    // ========== Helper Functions ==========

    /**
     * Create complex number from real and imaginary parts
     */
    Complex make_complex(double re, double im);

    /**
     * Complex square root (principal value)
     */
    Complex complex_sqrt(Complex c);

    /**
     * Complex cube root (principal value)
     */
    Complex complex_cbrt(Complex c);

    /**
     * Get all square roots (2 roots)
     */
    int complex_sqrt_all(Complex c, Complex roots[2]);

    /**
     * Get all cube roots (3 roots)
     */
    int complex_cbrt_all(Complex c, Complex roots[3]);

    /**
     * Check if two complex numbers are approximately equal
     */
    int complex_equal(Complex c1, Complex c2, double tolerance);

#ifdef __cplusplus
}
#endif

#endif // COMPLEX_H