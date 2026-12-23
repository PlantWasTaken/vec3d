CC = clang

INCLUDES = -Iinclude

SRC = $(wildcard src/vec3d/*.c) \
      $(wildcard src/vec3d/*/*.c) \
      $(wildcard src/vec3d/*/*/*.c)

CFLAGS = -std=c11
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -Wshadow -Wconversion -Wsign-conversion
CFLAGS += -Wstrict-prototypes -Wmissing-prototypes
CFLAGS += -Wformat=2 -Wundef -Wcast-align
CFLAGS += -Wdouble-promotion -Wfloat-equal
CFLAGS += -Werror
#CFLAGS += -DVEC3D_BUILD

CFLAGS += -O2 -mavx2

.PHONY: all test clean

all: vec3d.dll main.exe

vec3d.dll: $(SRC)
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) -shared $(SRC) -o $@

main.exe: $(SRC) src/main.c
	$(CC) $(CFLAGS) -DVEC3D_BUILD $(INCLUDES) $(SRC) src/main.c -o $@

clean:
	rm -f *.dll *.exe *.o *.a *.lib
