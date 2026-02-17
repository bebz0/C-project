# C-Project: Complex Numbers Calculator

This repository contains a collection of programs for **complex number calculations**, developed for educational purposes during my second year at **Taras Shevchenko National University of Kyiv (Mathematics and Mechanics Faculty, 2025/2026)**.  

The project demonstrates handling of **complex numbers, various mathematical functions, and both terminal and file-based input/output**, along with unit tests. It includes **two versions**: a pure **C implementation** and a **C++ implementation** utilizing `std::complex`, vectors, and STL features.

---

## 📂 Project Structure

C-Project
├── C/ # Pure C version (ANSI C / C99, no external libraries)

├── C++/ # C++ version (using std::complex, vectors, STL)

├── tests/ # Test cases and input/output files

├── src/ # Source code for main modules

├── include/ # Header files (C or C++)

├── bin/ # Compiled executables

└── Makefile # Optional build configuration


---

## 🚀 Features

- Operations with complex numbers: addition, subtraction, multiplication, division  
- Calculation of functions on complex numbers (trigonometric, exponential, logarithmic, etc.)  
- Input and output via **terminal** or **text files**  
- Modular and well-structured code  
- Two implementations:  
  - **C**: Pure ANSI C, no external libraries  
  - **C++**: Using `std::complex`, vectors, and other STL features  
- Unit tests for correctness of calculations  

---

## 🛠️ Start

### Prerequisites

- **C Version**: GCC or any C compiler supporting C99  
- **C++ Version**: GCC/Clang with C++11 or later  

### Installation

1. Clone the repository:

```bash
git clone https://github.com/bebz0/C-project.git
cd C-project
```

2. Navigate to the version you want to build:
```bash
cd C       # For C version
cd C++     # For C++ version
```
## Compilation & Running

C Version:
```bash
gcc src/main.c -o bin/app -Wall -Wextra
./bin/app
```

C++ Version:
```bash
g++ -std=c++11 src/main.cpp -o bin/app
./bin/app
```

Or, if a Makefile is provided:
```bash
make
./bin/app
```

## Testing:
Test cases are located in the tests/ folder and can be used to verify program output against expected results.
