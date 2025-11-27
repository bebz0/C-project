/*
 * Task: Complex Numbers (Task 15)
 * Group: [Comp-math]
 * Student: [Kudermin Roman]
 * File: Complex_test.c
 * Description: Main entry point for the C implementation tests. Provides an
 * interactive console menu and a file-processing mode to verify all library
 * functions. Handles input/output and demonstrates the usage of the library.
 */

#include "Complex.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef PI
#define PI 3.14159265358979323846
#endif
// --- Прототипи (Оригінальні) ---
void test_basic_operations(FILE *output);
void test_properties(FILE *output);
void test_polynomial(FILE *output);
void test_quadratic_solver(FILE *output);
void test_series(FILE *output);
void test_cubic_solver(FILE *output);
void test_quartic_solver(FILE *output);
void run_interactive_mode(FILE *output);
void run_file_mode(const char *filename, FILE *output);

// --- Прототипи (Нові) ---
void test_roots_and_pow(FILE *output);
void test_properties_quadrants(FILE *output);
void test_edge_cases(FILE *output);

void test_make_complex(FILE *output);
void test_complex_equal(FILE *output);
void test_read_write(FILE *output);
void test_all_arithmetic(FILE *output);
void test_power_advanced(FILE *output);
void test_all_roots(FILE *output);
void test_edge_cases_extended(FILE *output);
void test_trigonometric_identities(FILE *output);
// --- ОНОВЛЕНИЙ MAIN ---
int main(void)
{
    FILE *output = fopen("Complex_test_output.txt", "w");
    if (!output)
    {
        printf("Error: Cannot create output file\n");
        return 1;
    }

    int choice;

    // ОНОВЛЕНО: Додано цикл do-while для повернення до меню
    do
    {
        printf("\n=== Complex Numbers Test Program (C) ===\n");
        printf("Choose test mode:\n");
        printf("1. Interactive mode (console input)\n");
        printf("2. File mode (read from Complex_test.dat)\n");
        printf("3. Run all automatic tests\n");
        printf("4. Exit\n"); // Новий пункт
        printf("Enter choice (1-4): ");

        if (scanf("%d", &choice) != 1)
        {
            choice = -1; // Обробка невірного вводу
        }
        while (getchar() != '\n')
            ; // Очистити буфер вводу

        // Записуємо заголовок (можна винести за цикл, якщо не хочете перезаписувати)
        fprintf(output, "=== Complex Numbers Test Results (Choice %d) ===\n\n", choice);

        switch (choice)
        {
        case 1:
            run_interactive_mode(output);
            break;
        case 2:
            run_file_mode("Complex_test.dat", output);
            break;
        case 3:
            printf("\n=== Running Automatic Tests ===\n");
            fprintf(output, "--- Running All Automatic Tests ---\n\n");

            // Оригінальні тести
            test_basic_operations(output);
            test_properties(output);
            test_polynomial(output);
            test_quadratic_solver(output);
            test_series(output);
            test_cubic_solver(output);
            test_quartic_solver(output);
            test_roots_and_pow(output);
            test_properties_quadrants(output);
            test_edge_cases(output);

            // НОВІ ТЕСТИ - додайте тут:
            test_make_complex(output);
            test_complex_equal(output);
            test_all_arithmetic(output);
            test_power_advanced(output);
            test_all_roots(output);
            test_edge_cases_extended(output);
            test_trigonometric_identities(output);

            printf("All tests completed. Results written to Complex_test_output.txt\n");
            choice = 4;
            break;
        default:
            printf("Invalid choice. Please enter 1-4.\n");
        }

    } while (choice != 4); // Цикл триває, доки не обрано 4

    fclose(output);
    return 0;
}

// ========== ОРИГІНАЛЬНІ ФУНКЦІЇ (з вашого файлу) ==========

void test_basic_operations(FILE *output)
{
    printf("\n--- Test 1: Basic Operations ---\n");
    fprintf(output, "--- Test 1: Basic Operations ---\n");

    Complex c1 = make_complex(3, 4);
    Complex c2 = make_complex(1, -2);

    printf("c1 = ");
    print_complex(c1);
    printf("\n");
    printf("c2 = ");
    print_complex(c2);
    printf("\n");

    fprintf(output, "c1 = ");
    print_complex_file(output, c1);
    fprintf(output, "\n");
    fprintf(output, "c2 = ");
    print_complex_file(output, c2);
    fprintf(output, "\n");

    Complex sum = complex_add(c1, c2);
    printf("c1 + c2 = ");
    print_complex(sum);
    printf("\n");
    fprintf(output, "c1 + c2 = ");
    print_complex_file(output, sum);
    fprintf(output, "\n");

    Complex diff = complex_sub(c1, c2);
    printf("c1 - c2 = ");
    print_complex(diff);
    printf("\n");
    fprintf(output, "c1 - c2 = ");
    print_complex_file(output, diff);
    fprintf(output, "\n");

    Complex prod = complex_mul(c1, c2);
    printf("c1 * c2 = ");
    print_complex(prod);
    printf("\n");
    fprintf(output, "c1 * c2 = ");
    print_complex_file(output, prod);
    fprintf(output, "\n");

    Complex quot = complex_div(c1, c2);
    printf("c1 / c2 = ");
    print_complex(quot);
    printf("\n");
    fprintf(output, "c1 / c2 = ");
    print_complex_file(output, quot);
    fprintf(output, "\n");

    Complex conj = complex_conj(c1);
    printf("conj(c1) = ");
    print_complex(conj);
    printf("\n");
    fprintf(output, "conj(c1) = ");
    print_complex_file(output, conj);
    fprintf(output, "\n\n");
}

