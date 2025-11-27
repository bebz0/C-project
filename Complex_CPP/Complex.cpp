/*
 * Task: Complex Numbers (Task 15)
 * Group: Comp-math
 * Student: Kudermin Roman
 * File: Complex.cpp
 * Description: C++ implementation of the task using the std::complex class.
 * Demonstrates object-oriented approach, usage of std::array for fixed-size
 * returns, and C++ stream I/O for complex number manipulation.
 */

#include <iostream>
#include <complex>
#include <array>
#include <cmath>
#include <iomanip>

using namespace std;

const double PI = 3.14159265358979323846;

// ========== Input/Output Functions ==========

void print_complex(const complex<double> &z)
{
    double re = z.real();
    double im = z.imag();

    // Check zero
    if (abs(im) < 1e-9)
    {
        cout << fixed << setprecision(6) << re;
    }
    else if (abs(re) < 1e-9)
    {
        cout << fixed << setprecision(6) << im << "i";
    }
    else if (im > 0)
    {
        cout << fixed << setprecision(6) << re << " + " << im << "i";
    }
    else
    {
        cout << fixed << setprecision(6) << re << " - " << -im << "i";
    }
}

complex<double> read_complex()
{
    cout << "Enter complex number (format: real imag): ";
    double re, im;
    cin >> re >> im;
    return complex<double>(re, im);
}

// ========== Polynomial Evaluation ==========

complex<double> eval_polynomial(const complex<double> coeffs[], int degree, const complex<double> &z)
{
    // Horner's method
    complex<double> result = coeffs[degree];
    for (int i = degree - 1; i >= 0; i--)
    {
        result = result * z + coeffs[i];
    }
    return result;
}

// ========== Quadratic Equation Solver ==========

array<complex<double>, 2> solve_quadratic(const complex<double> &a,
                                          const complex<double> &b,
                                          const complex<double> &c)
{
    // Calc discriminant
    complex<double> discriminant = b * b - 4.0 * a * c;
    complex<double> sqrt_disc = sqrt(discriminant);

    // Find roots
    complex<double> root1 = (-b + sqrt_disc) / (2.0 * a);
    complex<double> root2 = (-b - sqrt_disc) / (2.0 * a);

    return {root1, root2};
}

// ========== Cubic Equation Solver (Cardano) ==========

array<complex<double>, 3> solve_cubic_cardano(const complex<double> &a,
                                              const complex<double> &b,
                                              const complex<double> &c,
                                              const complex<double> &d)
{
    // Normalize
    complex<double> p = b / a;
    complex<double> q = c / a;
    complex<double> r = d / a;

    // Depressed coefficients
    complex<double> p_sq = p * p;
    complex<double> pp = q - p_sq / 3.0;

    complex<double> p_cube = p_sq * p;
    complex<double> qq = (2.0 * p_cube / 27.0) - (p * q / 3.0) + r;

    // Discriminant
    complex<double> discriminant = (qq * qq / 4.0) + (pp * pp * pp / 27.0);
    complex<double> sqrt_disc = sqrt(discriminant);

    complex<double> A_cube = -qq / 2.0 - sqrt_disc;
    complex<double> B_cube = -qq / 2.0 + sqrt_disc;

    complex<double> A = pow(A_cube, 1.0 / 3.0);
    complex<double> B = pow(B_cube, 1.0 / 3.0);

    // Roots of unity
    complex<double> omega(-0.5, sqrt(3.0) / 2.0);
    complex<double> omega2 = omega * omega;

    array<complex<double>, 3> roots;
    array<complex<double>, 3> omega_powers = {1.0, omega, omega2};

    // Calculate roots
    for (int k = 0; k < 3; k++)
    {
        complex<double> t = omega_powers[k] * A + omega_powers[(3 - k) % 3] * B;
        roots[k] = t - p / 3.0;
    }

    return roots;
}

// ========== Quartic Equation Solver (Ferrari) ==========

array<complex<double>, 4> solve_quartic_ferrari(double a, double b, double c, double d, double e)
{
    // Normalize
    double B = b / a;
    double C = c / a;
    double D = d / a;
    double E = e / a;

    // Depressed coefficients
    double p = C - 3.0 * B * B / 8.0;
    double q = D - B * C / 2.0 + B * B * B / 8.0;
    double r = E - B * D / 4.0 + B * B * C / 16.0 - 3.0 * B * B * B * B / 256.0;

    // Auxiliary cubic
    complex<double> ca(1.0, 0.0);
    complex<double> cb(p, 0.0);
    complex<double> cc(p * p / 4.0 - r, 0.0);
    complex<double> cd(-q * q / 8.0, 0.0);

    auto cubic_roots = solve_cubic_cardano(ca, cb, cc, cd);
    complex<double> m = cubic_roots[0];

    complex<double> sqrt_2m = sqrt(2.0 * m);

    // Solve quadratics
    complex<double> qa1(1.0, 0.0);
    complex<double> qb1 = sqrt_2m;
    complex<double> qc1 = m + complex<double>(p / 2.0, 0.0);

    if (abs(sqrt_2m) > 1e-10)
        qc1 += complex<double>(q, 0.0) / (2.0 * sqrt_2m);

    auto quad1 = solve_quadratic(qa1, qb1, qc1);

    complex<double> qb2 = -sqrt_2m;
    complex<double> qc2 = m + complex<double>(p / 2.0, 0.0);

    if (abs(sqrt_2m) > 1e-10)
        qc2 -= complex<double>(q, 0.0) / (2.0 * sqrt_2m);

    auto quad2 = solve_quadratic(qa1, qb2, qc2);

    // Apply shift and return
    double shift = B / 4.0;
    return {
        quad1[0] - shift,
        quad1[1] - shift,
        quad2[0] - shift,
        quad2[1] - shift};
}

