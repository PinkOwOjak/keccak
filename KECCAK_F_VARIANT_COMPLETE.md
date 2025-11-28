# Keccak-f[1600] Variant Randomization System

## Date: October 16, 2025

This document describes the new per-round randomization system for Keccak-f[1600] with variant selection.

---

## Overview

The new randomization system provides:
- **Per-round order randomization**: Each of 24 rounds has a different permutation of {THETA, RHO-PI, CHI, IOTA}
- **Per-type variant selection**: Each step type independently selects one of 4 variants (0-3)
- **Deterministic from SHA-256 seed**: Same input → same SHA-256 → same execution plan
- **Massive configuration space**: 24^24 × (4^4)^24 possible configurations

---

## Key Design Features

### 1. Function-Based Architecture

**Entry Point**:
```c
void keccak_f_variant(uint64_t A[25], const uint8_t sha256_seed[32]);
```

- Input: 25-element 1D array (linearized 5×5 state, y*5 + x layout)
- Seed: 32-byte SHA-256 hash of the message (computed by caller)
- Output: Transformed state in-place

### 2. Function Pointer Tables

```c
typedef void (*theta_fn)(uint64_t A[25]);
typedef void (*rhopi_fn)(uint64_t A[25]);
typedef void (*chi_fn)(uint64_t A[25]);
typedef void (*iota_fn)(uint64_t A[25], uint64_t rc);

extern theta_fn THETA[4];  // theta0..theta3
extern rhopi_fn RHOPI[4];  // rhopi0..rhopi3
extern chi_fn   CHI[4];    // chi0..chi3
extern iota_fn  IOTA[4];   // iota0..iota3
extern const uint64_t RC[24]; // standard round constants
```

### 3. Randomization Algorithm

For each round r ∈ [0..23]:

#### Step 1: Order Selection
```c
StepType order[4];
uint64_t rv_order = rnd64(&s0, &s1);
perm4_from_uint(rv_order, order);  // Maps v % 24 to one of 24 permutations
```

Uses **Lehmer code** to map a single 64-bit value to one of the 24 permutations of 4 items.

#### Step 2: Variant Selection
```c
uint64_t rv_vars = rnd64(&s0, &s1);
theta_idx = (rv_vars >> 0) & 0x3;  // Bits 0-1
rhopi_idx = (rv_vars >> 2) & 0x3;  // Bits 2-3
chi_idx   = (rv_vars >> 4) & 0x3;  // Bits 4-5
iota_idx  = (rv_vars >> 6) & 0x3;  // Bits 6-7
```

Extracts 2 bits per step type from a single 64-bit random value.

#### Step 3: Execution
```c
apply_step(order[0], A, theta_idx, rhopi_idx, chi_idx, iota_idx, r);
apply_step(order[1], A, theta_idx, rhopi_idx, chi_idx, iota_idx, r);
apply_step(order[2], A, theta_idx, rhopi_idx, chi_idx, iota_idx, r);
apply_step(order[3], A, theta_idx, rhopi_idx, chi_idx, iota_idx, r);
```

Executes the 4 steps in the chosen order with the selected variants.

---

## PRNG System

### Splitmix64 PRNG

```c
static inline uint64_t splitmix64(uint64_t *s) {
    uint64_t z = (*s += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
```

Properties:
- Fast, simple, high-quality
- Full 64-bit state and output
- No dynamic allocation

### Seed Initialization

```c
static inline void init_prng_from_sha256(const uint8_t seed32[32], 
                                         uint64_t *s0, uint64_t *s1) {
    uint64_t lo=0, hi=0;
    for (int i=0; i<8; i++)  lo |= (uint64_t)seed32[i]     << (8*i);
    for (int i=0; i<8; i++)  hi |= (uint64_t)seed32[8+i]   << (8*i);
    *s0 = lo ^ 0x243F6A8885A308D3ULL;  // Mix with Pi digits
    *s1 = hi ^ 0x13198A2E03707344ULL;  // Mix with Pi digits
}
```

