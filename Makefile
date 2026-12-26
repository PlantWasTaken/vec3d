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

GEOMETRY3D_SRC = $(wildcard src/geometry3d/*.c) \
                 $(wildcard src/geometry3d/*/*.c) \
                 $(wildcard src/geometry3d/*/*/*.c)

CAMERA3D_SRC = $(wildcard src/camera3d/*.c) \
               $(wildcard src/camera3d/*/*.c) \
               $(wildcard src/camera3d/*/*/*.c)

RENDERER3D_SRC = $(wildcard src/renderer3d/*.c) \
                 $(wildcard src/renderer3d/*/*.c) \
                 $(wildcard src/renderer3d/*/*/*.c)

TEST_SRC = $(wildcard tests/*.c) \
           $(wildcard tests/*/*.c) \
           $(wildcard tests/*/*/*.c)

ALL_SRC = $(VEC3D_SRC) $(M256_SRC) $(RAY_SRC) $(GEOMETRY3D_SRC) $(CAMERA3D_SRC) $(RENDERER3D_SRC)

ALL_OBJ = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(ALL_SRC))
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

LDLIBS = -lm

.PHONY: all test clean

all: $(BUILD_DIR)/main.exe

$(OBJ_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/tests/%.o: tests/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(MAIN_OBJ): src/main.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/main.exe: $(ALL_OBJ) $(MAIN_OBJ)
	mkdir -p $(dir $@)
	$(CC) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/raytracer_test_all.exe: $(ALL_OBJ) $(TEST_OBJ)
	mkdir -p $(dir $@)
	$(CC) $^ -o $@ $(LDLIBS)

test: $(BUILD_DIR)/raytracer_test_all.exe
	./$(BUILD_DIR)/raytracer_test_all.exe

clean:
	rm -rf $(BUILD_DIR)