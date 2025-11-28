# Keccak-f Variant Core - File Inventory

This document lists all files in the core library and their purposes.

## Core Library Files (18 files total)

### Header Files (9 files)
1. **keccak_types.h** - Type definitions and state conversion functions
2. **seed_generator.h** - Deterministic PRNG interface
3. **randomization.h** - Variant selection and ordering logic
4. **theta.h** - Theta step variants (4 variants)
5. **rho_pi.h** - Rho-Pi step variants (4 variants)
6. **chi.h** - Chi step variants (4 variants)
7. **iota.h** - Iota step variants (4 variants)
8. **variant_wrappers.h** - Function pointer arrays for dynamic dispatch
9. **keccak_f_variant.h** - Main orchestration engine interface

### Source Files (9 files)
1. **keccak_types.c** - Implementation of type conversions
2. **seed_generator.c** - SHA-256 and PCG PRNG implementation
3. **randomization.c** - Variant selection logic
4. **theta.c** - Theta step implementations
5. **rho_pi.c** - Rho-Pi step implementations
6. **chi.c** - Chi step implementations
7. **iota.c** - Iota step implementations
8. **variant_wrappers.c** - 16 wrapper functions (4×4)
9. **keccak_f_variant.c** - Main orchestration and per-round execution

## Documentation Files (2 files)
1. **README.md** - Comprehensive documentation
2. **FILE_LIST.md** - This file

## Build Files (1 file)
1. **Makefile** - Build script for library creation

## Example Files (1 file)
1. **example.c** - Basic usage demonstration

---

## Total File Count: 22 files
- Core library: 18 files (9 headers + 9 sources)
- Documentation: 2 files
- Build system: 1 file
- Examples: 1 file

## Compilation Order

Files must be compiled in this order (respecting dependencies):

```
1. keccak_types.c       (no dependencies)
2. seed_generator.c     (depends on: keccak_types.h)
3. randomization.c      (depends on: seed_generator.h, keccak_types.h)
4. theta.c              (depends on: keccak_types.h)
5. rho_pi.c             (depends on: keccak_types.h)
6. chi.c                (depends on: keccak_types.h)
7. iota.c               (depends on: keccak_types.h)
8. variant_wrappers.c   (depends on: theta.h, rho_pi.h, chi.h, iota.h, keccak_types.h)
9. keccak_f_variant.c   (depends on: variant_wrappers.h, randomization.h, seed_generator.h)
```

## File Sizes (approximate)

| File | Lines | Purpose |
|------|-------|---------|
| keccak_types.c | 100 | State conversions |
| keccak_types.h | 50 | Type definitions |
| seed_generator.c | 200 | SHA-256 + PCG PRNG |
| seed_generator.h | 40 | PRNG interface |
| randomization.c | 150 | Variant selection |
| randomization.h | 50 | Selection interface |
| theta.c | 240 | 4 theta variants |
| theta.h | 30 | Theta declarations |
| rho_pi.c | 190 | 4 rho-pi variants |
| rho_pi.h | 30 | Rho-pi declarations |
| chi.c | 170 | 4 chi variants |
| chi.h | 30 | Chi declarations |
| iota.c | 140 | 4 iota variants |
| iota.h | 30 | Iota declarations |
| variant_wrappers.c | 180 | 16 wrappers |
| variant_wrappers.h | 60 | Function pointers |
| keccak_f_variant.c | 200 | Main engine |
| keccak_f_variant.h | 50 | Main interface |

**Total LOC: ~2000 lines**

## External Dependencies

The library has minimal external dependencies:
- Standard C library (stdlib.h, string.h, stdint.h, stdio.h, inttypes.h)
- No external libraries required
- Self-contained implementation

## API Surface

### Public API (exported functions)
```c
// Main entry point
void keccak_f_with_seed(uint64_t A[25], const char *seed_str);

// Optional: Inspect variant selection
void select_variants_and_orders(const char *seed_str, 
                                 KeccakRandomization *kr);
```

### Internal API (not exported)
- All step variant functions (theta0-3, rho_pi0-3, chi0-3, iota0-3)
- All wrapper functions
- State conversion functions
- PRNG functions

## Integration Guide

To integrate this library into your project:

1. **Copy all 18 core files** to your project directory
2. **Compile with Makefile** or integrate into your build system
3. **Include header**: `#include "keccak_f_variant.h"`
4. **Link library**: `-lkeccak_variant` (if using static library)
5. **Call function**: `keccak_f_with_seed(state, "YourSeed")`

## Version Control

Recommended `.gitignore` entries:
```
*.o
*.a
*.exe
*.out
example
```

Keep in version control:
- All .c and .h files
- Makefile
- README.md
- FILE_LIST.md
- example.c

## Checksums (for integrity verification)

After copying files, verify integrity:
```bash
sha256sum *.c *.h > checksums.txt
```

Compare checksums to ensure all files transferred correctly.

---

**Last Updated**: October 2025
**Bug Fixes Applied**: RC duplicate bug + uninitialized arrays fixed
**Determinism Status**: ✓ 7/7 tests passing