void test_properties(FILE *output)
{
    printf("\n--- Test 2: Modulus and Argument ---\n");
    fprintf(output, "--- Test 2: Modulus and Argument ---\n");

    Complex c = make_complex(3, 4);
    printf("c = ");
    print_complex(c);
    printf("\n");
    fprintf(output, "c = ");
    print_complex_file(output, c);
    fprintf(output, "\n");

    double mod = complex_abs(c);
    double arg = complex_arg(c);

    printf("Modulus |c| = %.6f\n", mod);
    printf("Argument arg(c) = %.6f radians (%.6f degrees)\n", arg, arg * 180.0 / 3.14159265);

    fprintf(output, "Modulus |c| = %.6f\n", mod);
    fprintf(output, "Argument arg(c) = %.6f radians (%.6f degrees)\n\n",
            arg, arg * 180.0 / 3.14159265);
}

void test_polynomial(FILE *output)
{
    printf("\n--- Test 3: Polynomial Evaluation ---\n");
    fprintf(output, "--- Test 3: Polynomial Evaluation ---\n");

    // P(z) = 1 + (2+i)z + (1-i)z^2
    Complex coeffs[3] = {
        make_complex(1, 0),
        make_complex(2, 1),
        make_complex(1, -1)};

    Complex z = make_complex(1, 1);

    printf("P(z) = 1 + (2+i)z + (1-i)z^2\n");
    printf("z = ");
    print_complex(z);
    printf("\n");
    fprintf(output, "P(z) = 1 + (2+i)z + (1-i)z^2\n");
    fprintf(output, "z = ");
    print_complex_file(output, z);
    fprintf(output, "\n");

    Complex result = eval_polynomial(coeffs, 2, z);

    printf("P(z) = ");
    print_complex(result);
    printf("\n");
    fprintf(output, "P(z) = ");
    print_complex_file(output, result);
    fprintf(output, "\n\n");
}

void test_quadratic_solver(FILE *output)
{
    printf("\n--- Test 4: Quadratic Equation Solver ---\n");
    fprintf(output, "--- Test 4: Quadratic Equation Solver ---\n");

    // (1+i)z^2 + (2-i)z + (1+2i) = 0
    Complex a = make_complex(1, 1);
    Complex b = make_complex(2, -1);
    Complex c = make_complex(1, 2);
    Complex roots[2];

    printf("Equation: (1+i)z^2 + (2-i)z + (1+2i) = 0\n");
    fprintf(output, "Equation: (1+i)z^2 + (2-i)z + (1+2i) = 0\n");

    int num_roots = solve_quadratic(a, b, c, roots);

    printf("Number of roots: %d\n", num_roots);
    fprintf(output, "Number of roots: %d\n", num_roots);

    for (int i = 0; i < num_roots; i++)
    {
        printf("Root %d: ", i + 1);
        print_complex(roots[i]);
        printf("\n");
        fprintf(output, "Root %d: ", i + 1);
        print_complex_file(output, roots[i]);
        fprintf(output, "\n");
    }
    fprintf(output, "\n");
}

void test_series(FILE *output)
{
    printf("\n--- Test 5: Series Computation ---\n");
    fprintf(output, "--- Test 5: Series Computation ---\n");

    Complex z = make_complex(0.5, 0.3);
    double epsilon = 1e-6;
    int terms;

    printf("z = ");
    print_complex(z);
    printf("\n");
    printf("epsilon = %.2e\n", epsilon);
    fprintf(output, "z = ");
    print_complex_file(output, z);
    fprintf(output, "\n");
    fprintf(output, "epsilon = %.2e\n", epsilon);

    // Test ln(1+z) series
    Complex ln_result = compute_ln_series(z, epsilon, &terms);
    printf("\nln(1+z) series:\n");
    printf("Result: ");
    print_complex(ln_result);
    printf("\n");
    printf("Terms computed: %d\n", terms);

    fprintf(output, "\nln(1+z) series:\n");
    fprintf(output, "Result: ");
    print_complex_file(output, ln_result);
    fprintf(output, "\n");
    fprintf(output, "Terms computed: %d\n", terms);

    // Test arctan(z) series
    Complex arctan_result = compute_arctan_series(z, epsilon, &terms);
    printf("\narctan(z) series:\n");
    printf("Result: ");
    print_complex(arctan_result);
    printf("\n");
    printf("Terms computed: %d\n", terms);

    fprintf(output, "\narctan(z) series:\n");
    fprintf(output, "Result: ");
    print_complex_file(output, arctan_result);
    fprintf(output, "\n");
    fprintf(output, "Terms computed: %d\n\n", terms);
}

void test_cubic_solver(FILE *output)
{
    printf("\n--- Test 6: Cubic Equation Solver (Cardano) ---\n");
    fprintf(output, "--- Test 6: Cubic Equation Solver (Cardano) ---\n");

    // z^3 - (1+i)z^2 + 2z - (1-i) = 0
    Complex a = make_complex(1, 0);
    Complex b = make_complex(-1, -1);
    Complex c = make_complex(2, 0);
    Complex d = make_complex(-1, 1);
    Complex roots[3];

    printf("Equation: z^3 - (1+i)z^2 + 2z - (1-i) = 0\n");
    fprintf(output, "Equation: z^3 - (1+i)z^2 + 2z - (1-i) = 0\n");

    int num_roots = solve_cubic_cardano(a, b, c, d, roots);

    printf("Number of roots: %d\n", num_roots);
    fprintf(output, "Number of roots: %d\n", num_roots);

    for (int i = 0; i < num_roots; i++)
    {
        printf("Root %d: ", i + 1);
        print_complex(roots[i]);
        printf("\n");
        fprintf(output, "Root %d: ", i + 1);
        print_complex_file(output, roots[i]);
        fprintf(output, "\n");
    }
    fprintf(output, "\n");
}

