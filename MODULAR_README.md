# SHA3-256 Keccak - Modular Implementation

## 📁 Project Structure

This is a clean, modular implementation of SHA3-256 Keccak with seed-based randomization. Each component is organized into separate files for better maintainability and understanding.

### File Organization

```
Modular Implementation Files:
├── keccak_types.h/c          - Common types, constants, and utilities
├── seed_generator.h/c        - SHA-256 seed generation
├── randomization.h/c         - Step sequence randomization (128-bit RNG)
├── theta.h/c                 - Theta transformation step
├── rho_pi.h/c                - Rho-Pi transformation step
├── chi.h/c                   - Chi transformation step
├── iota.h/c                  - Iota transformation step
├── sha3_keccak_modular.h/c   - Main SHA3-256 integration
├── demo_modular.c            - Demo program
├── test_modular.c            - Test program
└── Makefile_modular          - Build configuration
```

## 🏗️ Architecture

### Component Responsibilities

#### 1. **keccak_types** (Types & Constants)
- Defines `keccak_state` type (5×5 array of 64-bit lanes)
- `StepType` enumeration
- Keccak round constants (RC[0..23])
- Rotation offsets and Pi mappings
- State conversion utilities

#### 2. **seed_generator** (SHA-256)
- Generates deterministic 32-byte seeds
- Full SHA-256 implementation
- Used to create randomization seed from input

#### 3. **randomization** (RNG & Sequence)
- SplitMix128 PRNG (128-bit state)
- Fisher-Yates shuffle algorithm
- Generates proper 24-round structure
- Each round: permutation of 4 step types

#### 4. **theta** (Diffusion)
- Column parity calculation
- XOR with neighboring columns
- Provides bit diffusion across state

#### 5. **rho_pi** (Rotation & Permutation)
- Lane rotation (Rho)
- Lane permutation (Pi)
- Combined for efficiency

#### 6. **chi** (Non-linearity)
- Only non-linear transformation
- Row-wise mixing
- Critical for cryptographic strength

#### 7. **iota** (Symmetry Breaking)
- XORs round constant with state[0][0]
- Uses RC[round] for proper sequence
- Prevents structural symmetries

#### 8. **sha3_keccak_modular** (Integration)
- Orchestrates all components
- Implements absorption/squeezing
- Padding logic
- Main `sha3_256()` function

## 🔧 Building

### Using Makefile

```bash
# Windows (PowerShell/CMD)
make -f Makefile_modular

# Linux/Mac
make -f Makefile_modular
```

### Manual Compilation

```bash
# Compile all object files
gcc -Wall -O2 -c keccak_types.c
gcc -Wall -O2 -c seed_generator.c
gcc -Wall -O2 -c randomization.c
gcc -Wall -O2 -c theta.c
gcc -Wall -O2 -c rho_pi.c
gcc -Wall -O2 -c chi.c
gcc -Wall -O2 -c iota.c
gcc -Wall -O2 -c sha3_keccak_modular.c

# Build demo
gcc -Wall -O2 -c demo_modular.c
gcc -o demo_modular demo_modular.o sha3_keccak_modular.o keccak_types.o seed_generator.o randomization.o theta.o rho_pi.o chi.o iota.o

# Build test
gcc -Wall -O2 -c test_modular.c
gcc -o test_modular test_modular.o sha3_keccak_modular.o keccak_types.o seed_generator.o randomization.o theta.o rho_pi.o chi.o iota.o
```

## 🚀 Usage

### Running Demo

```bash
./demo_modular          # Linux/Mac
.\demo_modular.exe      # Windows
```

### Running Tests

```bash
./test_modular          # Linux/Mac
.\test_modular.exe      # Windows
```

### In Your Code

```c
#include "sha3_keccak_modular.h"

uint8_t hash[32];
const char* message = "Hello, Modular World!";

// Compute hash (0 = no details, 1 = show steps)
sha3_256((uint8_t*)message, strlen(message), hash, 0);

// Print hash
for (int i = 0; i < 32; i++) {
    printf("%02x", hash[i]);
}
```

## 🎯 Key Features

### Modular Design Benefits

1. **Clean Separation**: Each transformation in its own file
2. **Easy Understanding**: Small, focused files (50-100 lines each)
3. **Simple Testing**: Can test each step independently
4. **Easy Modification**: Change one step without affecting others
5. **Better Organization**: Clear dependencies between components

### Cryptographic Properties

- ✓ **Proper Structure**: 24 rounds, 4 steps per round
- ✓ **All Steps Present**: Each round has THETA, RHO-PI, CHI, IOTA exactly once
- ✓ **Correct RC Sequence**: Uses RC[0..23] in order
- ✓ **No Patterns**: Different permutation per round
- ✓ **128-bit RNG**: Preserves full seed entropy
- ✓ **Deterministic**: Same input always produces same output

