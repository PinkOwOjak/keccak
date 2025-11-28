# SHA3-256 Keccak - Modular File Structure

## 📂 Complete File Organization

```
keccak/
│
├── 📋 CORE TYPE DEFINITIONS
│   ├── keccak_types.h          # Header: types, constants, macros
│   └── keccak_types.c          # Implementation: state utilities
│
├── 🎲 RANDOMIZATION MODULE
│   ├── seed_generator.h        # Header: SHA-256 seed function
│   ├── seed_generator.c        # Implementation: SHA-256 algorithm
│   ├── randomization.h         # Header: RNG & sequence generation
│   └── randomization.c         # Implementation: SplitMix128, Fisher-Yates
│
├── 🔄 TRANSFORMATION STEPS (4 files)
│   ├── theta.h / theta.c       # Column diffusion
│   ├── rho_pi.h / rho_pi.c     # Rotation & permutation
│   ├── chi.h / chi.c           # Non-linear mixing
│   └── iota.h / iota.c         # Symmetry breaking
│
├── 🔗 MAIN INTEGRATION
│   ├── sha3_keccak_modular.h   # Public API
│   └── sha3_keccak_modular.c   # Main hash function
│
├── 🎯 DEMO & TEST PROGRAMS
│   ├── demo_modular.c          # Demo program
│   └── test_modular.c          # Test suite
│
├── 🔨 BUILD SYSTEM
│   └── Makefile_modular        # Compilation rules
│
└── 📚 DOCUMENTATION
    ├── MODULAR_README.md       # This modular guide
    ├── STRUCTURE_IMPROVEMENTS.md
    └── RANDOMIZATION_EXPLAINED.md
```

## 🔍 Dependency Graph

```
sha3_keccak_modular.c
    ├── depends on → keccak_types.h
    ├── depends on → seed_generator.h
    ├── depends on → randomization.h
    └── depends on → [theta.h, rho_pi.h, chi.h, iota.h]

randomization.c
    └── depends on → keccak_types.h (for StepType)

seed_generator.c
    └── (no dependencies - standalone)

[theta, rho_pi, chi, iota].c
    └── each depends on → keccak_types.h

keccak_types.c
    └── depends on → keccak_types.h
```

## 📊 File Sizes & Responsibilities

| File | Lines | Purpose | Dependencies |
|------|-------|---------|--------------|
| **keccak_types.h** | ~60 | Type definitions, constants | None |
| **keccak_types.c** | ~70 | Utility functions | keccak_types.h |
| **seed_generator.h** | ~15 | SHA-256 interface | None |
| **seed_generator.c** | ~110 | SHA-256 implementation | seed_generator.h |
| **randomization.h** | ~30 | RNG & sequence interface | keccak_types.h |
| **randomization.c** | ~100 | RNG implementation | randomization.h |
| **theta.h** | ~15 | Theta interface | keccak_types.h |
| **theta.c** | ~60 | Theta implementation | theta.h |
| **rho_pi.h** | ~15 | Rho-Pi interface | keccak_types.h |
| **rho_pi.c** | ~50 | Rho-Pi implementation | rho_pi.h |
| **chi.h** | ~15 | Chi interface | keccak_types.h |
| **chi.c** | ~50 | Chi implementation | chi.h |
| **iota.h** | ~15 | Iota interface | keccak_types.h |
| **iota.c** | ~35 | Iota implementation | iota.h |
| **sha3_keccak_modular.h** | ~25 | Main API | None |
| **sha3_keccak_modular.c** | ~250 | Integration logic | All above |

**Total Core Code**: ~745 lines (vs ~800 in monolithic version)

## 🎓 Learning Path

### Beginner Level
1. Start with `keccak_types.h` - Understand basic structures
2. Read `theta.c` - Simplest transformation
3. Read `chi.c` - Non-linear transformation

### Intermediate Level
4. Study `rho_pi.c` - Rotation and permutation
5. Study `iota.c` - Round constants
6. Understand `seed_generator.c` - SHA-256 basics

### Advanced Level
7. Analyze `randomization.c` - RNG and shuffling
8. Study `sha3_keccak_modular.c` - Overall architecture

## 🔨 Compilation Steps

### Step 1: Compile Object Files
```bash
gcc -c keccak_types.c       # → keccak_types.o
gcc -c seed_generator.c     # → seed_generator.o
gcc -c randomization.c      # → randomization.o
gcc -c theta.c              # → theta.o
gcc -c rho_pi.c             # → rho_pi.o
gcc -c chi.c                # → chi.o
gcc -c iota.c               # → iota.o
gcc -c sha3_keccak_modular.c # → sha3_keccak_modular.o
```

