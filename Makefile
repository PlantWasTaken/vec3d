CC = clang

BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
INCLUDES = -Iinclude

VEC3D_SRC = $(wildcard src/vec3d/*.c) \
            $(wildcard src/vec3d/*/*.c) \
            $(wildcard src/vec3d/*/*/*.c)

M256_SRC = $(wildcard src/m256/*.c) \
           $(wildcard src/m256/*/*.c) \
           $(wildcard src/m256/*/*/*.c)

RAY_SRC = $(wildcard src/ray3d/*.c) \
          $(wildcard src/ray3d/*/*.c) \
          $(wildcard src/ray3d/*/*/*.c)

TEST_SRC = $(wildcard tests/*.c) \
           $(wildcard tests/*/*.c) \
           $(wildcard tests/*/*/*.c)

VEC3D_OBJ = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(VEC3D_SRC))
M256_OBJ = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(M256_SRC))
RAY_OBJ = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(RAY_SRC))
TEST_OBJ = $(patsubst tests/%.c,$(OBJ_DIR)/tests/%.o,$(TEST_SRC))

MAIN_OBJ = $(OBJ_DIR)/main.o

CFLAGS = -std=c11
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -Wshadow -Wconversion -Wsign-conversion
CFLAGS += -Wstrict-prototypes -Wmissing-prototypes
CFLAGS += -Wformat=2 -Wundef -Wcast-align
CFLAGS += -Wdouble-promotion -Wfloat-equal
CFLAGS += -Werror
CFLAGS += -O2 -mavx2

.PHONY: all test clean

all: $(BUILD_DIR)/vec3d.dll \
     $(BUILD_DIR)/ray3d.dll \
     $(BUILD_DIR)/main.exe

# Compile vec3d sources

$(OBJ_DIR)/vec3d/%.o: src/vec3d/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) -c $< -o $@

# Compile M256 internal sources as part of vec3d

$(OBJ_DIR)/m256/%.o: src/m256/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) -c $< -o $@

# Compile ray3d sources

$(OBJ_DIR)/ray3d/%.o: src/ray3d/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DRAY_BUILD $(INCLUDES) -c $< -o $@

# Compile tests

$(OBJ_DIR)/tests/%.o: tests/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile main

$(MAIN_OBJ): src/main.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# vec3d DLL (includes M256)

$(BUILD_DIR)/vec3d.dll: $(VEC3D_OBJ) $(M256_OBJ)
	$(CC) -shared $^ -o $@

# ray3d DLL (depends on vec3d)

$(BUILD_DIR)/ray3d.dll: $(RAY_OBJ) $(BUILD_DIR)/vec3d.dll
	$(CC) -shared $(RAY_OBJ) -L$(BUILD_DIR) -lvec3d -o $@

# Main executable

$(BUILD_DIR)/main.exe: $(MAIN_OBJ) $(BUILD_DIR)/ray3d.dll $(BUILD_DIR)/vec3d.dll
	$(CC) $(MAIN_OBJ) -L$(BUILD_DIR) -lray3d -lvec3d -o $@

# Test executable

$(BUILD_DIR)/raytracer_test_all.exe: $(TEST_OBJ) $(BUILD_DIR)/ray3d.dll $(BUILD_DIR)/vec3d.dll
	$(CC) $(TEST_OBJ) -L$(BUILD_DIR) -lray3d -lvec3d -o $@

test: $(BUILD_DIR)/raytracer_test_all.exe
	./$(BUILD_DIR)/raytracer_test_all.exe

clean:
	rm -rf $(BUILD_DIR)