// ========== Series Computation ==========

complex<double> compute_ln_series(const complex<double> &z, double epsilon, int &terms_count)
{
    complex<double> sum(0.0, 0.0);
    complex<double> term = z;
    int sign = 1;
    terms_count = 0;

    // Taylor series
    for (int n = 1; n <= 5000; n++)
    {
        complex<double> term_to_add = term / (double)n * (double)sign;

        if (abs(term_to_add) < epsilon)
            break;

        sum += term_to_add;
        terms_count++;

        term *= z;
        sign = -sign;
    }

    return sum;
}

complex<double> compute_arctan_series(const complex<double> &z, double epsilon, int &terms_count)
{
    complex<double> sum(0.0, 0.0);
    complex<double> z_sq = z * z;
    complex<double> term = z;
    int sign = 1;
    terms_count = 0;

    // Taylor series
    for (int n = 0; n <= 5000; n++)
    {
        int denom = 2 * n + 1;
        complex<double> term_to_add = term / (double)denom * (double)sign;

        if (abs(term_to_add) < epsilon)
            break;

        sum += term_to_add;
        terms_count++;

        term *= z_sq;
        sign = -sign;
    }

    return sum;
}

// ========== Test Functions ==========

void test_basic_operations()
{
    cout << "\n=== Test 1: Basic Operations (C++ std::complex) ===\n";

    // Init vars
    complex<double> c1(3, 4);
    complex<double> c2(1, -2);

    cout << "c1 = ";
    print_complex(c1);
    cout << "\n";
    cout << "c2 = ";
    print_complex(c2);
    cout << "\n";

    // Arithmetic ops
    cout << "c1 + c2 = ";
    print_complex(c1 + c2);
    cout << "\n";
    cout << "c1 - c2 = ";
    print_complex(c1 - c2);
    cout << "\n";
    cout << "c1 * c2 = ";
    print_complex(c1 * c2);
    cout << "\n";
    cout << "c1 / c2 = ";
    print_complex(c1 / c2);
    cout << "\n";
    cout << "conj(c1) = ";
    print_complex(conj(c1));
    cout << "\n";
}

void test_properties()
{
    cout << "\n=== Test 2: Modulus and Argument ===\n";

    complex<double> c(3, 4);

    cout << "c = ";
    print_complex(c);
    cout << "\n";
    cout << "Modulus |c| = " << abs(c) << "\n";
    cout << "Argument arg(c) = " << arg(c) << " rad ("
         << arg(c) * 180.0 / PI << " degrees)\n";
}

void test_polynomial()
{
    cout << "\n=== Test 3: Polynomial Evaluation ===\n";

    // Setup poly using array instead of vector
    complex<double> coeffs[] = {
        complex<double>(1, 0),
        complex<double>(2, 1),
        complex<double>(1, -1)};

    complex<double> z(1, 1);

    cout << "P(z) = 1 + (2+i)z + (1-i)z^2\n";
    cout << "z = ";
    print_complex(z);
    cout << "\n";
    // Pass array and degree (size - 1)
    cout << "P(z) = ";
    print_complex(eval_polynomial(coeffs, 2, z));
    cout << "\n";
}

void test_quadratic_solver()
{
    cout << "\n=== Test 4: Quadratic Equation Solver ===\n";

    // Setup equation
    complex<double> a(1, 1);
    complex<double> b(2, -1);
    complex<double> c(1, 2);

    cout << "Equation: (1+i)z^2 + (2-i)z + (1+2i) = 0\n";

    auto roots = solve_quadratic(a, b, c);

    cout << "Number of roots: " << roots.size() << "\n";
    for (size_t i = 0; i < roots.size(); i++)
    {
        cout << "Root " << i + 1 << ": ";
        print_complex(roots[i]);
        cout << "\n";
    }
}

