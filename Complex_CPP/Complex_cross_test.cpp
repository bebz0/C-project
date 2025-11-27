/*
 * Task: Complex Numbers (Task 15)
 * Group: Comp-math
 * Student: Kudermin Roman
 * File: Complex_cross_test.cpp
 * Description: Detailed Cross-test. Prints values and diffs.
 */

#include <iostream>
#include <complex>
#include <cmath>
#include <iomanip>
#include <functional>
#include <vector>
#include <string>

extern "C"
{
#include "../Complex_C/Complex.h"
}

using namespace std;

// Conversion for convenience
complex<double> to_cpp(Complex c)
{
    return complex<double>(c.re, c.im);
}

// Formatted output of test header
void print_header(const string &title)
{
    cout << "\n------------------------------------------------------------\n";
    cout << "  " << title << "\n";
    cout << "------------------------------------------------------------\n";
}

// Universal comparison and output function
void compare_and_print(const string &label, Complex c_val, complex<double> cpp_val)
{
    double diff_re = abs(c_val.re - cpp_val.real());
    double diff_im = abs(c_val.im - cpp_val.imag());
    double max_diff = max(diff_re, diff_im);

    bool ok = max_diff < 1e-6; // Accuracy threshold (tolerance)

    cout << left << setw(20) << label << " | ";

    // Output values
    cout << "C: " << fixed << setprecision(5) << "(" << c_val.re << ", " << c_val.im << ") ";
    cout << "vs ";
    cout << "C++: " << fixed << setprecision(5) << "(" << cpp_val.real() << ", " << cpp_val.imag() << ")";

    // Output difference
    cout << "\n"
         << string(22, ' ') << "| Diff: " << scientific << setprecision(2) << max_diff;

    if (ok)
        cout << " -> [OK]" << endl;
    else
        cout << " -> [FAIL]" << endl;
}

// Comparison for real numbers (abs, arg)
void compare_dbl(const string &label, double c_val, double cpp_val)
{
    double diff = abs(c_val - cpp_val);
    bool ok = diff < 1e-6;

    cout << left << setw(20) << label << " | ";
    cout << "C: " << fixed << setprecision(5) << c_val << " vs C++: " << cpp_val;
    cout << "\n"
         << string(22, ' ') << "| Diff: " << scientific << setprecision(2) << diff;

    if (ok)
        cout << " -> [OK]" << endl;
    else
        cout << " -> [FAIL]" << endl;
}

// ================== TEST FUNCTIONS ==================

void test_arithmetic()
{
    print_header("1. BASIC ARITHMETIC");
    Complex c1 = make_complex(3.0, 4.0);
    Complex c2 = make_complex(1.0, -2.0);
    complex<double> cpp1 = to_cpp(c1);
    complex<double> cpp2 = to_cpp(c2);

    compare_and_print("Addition", complex_add(c1, c2), cpp1 + cpp2);
    compare_and_print("Subtraction", complex_sub(c1, c2), cpp1 - cpp2);
    compare_and_print("Multiplication", complex_mul(c1, c2), cpp1 * cpp2);
    compare_and_print("Division", complex_div(c1, c2), cpp1 / cpp2);
}

void test_properties()
{
    print_header("2. PROPERTIES");
    Complex c = make_complex(3.0, 4.0);
    complex<double> cpp = to_cpp(c);

    compare_and_print("Conjugate", complex_conj(c), conj(cpp));
    compare_dbl("Modulus (abs)", complex_abs(c), abs(cpp));
    compare_dbl("Argument (arg)", complex_arg(c), arg(cpp));
}

void test_power_roots()
{
    print_header("3. POWER & ROOTS");
    Complex c = make_complex(1.0, 1.0); // 1+i
    complex<double> cpp = to_cpp(c);

    compare_and_print("Pow (1+i)^3", complex_pow(c, 3), pow(cpp, 3));
    compare_and_print("Sqrt (Principal)", complex_sqrt(c), sqrt(cpp));

    // Check cubic root (compare with pow(z, 1/3))
    compare_and_print("Cbrt (Principal)", complex_cbrt(c), pow(cpp, 1.0 / 3.0));
}

