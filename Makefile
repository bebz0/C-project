# Task: Complex Numbers (Task 15)
# Group: Comp-math
# Student: Kudermin Roman
# File: Makefile
# Description: Build configuration script. Defines rules for compiling the C 
# library, C++ implementation, and various test suites. Manages directory 
# paths (Complex_C/Complex_CPP) and handles specific build flags for 
# cross-platform compatibility (Windows/Linux).

# --- Compiler Settings ---
CC = gcc
CXX = g++
# General flags (include path to your headers)
CFLAGS = -Wall -Wextra -std=c99 -O2 -I./Complex_C
CXXFLAGS = -Wall -Wextra -std=c++11 -O2 -I./Complex_C
LDFLAGS = -lm

# --- Special Flags ---
# Flags WITHOUT -I./Complex_C path. Required for files using <complex.h>
# to avoid naming conflict on Windows (Complex.h vs complex.h)
CFLAGS_STD = -Wall -Wextra -std=c99 -O2

# --- Directories ---
DIR_C = Complex_C
DIR_CPP = Complex_CPP

# --- Targets Names ---
TARGET_C = complex_c_test
TARGET_CPP = complex_cpp_test
TARGET_CROSS = complex_cross_test
TARGET_STD = complex_standard

# --- OS Detection ---
ifeq ($(OS),Windows_NT)
	RM = del /Q /F
	EXT = .exe
	RUN_PREFIX = 
else
	RM = rm -f
	EXT = 
	RUN_PREFIX = ./
endif

# --- Main Targets ---
all: $(TARGET_C) $(TARGET_CPP) $(TARGET_CROSS) $(TARGET_STD)
	@echo "Build complete!"

# 1. C Project (Custom implementation)
$(TARGET_C): $(DIR_C)/Complex.o $(DIR_C)/Complex_test.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# 2. C++ Project (std::complex implementation)
$(TARGET_CPP): $(DIR_CPP)/Complex.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

# 3. Cross-Test (C vs C++)
$(TARGET_CROSS): $(DIR_CPP)/Complex_cross_test.cpp $(DIR_C)/Complex.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# 4. C Standard Library Comparison
# NOTE: Uses CFLAGS_STD instead of CFLAGS to avoid header shadowing
$(TARGET_STD): $(DIR_C)/Complex_standard.c
	$(CC) $(CFLAGS_STD) $< -o $@ $(LDFLAGS)

# --- Object File Compilation ---
$(DIR_C)/Complex.o: $(DIR_C)/Complex.c $(DIR_C)/Complex.h
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR_C)/Complex_test.o: $(DIR_C)/Complex_test.c $(DIR_C)/Complex.h
	$(CC) $(CFLAGS) -c $< -o $@

# --- Run Commands ---
run: $(TARGET_C)
	@echo "--- Running C Implementation ---"
	$(RUN_PREFIX)$(TARGET_C)$(EXT)

run-cpp: $(TARGET_CPP)
	@echo "--- Running C++ Implementation ---"
	$(RUN_PREFIX)$(TARGET_CPP)$(EXT)

test: $(TARGET_CROSS)
	@echo "--- Running Cross-Test (C vs C++) ---"
	$(RUN_PREFIX)$(TARGET_CROSS)$(EXT)

standard: $(TARGET_STD)
	@echo "--- Running Standard C Comparison ---"
	$(RUN_PREFIX)$(TARGET_STD)$(EXT)

clean:
	@echo "Cleaning up..."
	-$(RM) $(TARGET_C)$(EXT) $(TARGET_CPP)$(EXT) $(TARGET_CROSS)$(EXT) $(TARGET_STD)$(EXT)
	-$(RM) $(DIR_C)\*.o Complex_test_output.txt