### Step 2: Compile Programs
```bash
gcc -c demo_modular.c       # → demo_modular.o
gcc -c test_modular.c       # → test_modular.o
```

### Step 3: Link Executables
```bash
# Demo
gcc -o demo_modular demo_modular.o \
    sha3_keccak_modular.o keccak_types.o seed_generator.o \
    randomization.o theta.o rho_pi.o chi.o iota.o

# Test
gcc -o test_modular test_modular.o \
    sha3_keccak_modular.o keccak_types.o seed_generator.o \
    randomization.o theta.o rho_pi.o chi.o iota.o
```

## 🎯 Module Responsibilities

### keccak_types (Foundation)
- Defines `keccak_state` (5×5 array)
- Defines `StepType` enum
- Constants: RC, rotc, piln
- Utilities: state conversion, printing

### seed_generator (Seeding)
- Full SHA-256 implementation
- Generates 32-byte deterministic seed
- Used for RNG initialization

### randomization (Sequence Control)
- SplitMix128 RNG (128-bit state)
- Fisher-Yates shuffle
- Generates 24 rounds × 4 steps sequence

### theta (Diffusion)
- Computes column parities C[x]
- Applies D[x] to all lanes
- Linear transformation

### rho_pi (Rotation & Permutation)
- Rotates lanes by fixed offsets
- Permutes lane positions
- Combined for efficiency

### chi (Non-linearity)
- Only non-linear step
- Row-wise transformation
- Formula: A'[x,y] = A[x,y] ⊕ ((~A[x+1,y]) & A[x+2,y])

### iota (Symmetry Breaking)
- XORs round constant with state[0][0]
- Uses RC[round_number]
- Prevents structural patterns

### sha3_keccak_modular (Integration)
- Orchestrates all modules
- Implements sponge construction
- Absorption and squeezing phases

## 🔄 Data Flow

```
Input Message
    ↓
[seed_generator] → 32-byte SHA-256 seed
    ↓
[randomization] → 96-step sequence (24 rounds × 4 steps)
    ↓
[sha3_keccak_modular]
    ├── Initialize state[5][5] = zeros
    ├── Absorb phase:
    │   ├── XOR input into state
    │   └── Call keccakf() with sequence
    │       └── For each of 24 rounds:
    │           ├── Execute step from sequence → [theta]
    │           ├── Execute step from sequence → [rho_pi]
    │           ├── Execute step from sequence → [chi]
    │           └── Execute step from sequence → [iota]
    └── Squeeze phase:
        └── Extract 32 bytes from state
            ↓
        Output Hash
```

## ✅ Advantages of Modular Design

### Development
- ✓ Easy to modify individual steps
- ✓ Can test each module separately
- ✓ Parallel development possible
- ✓ Clear interfaces between components

### Learning
- ✓ Small, focused files
- ✓ One concept per file
- ✓ Easy to understand individually
- ✓ Clear progression path

### Maintenance
- ✓ Changes isolated to specific files
- ✓ Less risk of breaking other parts
- ✓ Easy to add new features
- ✓ Clear responsibility boundaries

### Testing
- ✓ Unit test each module
- ✓ Integration tests for complete system
- ✓ Easy to mock dependencies
- ✓ Pinpoint errors quickly

## 📝 Quick Command Reference

```bash
# Build everything
make -f Makefile_modular

# Build specific target
make -f Makefile_modular demo_modular
make -f Makefile_modular test_modular

# Run programs
./demo_modular.exe    # Demo with detailed output
./test_modular.exe    # Tests (determinism + avalanche)

# Clean build artifacts
make -f Makefile_modular clean

# Manual compile (all at once)
gcc -o demo_modular demo_modular.c sha3_keccak_modular.c \
    keccak_types.c seed_generator.c randomization.c \
    theta.c rho_pi.c chi.c iota.c -O2 -Wall
```

## 🎨 Code Style Highlights

- **Naming**: Clear, descriptive names
- **Comments**: Each function documented
- **Structure**: Consistent across all modules
- **Headers**: Include guards on all .h files
- **Separation**: Interface (.h) vs Implementation (.c)

---

**Created**: October 16, 2025  
**Version**: 3.0 - Modular Architecture  
**Authors**: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman
