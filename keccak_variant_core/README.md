# Keccak-f[1600] Variant Implementation - Core Files

This directory contains the **core implementation** of the Keccak-f[1600] permutation with **16 step variants** and **per-round randomization**.

## Overview

This implementation provides a randomized Keccak-f permutation where:
- Each of the 4 step types (θ, ρπ, χ, ι) has **4 variants** (16 total)
- Variants are selected **per-round** using a deterministic PRNG seeded with a string
- Step execution order is also randomized per-round (24! possible orders)

## Core Files

### Type Definitions & Utilities
- **keccak_types.h / keccak_types.c** - Core data types and state conversion functions
  - `keccak_state`: 5×5 state array (2D representation)
  - Conversion between 1D (A[25]) and 2D (state[5][5]) representations
  - ROTLEFT macro for bit rotation

### Randomization Engine
- **seed_generator.h / seed_generator.c** - Deterministic PRNG for variant selection
  - SHA-256 based seed generation
  - 32-bit PCG random number generator
  - Deterministic: same seed → same sequence

- **randomization.h / randomization.c** - Variant and order selection logic
  - Per-round variant selection (which θ/ρπ/χ/ι variant to use)
  - Per-round step order randomization (θρπχι → any permutation)
  - Stores selections for all 24 rounds

### Step Implementations (4 variants each)

#### **theta.h / theta.c** - θ (Theta) Step Variants
- `theta_step()` (θ0): Standard Keccak theta
- `theta1_step()`: Swapped parity neighbors
- `theta2_step()`: Modified rotation amount
- `theta3_step()`: Column reindexing

#### **rho_pi.h / rho_pi.c** - ρπ (Rho-Pi) Step Variants
- `rho_pi_step()` (ρπ0): Standard Keccak rho-pi
- `rho_pi1_step()`: Perturbed rotation offsets
- `rho_pi2_step()`: Alternative permutation
- `rho_pi3_step()`: Snake permutation

#### **chi.h / chi.c** - χ (Chi) Step Variants
- `chi_step()` (χ0): Standard Keccak chi
- `chi1_step()`: Pre-rotate input by +1
- `chi2_step()`: Pre-rotate input by +2
- `chi3_step()`: Post-rotate output by +1

#### **iota.h / iota.c** - ι (Iota) Step Variants
- `iota_step()` (ι0): Standard Keccak iota
- `iota1_step()`: Alternative lane selection (round-dependent)
- `iota2_step()`: Modified round constant (bit-reversed)
- `iota3_step()`: Combined alternative lane + modified RC

### Wrapper & Orchestration
- **variant_wrappers.h / variant_wrappers.c** - Bridge between 1D and 2D representations
  - 16 wrapper functions (4 per step type)
  - Convert 1D array → 2D state → call variant → convert back
  - Function pointer arrays for dynamic dispatch

- **keccak_f_variant.h / keccak_f_variant.c** - Main orchestration engine
  - `keccak_f_with_seed()`: Main entry point
  - Per-round variant selection and step execution
  - Applies randomized order to each round

## Compilation

### Basic Compilation
```bash
gcc -O2 -Wall -c keccak_types.c seed_generator.c randomization.c \
    theta.c rho_pi.c chi.c iota.c variant_wrappers.c keccak_f_variant.c
```

### Create Static Library
```bash
ar rcs libkeccak_variant.a keccak_types.o seed_generator.o randomization.o \
    theta.o rho_pi.o chi.o iota.o variant_wrappers.o keccak_f_variant.o
```

### Link with Your Application
```bash
gcc -O2 -Wall -o myapp myapp.c -L. -lkeccak_variant
```

## Usage Example

```c
#include <stdio.h>
#include <string.h>
#include "keccak_f_variant.h"

int main(void) {
    // Initialize state (1D array, 25 lanes)
    uint64_t state[25] = {0};
    state[0] = 0x0123456789ABCDEF;
    
    // Apply Keccak-f with seed
    const char *seed = "MyApplicationSeed";
    keccak_f_with_seed(state, seed);
    
    // State is now permuted
    printf("Result: 0x%016" PRIx64 "\n", state[0]);
    return 0;
}
```

## Key Features

### ✅ Determinism (FIXED)
Both bugs causing non-determinism have been fixed:
1. **RC duplicate bug**: Iota wrappers now pass round directly instead of reverse-engineering from RC values
2. **Uninitialized arrays**: All local arrays properly initialized with `= {0}`

### ✅ Variant Diversity
- 16 mathematically distinct step implementations
- Variants preserve cryptographic mixing properties
- 24 different step orders per seed

### ✅ Reproducibility
- Same seed always produces same variant selection
- Same input + seed → same output (100% deterministic)
- Tested with 200+ deterministic operations

## Architecture

```
Application
    ↓
keccak_f_with_seed(state[25], seed)
    ↓
seed_generator → PCG PRNG → randomization
    ↓
For each of 24 rounds:
    - Select variants: θ_i, ρπ_j, χ_k, ι_m
    - Select order: permutation of [0,1,2,3]
    - Apply steps via wrappers:
        wrapper(state[25]) → 2D conversion → variant(state[5][5]) → 1D conversion
```

## File Dependencies

```
keccak_types.h ─┬─→ theta.h ──────┬─→ variant_wrappers.h ─→ keccak_f_variant.h
                ├─→ rho_pi.h ─────┤
                ├─→ chi.h ────────┤
                └─→ iota.h ───────┘
                
seed_generator.h ─→ randomization.h ─→ keccak_f_variant.h
```

## Testing

See parent directory for test files:
- `test_thorough_determinism.c` - Comprehensive determinism validation (7 tests)
- `test_variant_selection.c` - Verify variant selection for different seeds
- `test_keccak_f_variant.c` - Basic functionality test

All tests pass with **7/7** determinism verification ✓

## Version Information

- **Implementation**: Keccak-f[1600] with 16 step variants
- **State size**: 1600 bits (25 × 64-bit lanes)
- **Rounds**: 24
- **Variants per step**: 4 (theta, rho-pi, chi, iota)
- **Total variants**: 16
- **Bug fixes applied**: October 2025 (RC duplicate + uninitialized arrays)

## License

(Add your license information here)

## References

- Keccak specification: https://keccak.team/keccak.html
- SHA-3 Standard (FIPS 202): https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.202.pdf