## 📊 Code Size Comparison

| Component | Lines of Code | Purpose |
|-----------|--------------|---------|
| keccak_types | ~80 | Constants & utilities |
| seed_generator | ~120 | SHA-256 implementation |
| randomization | ~100 | RNG & sequence generation |
| theta | ~60 | Theta step |
| rho_pi | ~50 | Rho-Pi step |
| chi | ~50 | Chi step |
| iota | ~35 | Iota step |
| sha3_keccak_modular | ~250 | Main integration |
| **Total Core** | **~745** | All components |

**vs Original Single File**: ~800 lines

The modular version has slightly more lines due to separate headers, but each file is much smaller and easier to understand!

## 🔍 Understanding the Flow

### Data Flow

```
Input → SHA-256 → Seed (32 bytes)
                    ↓
              Randomization → Step Sequence (96 steps)
                                      ↓
         ┌────────────────────────────┘
         ↓
    Keccak-f[1600] (24 rounds)
         │
         ├─► Round 0: [shuffled: THETA, RHO-PI, CHI, IOTA]
         ├─► Round 1: [shuffled: THETA, RHO-PI, CHI, IOTA]
         ├─► ...
         └─► Round 23: [shuffled: THETA, RHO-PI, CHI, IOTA]
                              ↓
                         Output Hash (32 bytes)
```

### Execution Flow

```c
// 1. Generate seed from input
sha256_hash(input, input_len, seed);

// 2. Create randomized sequence
generate_step_sequence(seed, sequence, details);

// 3. Initialize state
memset(state, 0, sizeof(state));

// 4. Absorb input blocks
while (has_more_blocks) {
    absorb_block(state, block, details);
    keccakf(state, details, sequence);  // ← Uses all step modules
}

// 5. Squeeze output
extract_hash(state, output);
```

## 🧪 Testing

The `test_modular` program verifies:

1. **Determinism**: Same input → same output (always)
2. **Avalanche Effect**: 1-bit input change → ~50% output change
3. **Structure**: Proper round/step organization

Expected test results:
- ✓ Determinism: All runs produce identical hashes
- ✓ Avalanche: 40-60% bit differences for similar inputs

## 📚 Dependencies Between Files

```
sha3_keccak_modular.c
    ├── keccak_types.h (types, constants)
    ├── seed_generator.h (SHA-256)
    ├── randomization.h (sequence generation)
    ├── theta.h (step 1)
    ├── rho_pi.h (step 2)
    ├── chi.h (step 3)
    └── iota.h (step 4)

Each step module:
    └── keccak_types.h (shared types)

randomization.c:
    └── keccak_types.h (StepType)

All .c files: Include their own .h file
```

## 🎓 Learning Path

**For students/learners**, read files in this order:

1. `keccak_types.h/c` - Understand basic structures
2. `theta.c` - Simplest transformation (linear XOR)
3. `rho_pi.c` - Rotation and permutation
4. `chi.c` - Non-linear transformation
5. `iota.c` - Round constant application
6. `seed_generator.c` - SHA-256 basics
7. `randomization.c` - RNG and Fisher-Yates
8. `sha3_keccak_modular.c` - How everything connects

## 🔬 Advantages of This Structure

### For Research
- Easy to modify individual steps
- Can replace RNG with different algorithm
- Can test alternative transformation orders
- Clear separation for analysis

### For Education
- Each file teaches one concept
- No overwhelming single large file
- Easy to add comments/documentation per step
- Can compile steps independently for testing

### For Development
- Parallel development possible
- Easy to add new step variants
- Simple to optimize individual steps
- Clear interfaces between components

## 📝 Notes

- All steps maintain the same interface for easy swapping
- Constant data is shared in `keccak_types.c`
- RNG state is encapsulated in `randomization.c`
- Main file only orchestrates, doesn't implement steps

## 🎯 Comparison: Monolithic vs Modular

| Aspect | Original (Single File) | Modular (Multiple Files) |
|--------|----------------------|-------------------------|
| **File Size** | ~800 lines | ~100 lines per file |
| **Readability** | Medium | High |
| **Testability** | Hard | Easy |
| **Modification** | Risky | Safe |
| **Learning Curve** | Steep | Gentle |
| **Compilation** | Fast (1 file) | Slightly slower (many files) |
| **Maintenance** | Difficult | Easy |

---

**Authors**: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman  
**Version**: 3.0 - Modular Architecture  
**Date**: October 16, 2025