Extracts two 64-bit seeds from the 32-byte SHA-256 digest:
- First 8 bytes → s0
- Next 8 bytes → s1
- Mixed with constants (digits of π) for better distribution

### Dual-Stream Mixing

```c
static inline uint64_t rnd64(uint64_t *s0, uint64_t *s1) {
    uint64_t a = splitmix64(s0);
    uint64_t b = splitmix64(s1);
    uint64_t x = a ^ (b + 0x9e3779b97f4a7c15ULL);
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    return x;
}
```

Combines two splitmix64 streams for enhanced randomness:
- Advances both streams independently
- XORs outputs with mixing
- Additional scrambling pass

---

## Permutation Generation

### Lehmer Code Algorithm

Maps a value v ∈ [0..23] to one of the 24 permutations of {0,1,2,3}:

```c
static inline void perm4_from_uint(uint64_t v, StepType out[4]) {
    int pool[4] = {0, 1, 2, 3};
    int fact[4] = {6, 2, 1, 1}; /* 3!, 2!, 1!, 1! */
    v %= 24;

    for (int k=0; k<4; k++) {
        int idx = (k<3) ? (int)(v / fact[k]) : 0;
        if (k<3) v %= fact[k];
        out[k] = (StepType)pool[idx];
        for (int m=idx; m<3-k; m++) pool[m] = pool[m+1]; /* remove */
    }
}
```

**Example**: v=15 → [2,3,0,1]
- Factoradic representation: 15 = 2×3! + 1×2! + 0×1!
- Position 0: index 2 from [0,1,2,3] → choose 2, pool=[0,1,3]
- Position 1: index 1 from [0,1,3] → choose 1, pool=[0,3]
- Position 2: index 0 from [0,3] → choose 0, pool=[3]
- Position 3: index 0 from [3] → choose 3

---

## Wrapper System

### Purpose

Adapts between two representations:
- **Step functions**: Use 2D state `keccak_state[5][5]`
- **keccak_f_variant**: Uses 1D array `uint64_t A[25]`

### Implementation

Each wrapper function:
1. Converts 1D → 2D: `state_1d_to_2d_local(A, state)`
2. Calls the step variant: `theta_step(state, 0)`
3. Converts 2D → 1D: `state_2d_to_1d_local(state, A)`

**Example** (Theta wrapper):
```c
static void theta0_wrapper(uint64_t A[25]) {
    keccak_state state;
    state_1d_to_2d_local(A, state);
    theta_step(state, 0);  // show_details = 0
    state_2d_to_1d_local(state, A);
}
```

### Function Tables

```c
theta_fn THETA[4] = {
    theta0_wrapper,  // Original
    theta1_wrapper,  // Variant 1
    theta2_wrapper,  // Variant 2
    theta3_wrapper   // Variant 3
};

rhopi_fn RHOPI[4] = {
    rhopi0_wrapper, rhopi1_wrapper, rhopi2_wrapper, rhopi3_wrapper
};

chi_fn CHI[4] = {
    chi0_wrapper, chi1_wrapper, chi2_wrapper, chi3_wrapper
};

iota_fn IOTA[4] = {
    iota0_wrapper, iota1_wrapper, iota2_wrapper, iota3_wrapper
};
```

---

## File Structure

### Core Implementation
- **keccak_f_variant.h/c** - Main randomization engine
- **variant_wrappers.h/c** - Function pointer tables and wrappers

### Step Implementations
- **theta.h/c** - 4 theta variants
- **rho_pi.h/c** - 4 rho-pi variants
- **chi.h/c** - 4 chi variants
- **iota.h/c** - 4 iota variants

### Support
- **keccak_types.h/c** - Common types and constants
- **seed_generator.h/c** - SHA-256 implementation

### Testing
- **test_keccak_f_variant.c** - Demonstration and testing program

---

## Compilation

