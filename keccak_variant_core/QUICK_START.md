# Keccak-f Variant Core - Quick Reference

## Essential Files Only (Minimum Set)

If you only need the **minimum working set**, you need these **18 files**:

### Headers (9 files) - REQUIRED
```
✓ keccak_types.h
✓ seed_generator.h
✓ randomization.h
✓ theta.h
✓ rho_pi.h
✓ chi.h
✓ iota.h
✓ variant_wrappers.h
✓ keccak_f_variant.h
```

### Sources (9 files) - REQUIRED
```
✓ keccak_types.c
✓ seed_generator.c
✓ randomization.c
✓ theta.c
✓ rho_pi.c
✓ chi.c
✓ iota.c
✓ variant_wrappers.c
✓ keccak_f_variant.c
```

## Optional Files

### Pre-compiled Library (faster integration)
```
○ libkeccak_variant.a    - Link this instead of compiling sources
```

### Documentation (helpful but not required)
```
○ README.md              - Detailed documentation
○ FILE_LIST.md           - File inventory
```

### Build System (convenient but not required)
```
○ Makefile               - Automated build
```

### Example Code (reference only)
```
○ example.c              - Usage demonstration
```

## Three Ways to Use

### 1. Use Pre-compiled Library (FASTEST)
```bash
# Just copy these 3 items:
libkeccak_variant.a
keccak_f_variant.h
(all other .h files - needed for header dependencies)

# Compile your code:
gcc -O2 myapp.c -L. -lkeccak_variant -o myapp
```

### 2. Compile from Source (FLEXIBLE)
```bash
# Copy all 18 source files (.c and .h)
# Compile in your build system:
gcc -O2 -c keccak_types.c seed_generator.c randomization.c \
    theta.c rho_pi.c chi.c iota.c variant_wrappers.c keccak_f_variant.c

# Link with your app:
gcc -O2 myapp.c *.o -o myapp
```

### 3. Copy Entire Directory (EASIEST)
```bash
# Copy the entire keccak_variant_core/ folder
cp -r keccak_variant_core/ /your/project/

# Include in your code:
#include "keccak_variant_core/keccak_f_variant.h"
```

## Minimal Code Example

```c
#include <stdint.h>
#include "keccak_f_variant.h"

int main(void) {
    uint64_t state[25] = {0};
    state[0] = 0x0123456789ABCDEF;
    
    keccak_f_with_seed(state, "MyApplicationSeed");
    
    // state[0] is now 0x162a8cb679dc8fe3
    return 0;
}
```

## Dependencies

External dependencies: **NONE**
- Only requires standard C library (stdlib, string, stdint, stdio, inttypes)
- No OpenSSL, no external crypto libraries
- 100% self-contained

## File Sizes

| Item | Size |
|------|------|
| All 18 source files | ~2000 lines, ~80 KB |
| libkeccak_variant.a | ~150 KB |
| Compiled executable | ~200 KB |

## Compilation Commands

### Quick compile (one command):
```bash
gcc -O2 -Wall myapp.c keccak_types.c seed_generator.c randomization.c \
    theta.c rho_pi.c chi.c iota.c variant_wrappers.c keccak_f_variant.c \
    -o myapp
```

### With static library:
```bash
# Build library once:
gcc -O2 -Wall -c *.c
ar rcs libkeccak_variant.a *.o

# Use library:
gcc -O2 -Wall myapp.c -L. -lkeccak_variant -o myapp
```

## API Summary

### Main Function
```c
void keccak_f_with_seed(uint64_t A[25], const char *seed_str);
```
- **Input**: 1D state array (25 lanes) + seed string
- **Output**: Modified state array (in-place)
- **Side effects**: None (pure function)
- **Thread safety**: Reentrant (uses only stack)

### Alternative (if you have pre-computed SHA-256 hash):
```c
void keccak_f_variant(uint64_t A[25], const uint8_t sha256_seed[32]);
```

## Common Questions

**Q: Which files do I need?**
A: The 18 core files (9 .h + 9 .c) OR libkeccak_variant.a + headers

**Q: Can I use this in commercial projects?**
A: Check license (add license terms to README.md)

**Q: Is it thread-safe?**
A: Yes - all operations use stack memory, no global state

**Q: Can I use different optimization levels?**
A: Yes - tested with -O0, -O2, -O3

**Q: What if I need different Keccak parameters?**
A: Current implementation is Keccak-f[1600] only (SHA-3 standard)

## Verification

To verify the library works:
```bash
cd keccak_variant_core
./example.exe
```

Expected output:
```
✓ PASS: Same seed produces identical output
```

## Support

For issues:
1. Check README.md for detailed documentation
2. Review example.c for usage patterns
3. Verify all 18 core files are present
4. Try compiling with -O0 for debugging

---

**Remember**: You only need the **18 core files** (.c + .h) to integrate this into any project!
