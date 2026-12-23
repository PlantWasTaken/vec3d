CC = clang

BUILD_DIR = build
INCLUDES = -Iinclude
JOBS = 16

SRC = $(wildcard src/vec3d/*.c) \
      $(wildcard src/vec3d/*/*.c) \
      $(wildcard src/vec3d/*/*/*.c)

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

all: $(BUILD_DIR)/vec3d.dll $(BUILD_DIR)/main.exe

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/vec3d.dll: $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) -shared $(SRC) -o $@

$(BUILD_DIR)/main.exe: $(SRC) src/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) $(SRC) src/main.c -o $@

$(BUILD_DIR)/vec3d_tests.exe: $(TEST_SRC) $(BUILD_DIR)/vec3d.dll | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRC) -L$(BUILD_DIR) -lvec3d -o $@

test: $(BUILD_DIR)/vec3d_tests.exe
	./$(BUILD_DIR)/vec3d_tests.exe

clean:
	rm -rf $(BUILD_DIR)