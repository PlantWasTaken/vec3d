
CC = clang

BUILD_DIR = build
INCLUDES = -Iinclude

VEC3D_SRC = $(wildcard src/vec3d/*.c) \
            $(wildcard src/vec3d/*/*.c) \
            $(wildcard src/vec3d/*/*/*.c)

RAY_SRC = $(wildcard src/ray3d/*.c) \
          $(wildcard src/ray3d/*/*.c) \
          $(wildcard src/ray3d/*/*/*.c)

TEST_SRC = $(wildcard tests/*.c) \
           $(wildcard tests/*/*.c) \
           $(wildcard tests/*/*/*.c)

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

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# vec3d DLL
$(BUILD_DIR)/vec3d.dll: $(VEC3D_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) -shared $(VEC3D_SRC) -o $@

# ray DLL (depends on vec3d)
$(BUILD_DIR)/ray3d.dll: $(RAY_SRC) $(BUILD_DIR)/vec3d.dll
	$(CC) $(CFLAGS) -DRAY_BUILD $(INCLUDES) -shared $(RAY_SRC) -L$(BUILD_DIR) -lvec3d -o $@

# Main executable
$(BUILD_DIR)/main.exe: src/main.c $(BUILD_DIR)/ray3d.dll $(BUILD_DIR)/vec3d.dll
	$(CC) $(CFLAGS) $(INCLUDES) src/main.c -L$(BUILD_DIR) -lray3d -lvec3d -o $@

# Test executable
$(BUILD_DIR)/raytracer_test_all.exe: $(TEST_SRC) $(BUILD_DIR)/ray3d.dll $(BUILD_DIR)/vec3d.dll
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRC) -L$(BUILD_DIR) -lray3d -lvec3d -o $@

test: $(BUILD_DIR)/raytracer_test_all.exe
	./$(BUILD_DIR)/raytracer_test_all.exe

clean:
	rm -rf $(BUILD_DIR)