void test_polynomial()
{
    print_header("4. POLYNOMIAL EVALUATION");
    // P(z) = z^2 + 2z + (1-i)
    Complex coeffs[] = {
        make_complex(1, -1), // a0
        make_complex(2, 0),  // a1
        make_complex(1, 0)   // a2
    };
    Complex z = make_complex(0.5, 0.5);

    Complex res = eval_polynomial(coeffs, 2, z);

    // Manual calculation in C++
    complex<double> z_cpp = to_cpp(z);
    complex<double> res_cpp = 1.0 * z_cpp * z_cpp + 2.0 * z_cpp + complex<double>(1, -1);

    compare_and_print("P(0.5+0.5i)", res, res_cpp);
}

void test_series()
{
    print_header("5. SERIES (Taylor vs Complex)");
    Complex z = make_complex(0.3, 0.4); // |z| = 0.5
    complex<double> z_cpp = to_cpp(z);
    double eps = 1e-7;
    int terms;

    Complex ln_res = compute_ln_series(z, eps, &terms);
    compare_and_print("ln(1+z)", ln_res, log(1.0 + z_cpp));
    cout << "                       (Terms used: " << terms << ")" << endl;

    Complex atan_res = compute_arctan_series(z, eps, &terms);
    compare_and_print("arctan(z)", atan_res, atan(z_cpp));
    cout << "                       (Terms used: " << terms << ")" << endl;
}

// Helper function to verify equation roots
void check_roots_residue(const string &eq_name, Complex *roots, int count,
                         function<complex<double>(complex<double>)> equation_cpp)
{
    cout << eq_name << ":" << endl;
    for (int i = 0; i < count; i++)
    {
        complex<double> z = to_cpp(roots[i]);
        complex<double> residue = equation_cpp(z); // Substitute root back into the equation

        cout << "  Root " << i + 1 << ": "
             << fixed << setprecision(4) << z.real() << (z.imag() >= 0 ? "+" : "") << z.imag() << "i";

        // Residue should be 0
        double error = abs(residue);
        cout << " | Error (P(root)): " << scientific << setprecision(2) << error;

        if (error < 1e-6)
            cout << " -> [OK]" << endl;
        else
            cout << " -> [FAIL]" << endl;
    }
}

void test_solvers()
{
    print_header("6. EQUATION SOLVERS");

    // 1. Quadratic: z^2 - (3+i)z + (2+i) = 0
    Complex a = make_complex(1, 0);
    Complex b = make_complex(-3, -1);
    Complex c = make_complex(2, 1);
    Complex q_roots[2];
    solve_quadratic(a, b, c, q_roots);

    check_roots_residue("Quadratic (z^2 - (3+i)z + (2+i) = 0)", q_roots, 2,
                        [&](complex<double> z)
                        {
                            complex<double> A = to_cpp(a), B = to_cpp(b), C = to_cpp(c);
                            return A * z * z + B * z + C;
                        });

    cout << endl;

    // 2. Cubic: z^3 - 1 = 0
    Complex ca = make_complex(1, 0), cb = make_complex(0, 0);
    Complex cc = make_complex(0, 0), cd = make_complex(-1, 0);
    Complex c_roots[3];
    solve_cubic_cardano(ca, cb, cc, cd, c_roots);

    check_roots_residue("Cubic (z^3 - 1 = 0)", c_roots, 3,
                        [](complex<double> z)
                        { return pow(z, 3) - 1.0; });

    cout << endl;

    // 3. Quartic: x^4 - 5x^2 + 4 = 0
    double qa = 1, qb = 0, qc = -5, qd = 0, qe = 4;
    Complex f_roots[4];
    solve_quartic_ferrari(qa, qb, qc, qd, qe, f_roots);

    check_roots_residue("Quartic (x^4 - 5x^2 + 4 = 0)", f_roots, 4,
                        [&](complex<double> z)
                        {
                            return qa * pow(z, 4) + qb * pow(z, 3) + qc * pow(z, 2) + qd * z + qe;
                        });
}

// ================== MAIN ==================

int main()
{
    cout << "\n============================================================";
    cout << "\n   DETAILED CROSS-TEST: Custom C Implementation vs C++ Complex";
    cout << "\n============================================================";

    test_arithmetic();
    test_properties();
    test_power_roots();
    test_polynomial();
    test_series();
    test_solvers();

    cout << "\n============================================================";
    cout << "\nTest suite finished. Press Enter to exit...";
    cin.get();
    return 0;
}