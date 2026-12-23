CC = clang

# Directories
INCLUDES = -Iinclude

# Sources
SRC = $(wildcard src/*.c src/*/*.c src/*/*/*.c)
TEST_SRC = $(wildcard tests/*_test.c)

# Compiler flags
CFLAGS = -std=c11
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -Wshadow -Wconversion -Wsign-conversion
CFLAGS += -Wstrict-prototypes -Wmissing-prototypes
CFLAGS += -Wformat=2 -Wundef -Wcast-align
CFLAGS += -Wdouble-promotion -Wfloat-equal
CFLAGS += -Werror
CFLAGS += -march=native

DEBUGFLAGS = -O1 -g
DEBUGFLAGS += -fsanitize=address,undefined
DEBUGFLAGS += -fno-omit-frame-pointer

# Optimization
OPTFLAGS = -O2

# SIMD
SIMDFLAGS = -mavx2

# Combined flags
ALL_CFLAGS = $(CFLAGS) $(OPTFLAGS) $(SIMDFLAGS) $(DEBUGFLAGS) $(INCLUDES)

.PHONY: all test clean

all: vec3d.dll vec3d.exe

# Shared library
vec3d.dll: $(SRC)
	$(CC) -shared -DOMATH_BUILD $(ALL_CFLAGS) $(SRC) -o $@

# Standalone executable
vec3d.exe: $(SRC)
	$(CC) $(ALL_CFLAGS) $(SRC) -o $@

# Tests
vec3d._tests.exe: $(TEST_SRC) vec3d.dll
	$(CC) $(ALL_CFLAGS) $(TEST_SRC) -L. -lvec3d -o $@

test: vec3d._tests.exe
	./vec3d._tests.exe

clean:
	rm -f vec3d.dll vec3d.exe vec3d._tests.exe
