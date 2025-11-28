# Randomized SHA3-256 Implementation

This folder contains the **seed-based randomized version** of the SHA3-256 Keccak implementation.

## Overview

This implementation modifies the standard Keccak-f[1600] permutation to randomize the order of transformation steps based on a SHA-256-generated seed from the input message. Despite the randomization, the algorithm remains **completely deterministic** - the same input always produces the same output.

## Files

### Source Code
- **`sha3_keccak_complete.c`** - Main implementation with randomized Keccak-f permutation
- **`sha3_keccak_complete.h`** - Header file with function declarations
- **`demo_randomized.c`** - Demonstration program showing randomization with multiple inputs
- **`test_consistency.c`** - Consistency test proving deterministic behavior

### Documentation
- **`RANDOMIZATION_README.md`** - Detailed documentation of all modifications and implementation details

### Compiled Files
- **`sha3_test_randomized.exe`** - Main test executable
- **`demo_randomized.exe`** - Demo program executable
- **`test_consistency.exe`** - Consistency test executable
- **`sha3_keccak_complete.o`** - Object file

## Key Features

1. **SHA-256 Seed Generation**: Input message is hashed with SHA-256 to produce a deterministic 32-byte seed
2. **Step Sequence Randomization**: Linear Congruential Generator (LCG) creates a randomized sequence of transformation steps
3. **No Consecutive Duplicates**: Algorithm ensures no transformation step repeats consecutively
4. **Complete Determinism**: Same input → Same seed → Same sequence → Same hash
5. **24 Rounds, 4 Steps Each**: Total of 96 transformation steps per permutation

## Transformation Steps

Each round applies 4 steps in randomized order:
- **THETA**: Diffusion across columns
- **RHO-PI**: Rotation and permutation
- **CHI**: Non-linear mixing
- **IOTA**: Round constant addition

## How to Use

### Compile
```bash
gcc -o sha3_test_randomized sha3_keccak_complete.c -std=c99
gcc -o demo_randomized demo_randomized.c sha3_keccak_complete.c -std=c99
gcc -o test_consistency test_consistency.c sha3_keccak_complete.c -std=c99
```

### Run Demo
```bash
.\demo_randomized.exe
```

### Test Consistency
```bash
.\test_consistency.exe
```

## Example Output

For input "abc":
```
Seed (first 16 bytes): ba7816bf 8f01cfea 414140de 5dae2223
Step sequence: THETA → RHO-PI → CHI → IOTA (pattern varies by input)
Hash: ccc620f1254aa5f6c20c673c61218deda980a3ab06df66a4c40a2ad4eb965128
```

## Technical Details

- **Seed Generation**: Uses standard SHA-256 implementation
- **RNG**: Linear Congruential Generator with multiplier 1103515245 and increment 12345
- **State Size**: 1600 bits (5×5 array of 64-bit lanes)
- **Rate**: 136 bytes (1088 bits)
- **Capacity**: 64 bytes (512 bits)
- **Output**: 256 bits (32 bytes)

## Verification

Run `test_consistency.exe` to verify that the same input produces identical hashes across multiple runs, proving the deterministic nature of the randomization.

---

**Note**: This is an educational/experimental implementation. The randomization does not enhance security but demonstrates seed-based deterministic randomization in cryptographic primitives.