```bash
# Compile core files
gcc -c -Wall -O2 keccak_types.c seed_generator.c

# Compile step variants
gcc -c -Wall -O2 theta.c rho_pi.c chi.c iota.c

# Compile randomization system
gcc -c -Wall -O2 keccak_f_variant.c variant_wrappers.c

# Build test program
gcc -o test_keccak_f_variant.exe test_keccak_f_variant.c \
    keccak_f_variant.o variant_wrappers.o \
    keccak_types.o seed_generator.o \
    theta.o rho_pi.o chi.o iota.o \
    -Wall -O2
```

---

## Test Results

```
Test 1: Message = "Hello, World!"
SHA-256 seed: dffd6021bb2bd5b0af676290809ec3a53191dd81c7f70a4b28688a362182986f
Initial state: A[0]=123456789abcdef0 A[1]=fedcba9876543210 A[2]=0000000000000000...
After keccak_f_variant: A[0]=23767f59d572f340 A[1]=7720d0dd212ea7f3 A[2]=f3bf4b674901e079...

Test 2: Message = "Hello, World?"
SHA-256 seed: f16c3bb0532537acd5b2e418f2b1235b29181e35cffee7cc29d84de4a1d62e4d
Initial state: A[0]=123456789abcdef0 A[1]=fedcba9876543210 A[2]=0000000000000000...
After keccak_f_variant: A[0]=b8317029cde690ec A[1]=5de9db1d01f839d6 A[2]=ddcc4960e773e627...

✓ PASS: Determinism verified - same seed produces same result
✓ PASS: Test1 and Test2 produce different results (different messages)
```

---

## Properties

### Determinism
✅ Same input → same SHA-256 → same PRNG sequence → same execution plan

### Completeness
✅ All 4 steps executed in every round
✅ Each step type uses exactly one variant per round
✅ Standard RC[r] constants still used for symmetry breaking

### Configuration Space

**Per Round**:
- Order permutations: 24 (4! = 24)
- Variant combinations: 256 (4^4 = 256)
- Total per round: 24 × 256 = 6,144

**Across 24 Rounds**:
- Order configurations: 24^24 ≈ 1.3 × 10^33
- Variant configurations: 256^24 ≈ 4.7 × 10^57
- **Total: 6,144^24 ≈ 6.0 × 10^89 configurations**

### Performance
- No dynamic allocation
- Minimal overhead (PRNG + wrapper conversions)
- Fast permutation generation (Lehmer code)
- Inline functions for speed

---

## Advantages Over Previous System

### Old System (Fisher-Yates)
- Generated full 96-step sequence upfront
- Position-based randomization only
- More memory usage (96-element array)

### New System (Per-Round Variant)
- On-the-fly generation per round
- Both order AND variant randomization
- Less memory (4-element array per round)
- Cleaner separation: type vs variant
- More flexible: easy to add more variants

---

## Usage Example

```c
#include "keccak_f_variant.h"
#include "seed_generator.h"

// 1. Compute SHA-256 seed from message
const char* message = "Hello, World!";
uint8_t seed[32];
sha256_hash((const uint8_t*)message, strlen(message), seed);

// 2. Initialize state
uint64_t state[25];
memset(state, 0, sizeof(state));
// ... absorb input data into state ...

// 3. Apply randomized Keccak-f
keccak_f_variant(state, seed);

// 4. Extract output
// ... squeeze output from state ...
```

---

## Future Enhancements

Possible extensions:
- Add more variants per step type (8 or 16 variants)
- Parameterize number of rounds
- Add verbose mode for debugging
- Performance optimizations (SIMD, parallel execution)
- Security analysis and proofs

---

## Conclusion

The new per-round randomization system provides:
- ✅ **Deterministic** execution from SHA-256 seed
- ✅ **Flexible** variant selection (4 per type, 16 total)
- ✅ **Efficient** implementation (no dynamic allocation)
- ✅ **Massive** configuration space (10^89 possibilities)
- ✅ **Clean** API and architecture
- ✅ **Tested** and verified

**Status**: ✅ **FULLY IMPLEMENTED AND TESTED**
