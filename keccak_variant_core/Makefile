# Makefile for Keccak-f Variant Core Library
# Compiles the core implementation into a static library

CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11
AR = ar
ARFLAGS = rcs

# Object files
OBJS = keccak_types.o seed_generator.o randomization.o \
       theta.o rho_pi.o chi.o iota.o \
       variant_wrappers.o keccak_f_variant.o

# Library name
LIB = libkeccak_variant.a

# Default target: build library
all: $(LIB)

# Build static library
$(LIB): $(OBJS)
	@echo "Creating static library: $(LIB)"
	$(AR) $(ARFLAGS) $(LIB) $(OBJS)
	@echo "✓ Library built successfully"

# Compile object files
keccak_types.o: keccak_types.c keccak_types.h
	$(CC) $(CFLAGS) -c keccak_types.c

seed_generator.o: seed_generator.c seed_generator.h keccak_types.h
	$(CC) $(CFLAGS) -c seed_generator.c

randomization.o: randomization.c randomization.h seed_generator.h keccak_types.h
	$(CC) $(CFLAGS) -c randomization.c

theta.o: theta.c theta.h keccak_types.h
	$(CC) $(CFLAGS) -c theta.c

rho_pi.o: rho_pi.c rho_pi.h keccak_types.h
	$(CC) $(CFLAGS) -c rho_pi.c

chi.o: chi.c chi.h keccak_types.h
	$(CC) $(CFLAGS) -c chi.c

iota.o: iota.c iota.h keccak_types.h
	$(CC) $(CFLAGS) -c iota.c

variant_wrappers.o: variant_wrappers.c variant_wrappers.h keccak_types.h \
                    theta.h rho_pi.h chi.h iota.h
	$(CC) $(CFLAGS) -c variant_wrappers.c

keccak_f_variant.o: keccak_f_variant.c keccak_f_variant.h keccak_types.h \
                    seed_generator.h randomization.h variant_wrappers.h
	$(CC) $(CFLAGS) -c keccak_f_variant.c

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(OBJS) $(LIB)
	@echo "✓ Clean complete"

# Rebuild from scratch
rebuild: clean all

# Install library (optional - adjust paths as needed)
install: $(LIB)
	@echo "Installing library to /usr/local/lib..."
	cp $(LIB) /usr/local/lib/
	@echo "Installing headers to /usr/local/include/keccak_variant/..."
	mkdir -p /usr/local/include/keccak_variant
	cp *.h /usr/local/include/keccak_variant/
	@echo "✓ Installation complete"

# Uninstall library
uninstall:
	@echo "Uninstalling library..."
	rm -f /usr/local/lib/$(LIB)
	rm -rf /usr/local/include/keccak_variant
	@echo "✓ Uninstall complete"

# Print compilation info
info:
	@echo "Keccak-f Variant Core Library"
	@echo "=============================="
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Objects: $(OBJS)"
	@echo "Library: $(LIB)"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build library"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make rebuild  - Clean and rebuild"
	@echo "  make install  - Install library and headers"
	@echo "  make uninstall- Remove installed files"
	@echo "  make info     - Show this information"

.PHONY: all clean rebuild install uninstall info