void test_series()
{
    cout << "\n=== Test 5: Series Computation ===\n";

    complex<double> z(0.5, 0.3);
    double epsilon = 1e-6;
    int terms;

    cout << "z = ";
    print_complex(z);
    cout << "\n";
    cout << "epsilon = " << scientific << epsilon << fixed << "\n";

    // Logarithm series
    auto ln_result = compute_ln_series(z, epsilon, terms);
    cout << "\nln(1+z) series:\n";
    cout << "Result: ";
    print_complex(ln_result);
    cout << " (" << terms << " terms)\n";

    cout << "Standard log(1+z): ";
    print_complex(log(1.0 + z));
    cout << "\n";

    // Arctan series
    auto atan_result = compute_arctan_series(z, epsilon, terms);
    cout << "\narctan(z) series:\n";
    cout << "Result: ";
    print_complex(atan_result);
    cout << " (" << terms << " terms)\n";

    cout << "Standard atan(z): ";
    print_complex(atan(z));
    cout << "\n";
}

void test_cubic_solver()
{
    cout << "\n=== Test 6: Cubic Equation Solver (Cardano) ===\n";

    // Setup cubic
    complex<double> a(1, 0);
    complex<double> b(-1, -1);
    complex<double> c(2, 0);
    complex<double> d(-1, 1);

    cout << "Equation: z^3 - (1+i)z^2 + 2z - (1-i) = 0\n";

    auto roots = solve_cubic_cardano(a, b, c, d);

    cout << "Number of roots: " << roots.size() << "\n";
    for (size_t i = 0; i < roots.size(); i++)
    {
        cout << "Root " << i + 1 << ": ";
        print_complex(roots[i]);
        cout << "\n";

        // Verify
        complex<double> z = roots[i];
        complex<double> result = a * z * z * z + b * z * z + c * z + d;
        cout << "  Verification: |P(z)| = " << scientific
             << abs(result) << fixed << "\n";
    }
}

void test_quartic_solver()
{
    cout << "\n=== Test 7: Quartic Equation Solver (Ferrari) ===\n";

    double a = 1.0, b = 0.0, c = -5.0, d = 0.0, e = 4.0;

    cout << "Equation: x^4 - 5x^2 + 4 = 0\n";

    auto roots = solve_quartic_ferrari(a, b, c, d, e);

    cout << "Number of roots: " << roots.size() << "\n";
    for (size_t i = 0; i < roots.size(); i++)
    {
        cout << "Root " << i + 1 << ": ";
        print_complex(roots[i]);
        cout << "\n";
    }
}

void test_roots_and_power()
{
    cout << "\n=== Test 8: Roots and Powers ===\n";

    complex<double> c1(1, 1);

    // Powers
    cout << "(1+i)^0 = ";
    print_complex(pow(c1, 0.0));
    cout << "\n";
    cout << "(1+i)^2 = ";
    print_complex(pow(c1, 2.0));
    cout << "\n";
    cout << "(1+i)^-1 = ";
    print_complex(pow(c1, -1.0));
    cout << "\n";

    // Roots
    complex<double> c_neg1(-1, 0);
    cout << "sqrt(-1) = ";
    print_complex(sqrt(c_neg1));
    cout << "\n";

    complex<double> c_i(0, 1);
    cout << "sqrt(i) = ";
    print_complex(sqrt(c_i));
    cout << "\n";

    complex<double> c_neg8(-8, 0);
    cout << "cbrt(-8) = ";
    print_complex(pow(c_neg8, 1.0 / 3.0));
    cout << "\n";
}

void test_additional_functions()
{
    cout << "\n=== Test 9: Additional Standard Functions ===\n";

    complex<double> z(1, 1);

    cout << "z = ";
    print_complex(z);
    cout << "\n\n";

    // Trig functions
    cout << "exp(z) = ";
    print_complex(exp(z));
    cout << "\n";
    cout << "log(z) = ";
    print_complex(log(z));
    cout << "\n";
    cout << "sin(z) = ";
    print_complex(sin(z));
    cout << "\n";
    cout << "cos(z) = ";
    print_complex(cos(z));
    cout << "\n";
    cout << "tan(z) = ";
    print_complex(tan(z));
    cout << "\n";
    cout << "sinh(z) = ";
    print_complex(sinh(z));
    cout << "\n";
    cout << "cosh(z) = ";
    print_complex(cosh(z));
    cout << "\n";
    cout << "tanh(z) = ";
    print_complex(tanh(z));
    cout << "\n";
}

// ========== Main ==========

int main()
{
    // Title
    cout << "===============================================================================\n";
    cout << "  Complex Numbers using C++ Standard Library (std::complex)\n";
    cout << "===============================================================================\n";

    // Run tests
    test_basic_operations();
    test_properties();
    test_polynomial();
    test_quadratic_solver();
    test_series();
    test_cubic_solver();
    test_quartic_solver();
    test_roots_and_power();
    test_additional_functions();

    // Summary
    cout << "\n===============================================================================\n";
    cout << "  All tests completed!\n";
    cout << "===============================================================================\n";

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();

    return 0;
}