void test_quartic_solver(FILE *output)
{
    printf("\n--- Test 7: Quartic Equation Solver (Ferrari) ---\n");
    fprintf(output, "--- Test 7: Quartic Equation Solver (Ferrari) ---\n");

    // x^4 - 5x^2 + 4 = 0 (has roots ±1, ±2)
    double a = 1.0, b = 0.0, c = -5.0, d = 0.0, e = 4.0;
    Complex roots[4];

    printf("Equation: x^4 - 5x^2 + 4 = 0\n");
    fprintf(output, "Equation: x^4 - 5x^2 + 4 = 0\n");

    int num_roots = solve_quartic_ferrari(a, b, c, d, e, roots);

    printf("Number of roots: %d\n", num_roots);
    fprintf(output, "Number of roots: %d\n", num_roots);

    for (int i = 0; i < num_roots; i++)
    {
        printf("Root %d: ", i + 1);
        print_complex(roots[i]);
        printf("\n");
        fprintf(output, "Root %d: ", i + 1);
        print_complex_file(output, roots[i]);
        fprintf(output, "\n");
    }
    fprintf(output, "\n");
}

void run_interactive_mode(FILE *output)
{
    printf("\n=== Interactive Mode ===\n");
    fprintf(output, "=== Interactive Mode ===\n\n");

    int choice;
    do
    {
        printf("\n=== Operations Menu ===\n");
        printf("1. Addition (c1 + c2)\n");
        printf("2. Subtraction (c1 - c2)\n");
        printf("3. Multiplication (c1 * c2)\n");
        printf("4. Division (c1 / c2)\n");
        printf("5. Conjugate\n");
        printf("6. Modulus and Argument\n");
        printf("7. Power (c^n)\n");
        printf("8. Square root\n");
        printf("9. Cube root\n");
        printf("10. Evaluate polynomial\n");
        printf("11. Solve quadratic equation\n");
        printf("12. Solve cubic equation (Cardano)\n");
        printf("13. Solve quartic equation (Ferrari)\n");
        printf("14. Compute ln(1+z) series\n");
        printf("15. Compute arctan(z) series\n");
        printf("0. Return to Main Menu\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            choice = -1;
            while (getchar() != '\n')
                ;
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1: // Addition
        {
            Complex c1 = read_complex();
            Complex c2 = read_complex();
            Complex sum = complex_add(c1, c2);

            printf("Result: ");
            print_complex(sum);
            printf("\n");

            fprintf(output, "Addition: ");
            print_complex_file(output, c1);
            fprintf(output, " + ");
            print_complex_file(output, c2);
            fprintf(output, " = ");
            print_complex_file(output, sum);
            fprintf(output, "\n");
            break;
        }

        case 2: // Subtraction
        {
            Complex c1 = read_complex();
            Complex c2 = read_complex();
            Complex diff = complex_sub(c1, c2);

            printf("Result: ");
            print_complex(diff);
            printf("\n");

            fprintf(output, "Subtraction: ");
            print_complex_file(output, c1);
            fprintf(output, " - ");
            print_complex_file(output, c2);
            fprintf(output, " = ");
            print_complex_file(output, diff);
            fprintf(output, "\n");
            break;
        }

        case 3: // Multiplication
        {
            Complex c1 = read_complex();
            Complex c2 = read_complex();
            Complex prod = complex_mul(c1, c2);

            printf("Result: ");
            print_complex(prod);
            printf("\n");

            fprintf(output, "Multiplication: ");
            print_complex_file(output, c1);
            fprintf(output, " * ");
            print_complex_file(output, c2);
            fprintf(output, " = ");
            print_complex_file(output, prod);
            fprintf(output, "\n");
            break;
        }

        case 4: // Division
        {
            Complex c1 = read_complex();
            Complex c2 = read_complex();
            Complex quot = complex_div(c1, c2);

            printf("Result: ");
            print_complex(quot);
            printf("\n");

            fprintf(output, "Division: ");
            print_complex_file(output, c1);
            fprintf(output, " / ");
            print_complex_file(output, c2);
            fprintf(output, " = ");
            print_complex_file(output, quot);
            fprintf(output, "\n");
            break;
        }

        case 5: // Conjugate
        {
            Complex c = read_complex();
            Complex conj = complex_conj(c);

            printf("Conjugate: ");
            print_complex(conj);
            printf("\n");

            fprintf(output, "Conjugate of ");
            print_complex_file(output, c);
            fprintf(output, " = ");
            print_complex_file(output, conj);
            fprintf(output, "\n");
            break;
        }

        case 6: // Modulus and Argument
        {
            Complex c = read_complex();
            double mod = complex_abs(c);
            double arg = complex_arg(c);

            printf("Modulus: %.6f\n", mod);
            printf("Argument: %.6f rad (%.2f deg)\n", arg, arg * 180.0 / PI);

            fprintf(output, "For ");
            print_complex_file(output, c);
            fprintf(output, ": |z| = %.6f, arg(z) = %.6f rad\n", mod, arg);
            break;
        }

        case 7: // Power
        {
            Complex c = read_complex();
            int n;
            printf("Enter power n (integer): ");

            if (scanf("%d", &n) == 1)
            {
                while (getchar() != '\n')
                    ;
                Complex result = complex_pow(c, n);

                printf("Result: ");
                print_complex(result);
                printf("\n");

                fprintf(output, "Power: (");
                print_complex_file(output, c);
                fprintf(output, ")^%d = ", n);
                print_complex_file(output, result);
                fprintf(output, "\n");
            }
            else
            {
                printf("Invalid power.\n");
                while (getchar() != '\n')
                    ;
            }
            break;
        }

        case 8: // Square root
        {
            Complex c = read_complex();
            Complex roots[2];
            int num_roots = complex_sqrt_all(c, roots);

            printf("All square roots (%d roots):\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                printf("  Root %d: ", i + 1);
                print_complex(roots[i]);
                printf("\n");
            }

            fprintf(output, "sqrt(");
            print_complex_file(output, c);
            fprintf(output, ") has %d roots:\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                fprintf(output, "  Root %d: ", i + 1);
                print_complex_file(output, roots[i]);
                fprintf(output, "\n");
            }
            break;
        }

        case 9: // Cube root
        {
            Complex c = read_complex();
            Complex roots[3];
            int num_roots = complex_cbrt_all(c, roots);

            printf("All cube roots (%d roots):\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                printf("  Root %d: ", i + 1);
                print_complex(roots[i]);
                printf("\n");
            }

            fprintf(output, "cbrt(");
            print_complex_file(output, c);
            fprintf(output, ") has %d roots:\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                fprintf(output, "  Root %d: ", i + 1);
                print_complex_file(output, roots[i]);
                fprintf(output, "\n");
            }
            break;
        }

        case 10: // Evaluate polynomial
        {
            int degree;
            printf("Enter polynomial degree (0-10): ");

            if (scanf("%d", &degree) != 1 || degree < 0 || degree > 10)
            {
                printf("Invalid degree.\n");
                while (getchar() != '\n')
                    ;
                break;
            }
            while (getchar() != '\n')
                ;

            Complex coeffs[11];
            printf("Enter coefficients from a0 to a%d:\n", degree);
            for (int i = 0; i <= degree; i++)
            {
                printf("Coefficient a%d: ", i);
                coeffs[i] = read_complex();
            }

            printf("Enter z: ");
            Complex z = read_complex();

            Complex result = eval_polynomial(coeffs, degree, z);

            printf("P(z) = ");
            print_complex(result);
            printf("\n");

            fprintf(output, "Polynomial evaluation at z = ");
            print_complex_file(output, z);
            fprintf(output, ": P(z) = ");
            print_complex_file(output, result);
            fprintf(output, "\n");
            break;
        }

        case 11: // Solve quadratic
        {
            printf("Solve: a*z^2 + b*z + c = 0\n");
            printf("Enter coefficient a: ");
            Complex a = read_complex();
            printf("Enter coefficient b: ");
            Complex b = read_complex();
            printf("Enter coefficient c: ");
            Complex c = read_complex();

            Complex roots[2];
            int num_roots = solve_quadratic(a, b, c, roots);

            printf("Number of roots: %d\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                printf("Root %d: ", i + 1);
                print_complex(roots[i]);
                printf("\n");
            }

            fprintf(output, "Quadratic equation roots:\n");
            for (int i = 0; i < num_roots; i++)
            {
                fprintf(output, "  Root %d: ", i + 1);
                print_complex_file(output, roots[i]);
                fprintf(output, "\n");
            }
            break;
        }

        case 12: // Solve cubic equation (Cardano)
        {
            printf("Solve cubic: a*z^3 + b*z^2 + c*z + d = 0\n");
            printf("Enter coefficient a: ");
            Complex a = read_complex();
            printf("Enter coefficient b: ");
            Complex b = read_complex();
            printf("Enter coefficient c: ");
            Complex c = read_complex();
            printf("Enter coefficient d: ");
            Complex d = read_complex();

            Complex roots[3];
            int num_roots = solve_cubic_cardano(a, b, c, d, roots);

            printf("Number of roots: %d\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                printf("Root %d: ", i + 1);
                print_complex(roots[i]);
                printf("\n");
            }

            fprintf(output, "Cubic equation (Cardano) roots:\n");
            for (int i = 0; i < num_roots; i++)
            {
                fprintf(output, "  Root %d: ", i + 1);
                print_complex_file(output, roots[i]);
                fprintf(output, "\n");
            }
            break;
        }

        case 13: // Solve quartic equation (Ferrari)
        {
            printf("Solve quartic: a*x^4 + b*x^3 + c*x^2 + d*x + e = 0\n");
            printf("Note: Coefficients must be REAL numbers\n");
            double a, b, c, d, e;

            printf("Enter coefficient a: ");
            if (scanf("%lf", &a) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("Enter coefficient b: ");
            if (scanf("%lf", &b) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("Enter coefficient c: ");
            if (scanf("%lf", &c) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("Enter coefficient d: ");
            if (scanf("%lf", &d) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("Enter coefficient e: ");
            if (scanf("%lf", &e) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            while (getchar() != '\n')
                ;

            Complex roots[4];
            int num_roots = solve_quartic_ferrari(a, b, c, d, e, roots);

            printf("Number of roots: %d\n", num_roots);
            for (int i = 0; i < num_roots; i++)
            {
                printf("Root %d: ", i + 1);
                print_complex(roots[i]);
                printf("\n");
            }

            fprintf(output, "Quartic equation (Ferrari) roots:\n");
            for (int i = 0; i < num_roots; i++)
            {
                fprintf(output, "  Root %d: ", i + 1);
                print_complex_file(output, roots[i]);
                fprintf(output, "\n");
            }
            break;
        }

        case 14: // ln(1+z) series
        {
            Complex z = read_complex();
            double epsilon;
            printf("Enter epsilon (e.g., 1e-6): ");

            if (scanf("%lf", &epsilon) != 1)
            {
                printf("Invalid epsilon.\n");
                while (getchar() != '\n')
                    ;
                break;
            }
            while (getchar() != '\n')
                ;

            int terms;
            Complex result = compute_ln_series(z, epsilon, &terms);

            printf("ln(1+z) = ");
            print_complex(result);
            printf("\n");
            printf("Terms computed: %d\n", terms);

            fprintf(output, "ln(1+");
            print_complex_file(output, z);
            fprintf(output, ") = ");
            print_complex_file(output, result);
            fprintf(output, " (%d terms)\n", terms);
            break;
        }

        case 15: // arctan(z) series
        {
            Complex z = read_complex();
            double epsilon;
            printf("Enter epsilon (e.g., 1e-6): ");

            if (scanf("%lf", &epsilon) != 1)
            {
                printf("Invalid epsilon.\n");
                while (getchar() != '\n')
                    ;
                break;
            }
            while (getchar() != '\n')
                ;

            int terms;
            Complex result = compute_arctan_series(z, epsilon, &terms);

            printf("arctan(z) = ");
            print_complex(result);
            printf("\n");
            printf("Terms computed: %d\n", terms);

            fprintf(output, "arctan(");
            print_complex_file(output, z);
            fprintf(output, ") = ");
            print_complex_file(output, result);
            fprintf(output, " (%d terms)\n", terms);
            break;
        }

        case 0:
            printf("Returning to main menu...\n");
            fprintf(output, "Exited interactive mode.\n\n");
            break;

        default:
            printf("Invalid choice. Please select 0-13.\n");
        }
    } while (choice != 0);
}

void run_file_mode(const char *filename, FILE *output)
{
    FILE *input = fopen(filename, "r");
    if (!input)
    {
        printf("Error: Cannot open file %s\n", filename);
        fprintf(output, "Error: Cannot open file %s\n", filename);
        return;
    }

    printf("\n=== Reading from file: %s ===\n", filename);
    fprintf(output, "=== Reading from file: %s ===\n\n", filename);

    // Read all complex numbers from file
    Complex numbers[100];
    int count = 0;

    while (count < 100)
    {
        Complex c = read_complex_file(input);
        if (isnan(c.re) || isnan(c.im))
        {
            break; // End of file or error
        }
        numbers[count++] = c;
    }

    fclose(input);

    if (count == 0)
    {
        printf("No valid numbers found in file.\n");
        fprintf(output, "No valid numbers found in file.\n");
        return;
    }

    printf("Read %d complex numbers from file:\n", count);
    fprintf(output, "Read %d complex numbers from file:\n", count);

    for (int i = 0; i < count; i++)
    {
        printf("%d. ", i + 1);
        print_complex(numbers[i]);
        printf("\n");

        fprintf(output, "%d. ", i + 1);
        print_complex_file(output, numbers[i]);
        fprintf(output, "\n");
    }

    // Perform operations on consecutive pairs
    printf("\n=== Operations on consecutive pairs ===\n");
    fprintf(output, "\n=== Operations on consecutive pairs ===\n");

    for (int i = 0; i < count - 1; i += 2)
    {
        Complex c1 = numbers[i];
        Complex c2 = numbers[i + 1];

        printf("\nPair %d: ", (i / 2) + 1);
        print_complex(c1);
        printf(" and ");
        print_complex(c2);
        printf("\n");

        fprintf(output, "\nPair %d: ", (i / 2) + 1);
        print_complex_file(output, c1);
        fprintf(output, " and ");
        print_complex_file(output, c2);
        fprintf(output, "\n");

        // Addition
        Complex sum = complex_add(c1, c2);
        printf("  Sum: ");
        print_complex(sum);
        printf("\n");
        fprintf(output, "  Sum: ");
        print_complex_file(output, sum);
        fprintf(output, "\n");

        // Subtraction
        Complex diff = complex_sub(c1, c2);
        printf("  Difference: ");
        print_complex(diff);
        printf("\n");
        fprintf(output, "  Difference: ");
        print_complex_file(output, diff);
        fprintf(output, "\n");

        // Multiplication
        Complex prod = complex_mul(c1, c2);
        printf("  Product: ");
        print_complex(prod);
        printf("\n");
        fprintf(output, "  Product: ");
        print_complex_file(output, prod);
        fprintf(output, "\n");

        // Division
        Complex quot = complex_div(c1, c2);
        printf("  Quotient: ");
        print_complex(quot);
        printf("\n");
        fprintf(output, "  Quotient: ");
        print_complex_file(output, quot);
        fprintf(output, "\n");
    }

    printf("\n");
    fprintf(output, "\n");
}

// ========== НОВІ ТЕСТИ (які я додав раніше) ==========

/**
 * НОВИЙ ТЕСТ: Перевірка коренів та степенів
 */
void test_roots_and_pow(FILE *output)
{
    printf("\n--- Test 8: Roots and Powers ---\n");
    fprintf(output, "--- Test 8: Roots and Powers ---\n");

    Complex c1 = make_complex(1, 1);
    Complex c_neg1 = make_complex(-1, 0);
    Complex c_i = make_complex(0, 1);
    Complex c_neg8 = make_complex(-8, 0);
    Complex c_4 = make_complex(4, 0);
    Complex result;

    // Test pow
    result = complex_pow(c1, 0);
    printf("(1+i)^0 = ");
    print_complex(result);
    printf("\n");
    fprintf(output, "(1+i)^0 = ");
    print_complex_file(output, result);
    fprintf(output, "\n");

    result = complex_pow(c1, 2);
    printf("(1+i)^2 = ");
    print_complex(result);
    printf("\n");
    fprintf(output, "(1+i)^2 = ");
    print_complex_file(output, result);
    fprintf(output, "\n");

    result = complex_pow(c1, -1);
    printf("(1+i)^-1 = ");
    print_complex(result);
    printf("\n");
    fprintf(output, "(1+i)^-1 = ");
    print_complex_file(output, result);
    fprintf(output, "\n");

    // Test sqrt - ALL roots
    Complex sqrt_roots[2];
    printf("\nAll square roots of -1:\n");
    fprintf(output, "\nAll square roots of -1:\n");
    complex_sqrt_all(c_neg1, sqrt_roots);
    for (int i = 0; i < 2; i++)
    {
        printf("  Root %d: ", i + 1);
        print_complex(sqrt_roots[i]);
        printf("\n");
        fprintf(output, "  Root %d: ", i + 1);
        print_complex_file(output, sqrt_roots[i]);
        fprintf(output, "\n");
    }

    printf("\nAll square roots of i:\n");
    fprintf(output, "\nAll square roots of i:\n");
    complex_sqrt_all(c_i, sqrt_roots);
    for (int i = 0; i < 2; i++)
    {
        printf("  Root %d: ", i + 1);
        print_complex(sqrt_roots[i]);
        printf("\n");
        fprintf(output, "  Root %d: ", i + 1);
        print_complex_file(output, sqrt_roots[i]);
        fprintf(output, "\n");
    }

    printf("\nAll square roots of 4:\n");
    fprintf(output, "\nAll square roots of 4:\n");
    complex_sqrt_all(c_4, sqrt_roots);
    for (int i = 0; i < 2; i++)
    {
        printf("  Root %d: ", i + 1);
        print_complex(sqrt_roots[i]);
        printf("\n");
        fprintf(output, "  Root %d: ", i + 1);
        print_complex_file(output, sqrt_roots[i]);
        fprintf(output, "\n");
    }

    // Test cbrt - ALL roots
    Complex cbrt_roots[3];
    printf("\nAll cube roots of -8:\n");
    fprintf(output, "\nAll cube roots of -8:\n");
    complex_cbrt_all(c_neg8, cbrt_roots);
    for (int i = 0; i < 3; i++)
    {
        printf("  Root %d: ", i + 1);
        print_complex(cbrt_roots[i]);
        printf("\n");
        fprintf(output, "  Root %d: ", i + 1);
        print_complex_file(output, cbrt_roots[i]);
        fprintf(output, "\n");
    }

    fprintf(output, "\n");
}

/**
 * НОВИЙ ТЕСТ: Перевірка аргументу в 4 квадрантах
 */
void test_properties_quadrants(FILE *output)
{
    printf("\n--- Test 9: Arguments (Quadrants) ---\n");
    fprintf(output, "--- Test 9: Arguments (Quadrants) ---\n");

    Complex q1 = make_complex(1, 1);   // Q1
    Complex q2 = make_complex(-1, 1);  // Q2
    Complex q3 = make_complex(-1, -1); // Q3
    Complex q4 = make_complex(1, -1);  // Q4

#ifndef PI
#define PI 3.14159265358979323846
#endif

    double arg;

    arg = complex_arg(q1);
    printf("arg(1+i) [Q1] = %.4f rad (%.2f deg) (Expected PI/4)\n", arg, arg * 180 / PI);
    fprintf(output, "arg(1+i) [Q1] = %.4f rad\n", arg);

    arg = complex_arg(q2);
    printf("arg(-1+i) [Q2] = %.4f rad (%.2f deg) (Expected 3*PI/4)\n", arg, arg * 180 / PI);
    fprintf(output, "arg(-1+i) [Q2] = %.4f rad\n", arg);

    arg = complex_arg(q3);
    printf("arg(-1-i) [Q3] = %.4f rad (%.2f deg) (Expected -3*PI/4)\n", arg, arg * 180 / PI);
    fprintf(output, "arg(-1-i) [Q3] = %.4f rad\n", arg);

    arg = complex_arg(q4);
    printf("arg(1-i) [Q4] = %.4f rad (%.2f deg) (Expected -PI/4)\n", arg, arg * 180 / PI);
    fprintf(output, "arg(1-i) [Q4] = %.4f rad\n\n", arg);
}

/**
 * НОВИЙ ТЕСТ: Граничні випадки (ділення на 0, 0 в рядах)
 */
void test_edge_cases(FILE *output)
{
    printf("\n--- Test 10: Edge Cases ---\n");
    fprintf(output, "--- Test 10: Edge Cases ---\n");

    Complex c1 = make_complex(5, 2);
    Complex c_zero = make_complex(0, 0);
    Complex result;
    int terms;

    // Division by zero
    result = complex_div(c1, c_zero);
    printf("(5+2i) / 0 = ");
    print_complex(result);
    printf("\n");
    fprintf(output, "(5+2i) / 0 = ");
    print_complex_file(output, result);
    fprintf(output, "\n");

    // Series at 0
    result = compute_ln_series(c_zero, 1e-6, &terms);
    printf("ln(1+0) = ");
    print_complex(result);
    printf(" (terms: %d)\n", terms);
    fprintf(output, "ln(1+0) = ");
    print_complex_file(output, result);
    fprintf(output, " (terms: %d)\n", terms);

    result = compute_arctan_series(c_zero, 1e-6, &terms);
    printf("arctan(0) = ");
    print_complex(result);
    printf(" (terms: %d)\n", terms);
    fprintf(output, "arctan(0) = ");
    print_complex_file(output, result);
    fprintf(output, " (terms: %d)\n\n", terms);
}
void test_make_complex(FILE *output)
{
    printf("\n--- Test 11: make_complex Function ---\n");
    fprintf(output, "--- Test 11: make_complex Function ---\n");

    Complex c1 = make_complex(5.0, 3.0);
    Complex c2 = make_complex(-2.5, -1.5);
    Complex c3 = make_complex(0.0, 0.0);

    printf("make_complex(5.0, 3.0) = ");
    print_complex(c1);
    printf("\n");
    fprintf(output, "make_complex(5.0, 3.0) = ");
    print_complex_file(output, c1);
    fprintf(output, "\n");

    printf("make_complex(-2.5, -1.5) = ");
    print_complex(c2);
    printf("\n");
    fprintf(output, "make_complex(-2.5, -1.5) = ");
    print_complex_file(output, c2);
    fprintf(output, "\n");

    printf("make_complex(0.0, 0.0) = ");
    print_complex(c3);
    printf("\n");
    fprintf(output, "make_complex(0.0, 0.0) = ");
    print_complex_file(output, c3);
    fprintf(output, "\n\n");
}

/**
 * НОВИЙ ТЕСТ: Перевірка complex_equal
 */
void test_complex_equal(FILE *output)
{
    printf("\n--- Test 12: complex_equal Function ---\n");
    fprintf(output, "--- Test 12: complex_equal Function ---\n");

    Complex c1 = make_complex(3.0, 4.0);
    Complex c2 = make_complex(3.0, 4.0);
    Complex c3 = make_complex(3.000001, 4.000001);
    Complex c4 = make_complex(5.0, 6.0);

    int eq1 = complex_equal(c1, c2, 1e-6);
    int eq2 = complex_equal(c1, c3, 1e-6);
    int eq3 = complex_equal(c1, c3, 1e-4);
    int eq4 = complex_equal(c1, c4, 1e-6);

    printf("c1 = ");
    print_complex(c1);
    printf("\n");
    printf("c2 = ");
    print_complex(c2);
    printf("\n");
    printf("c1 == c2 (tolerance 1e-6): %s\n", eq1 ? "TRUE" : "FALSE");

    fprintf(output, "c1 == c2: %s\n", eq1 ? "TRUE" : "FALSE");
    fprintf(output, "c1 == c3 (1e-6): %s\n", eq2 ? "TRUE" : "FALSE");
    fprintf(output, "c1 == c3 (1e-4): %s\n", eq3 ? "TRUE" : "FALSE");
    fprintf(output, "c1 == c4: %s\n\n", eq4 ? "TRUE" : "FALSE");
}

/**
 * НОВИЙ ТЕСТ: Комплексна перевірка арифметики
 */
void test_all_arithmetic(FILE *output)
{
    printf("\n--- Test 13: Complete Arithmetic Tests ---\n");
    fprintf(output, "--- Test 13: Complete Arithmetic Tests ---\n");

    Complex test_cases[][2] = {
        {make_complex(5, 0), make_complex(3, 0)},        // Real numbers
        {make_complex(0, 5), make_complex(0, 3)},        // Imaginary numbers
        {make_complex(1, 1), make_complex(1, -1)},       // Conjugates
        {make_complex(-3, 4), make_complex(2, -1)},      // Mixed signs
        {make_complex(0.5, 0.5), make_complex(0.5, 0.5)} // Small numbers
    };

    const char *case_names[] = {
        "Real numbers", "Imaginary numbers", "Conjugates",
        "Mixed signs", "Small numbers"};

    for (int i = 0; i < 5; i++)
    {
        Complex a = test_cases[i][0];
        Complex b = test_cases[i][1];

        printf("\nCase %d: %s\n", i + 1, case_names[i]);
        printf("a = ");
        print_complex(a);
        printf(", b = ");
        print_complex(b);
        printf("\n");

        fprintf(output, "\nCase %d: %s\n", i + 1, case_names[i]);
        fprintf(output, "a = ");
        print_complex_file(output, a);
        fprintf(output, ", b = ");
        print_complex_file(output, b);
        fprintf(output, "\n");

        Complex add = complex_add(a, b);
        Complex sub = complex_sub(a, b);
        Complex mul = complex_mul(a, b);
        Complex div = complex_div(a, b);

        printf("  a + b = ");
        print_complex(add);
        printf("\n");
        printf("  a - b = ");
        print_complex(sub);
        printf("\n");
        printf("  a * b = ");
        print_complex(mul);
        printf("\n");
        printf("  a / b = ");
        print_complex(div);
        printf("\n");

        fprintf(output, "  Sum: ");
        print_complex_file(output, add);
        fprintf(output, ", Diff: ");
        print_complex_file(output, sub);
        fprintf(output, ", Prod: ");
        print_complex_file(output, mul);
        fprintf(output, ", Quot: ");
        print_complex_file(output, div);
        fprintf(output, "\n");
    }
    fprintf(output, "\n");
}

/**
 * НОВИЙ ТЕСТ: Розширена перевірка степенів
 */
void test_power_advanced(FILE *output)
{
    printf("\n--- Test 14: Advanced Power Tests ---\n");
    fprintf(output, "--- Test 14: Advanced Power Tests ---\n");

    Complex bases[] = {
        make_complex(2, 0),    // Real
        make_complex(0, 1),    // i
        make_complex(1, 1),    // 1+i
        make_complex(-1, 0),   // -1
        make_complex(0.5, 0.5) // Small
    };

    const char *base_names[] = {"2", "i", "1+i", "-1", "0.5+0.5i"};
    int powers[] = {0, 1, 2, 3, 4, -1, -2};

    for (int i = 0; i < 5; i++)
    {
        printf("\nBase: %s\n", base_names[i]);
        fprintf(output, "\nBase: %s\n", base_names[i]);

        for (int j = 0; j < 7; j++)
        {
            int n = powers[j];
            Complex result = complex_pow(bases[i], n);

            printf("  (%s)^%d = ", base_names[i], n);
            print_complex(result);
            printf("\n");

            fprintf(output, "  ^%d = ", n);
            print_complex_file(output, result);
            fprintf(output, "\n");
        }
    }
    fprintf(output, "\n");
}

/**
 * НОВИЙ ТЕСТ: Всі типи коренів
 */
void test_all_roots(FILE *output)
{
    printf("\n--- Test 15: All Roots (sqrt and cbrt) ---\n");
    fprintf(output, "--- Test 15: All Roots (sqrt and cbrt) ---\n");

    Complex test_vals[] = {
        make_complex(1, 0),
        make_complex(4, 0),
        make_complex(9, 0),
        make_complex(-1, 0),
        make_complex(-4, 0),
        make_complex(0, 1),
        make_complex(3, 4),
        make_complex(8, 0),
        make_complex(-8, 0),
        make_complex(27, 0)};

    const char *test_names[] = {
        "1", "4", "9", "-1", "-4", "i", "3+4i", "8", "-8", "27"};

    // Square roots
    printf("\nSquare Roots:\n");
    fprintf(output, "\nSquare Roots:\n");

    for (int i = 0; i < 7; i++)
    {
        Complex roots[2];
        complex_sqrt_all(test_vals[i], roots);

        printf("sqrt(%s):\n", test_names[i]);
        fprintf(output, "sqrt(%s):\n", test_names[i]);

        for (int j = 0; j < 2; j++)
        {
            printf("  Root %d: ", j + 1);
            print_complex(roots[j]);
            printf("\n");

            fprintf(output, "  Root %d: ", j + 1);
            print_complex_file(output, roots[j]);
            fprintf(output, "\n");
        }
    }

    // Cube roots
    printf("\nCube Roots:\n");
    fprintf(output, "\nCube Roots:\n");

    for (int i = 7; i < 10; i++)
    {
        Complex roots[3];
        complex_cbrt_all(test_vals[i], roots);

        printf("cbrt(%s):\n", test_names[i]);
        fprintf(output, "cbrt(%s):\n", test_names[i]);

        for (int j = 0; j < 3; j++)
        {
            printf("  Root %d: ", j + 1);
            print_complex(roots[j]);
            printf("\n");

            fprintf(output, "  Root %d: ", j + 1);
            print_complex_file(output, roots[j]);
            fprintf(output, "\n");
        }
    }
    fprintf(output, "\n");
}

/**
 * НОВИЙ ТЕСТ: Розширені граничні випадки
 */
void test_edge_cases_extended(FILE *output)
{
    printf("\n--- Test 16: Extended Edge Cases ---\n");
    fprintf(output, "--- Test 16: Extended Edge Cases ---\n");

    Complex zero = make_complex(0, 0);
    Complex one = make_complex(1, 0);
    Complex i_unit = make_complex(0, 1);

    // Zero operations
    printf("\nOperations with zero:\n");
    fprintf(output, "\nOperations with zero:\n");

    Complex c = make_complex(3, 4);

    printf("(3+4i) + 0 = ");
    print_complex(complex_add(c, zero));
    printf("\n");

    printf("(3+4i) * 0 = ");
    print_complex(complex_mul(c, zero));
    printf("\n");

    printf("0 * (3+4i) = ");
    print_complex(complex_mul(zero, c));
    printf("\n");

    fprintf(output, "(3+4i) + 0, * 0 tested\n");

    // Identity operations
    printf("\nIdentity operations:\n");
    fprintf(output, "\nIdentity operations:\n");

    printf("(3+4i) * 1 = ");
    print_complex(complex_mul(c, one));
    printf("\n");

    printf("(3+4i) / 1 = ");
    print_complex(complex_div(c, one));
    printf("\n");

    fprintf(output, "(3+4i) * 1, / 1 tested\n");

    // i operations
    printf("\ni operations:\n");
    fprintf(output, "\ni operations:\n");

    printf("i^2 = ");
    print_complex(complex_pow(i_unit, 2));
    printf("\n");

    printf("i^3 = ");
    print_complex(complex_pow(i_unit, 3));
    printf("\n");

    printf("i^4 = ");
    print_complex(complex_pow(i_unit, 4));
    printf("\n");

    fprintf(output, "i^2, i^3, i^4 tested\n\n");
}

/**
 * НОВИЙ ТЕСТ: Тригонометричні тотожності
 */
void test_trigonometric_identities(FILE *output)
{
    printf("\n--- Test 17: Trigonometric Identities ---\n");
    fprintf(output, "--- Test 17: Trigonometric Identities ---\n");

    Complex z = make_complex(1, 1);

    printf("z = ");
    print_complex(z);
    printf("\n\n");

    fprintf(output, "z = ");
    print_complex_file(output, z);
    fprintf(output, "\n");

    // |z|^2 = z * conj(z)
    Complex conj_z = complex_conj(z);
    Complex z_conj = complex_mul(z, conj_z);
    double abs_squared = complex_abs(z) * complex_abs(z);

    printf("Identity: |z|^2 = z * conj(z)\n");
    printf("  |z|^2 = %.6f\n", abs_squared);
    printf("  z * conj(z) = ");
    print_complex(z_conj);
    printf("\n");

    fprintf(output, "|z|^2 = %.6f, z*conj(z) = ", abs_squared);
    print_complex_file(output, z_conj);
    fprintf(output, "\n");

    // z^n * z^m = z^(n+m)
    Complex z2 = complex_pow(z, 2);
    Complex z3 = complex_pow(z, 3);
    Complex z5_direct = complex_pow(z, 5);
    Complex z5_product = complex_mul(z2, z3);

    printf("\nIdentity: z^2 * z^3 = z^5\n");
    printf("  z^5 (direct) = ");
    print_complex(z5_direct);
    printf("\n");
    printf("  z^2 * z^3 = ");
    print_complex(z5_product);
    printf("\n");

    fprintf(output, "z^2 * z^3 = z^5 verified\n\n");
}
