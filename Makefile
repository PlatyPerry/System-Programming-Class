CC      = gcc
CFLAGS  = -Wall -fPIC
LDFLAGS = -ldl

LIBS    = libpkg1.so libpkg2.so libpkg3.so
PROGS   = f12_any_pkg

all: $(LIBS) $(PROGS)

# Shared libraries
libpkg1.so: pkg1.o
	$(CC) -shared -Wl,-soname,libpkg1.so -o libpkg1.so pkg1.o

libpkg2.so: pkg2.o
	$(CC) -shared -Wl,-soname,libpkg2.so -o libpkg2.so pkg2.o

libpkg3.so: pkg3.o
	$(CC) -shared -Wl,-soname,libpkg3.so -o libpkg3.so pkg3.o

# Programs
f12_any_pkg: f12_any_pkg.o f12.o lookup.o
	$(CC) -o $@ f12_any_pkg.o f12.o lookup.o $(LDFLAGS)

clean:
	rm -f *.o $(LIBS) $(PROGS)

.PHONY: all clean
