# SHA3-256 Keccak with Seed-Based Randomization

## Overview

This modified implementation of SHA3-256 Keccak uses the input message to generate a seed (via SHA-256), which then determines a randomized order of transformation steps in the Keccak-f permutation.

## Key Modifications

### 1. **SHA-256 Seed Generation**

- The input message is hashed using standard SHA-256
- The resulting 32-byte hash is used as a seed for randomization
- This ensures deterministic behavior: same input → same seed → same step sequence

### 2. **Randomized Step Sequence**

- Instead of the fixed order (Theta → Rho-Pi → Chi → Iota) × 24 rounds
- Each round now executes 4 steps in a randomized order determined by the seed
- Total: 96 steps (4 steps × 24 rounds)

### 3. **Constraint: No Consecutive Duplicates**

- The same transformation step cannot appear twice in a row
- For example, if Theta is selected, the next step must be Rho-Pi, Chi, or Iota
- This ensures proper mixing of different transformation types

## Implementation Details

### New Components

1. **`StepType` Enum**

   ```c
   typedef enum {
       STEP_THETA = 0,
       STEP_RHO_PI = 1,
       STEP_CHI = 2,
       STEP_IOTA = 3
   } StepType;
   ```
2. **`sha256_hash()` Function**

   - Implements standard SHA-256 algorithm
   - Takes input message and produces 32-byte seed
3. **`generate_step_sequence()` Function**

   - Uses the seed to initialize a random number generator (LCG)
   - Generates 96 step indices ensuring no consecutive duplicates
   - Displays the sequence when `show_details` is enabled
4. **Modified `keccakf()` Function**

   - Now accepts a `StepType sequence[96]` parameter
   - Executes steps according to the randomized sequence
   - Tracks IOTA round constants separately to ensure proper usage

### Algorithm Flow

```
Input Message
     ↓
SHA-256(Input) → Seed (32 bytes)
     ↓
RNG(Seed) → Step Sequence [96 steps]
     ↓
Keccak-f Permutation (randomized order)
     ↓
Output Hash (32 bytes)
```

## Example Output

For input "Hello":

1. **Seed Generated**: SHA-256("Hello") = `2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824`
2. **Step Sequence** (partial):

   - Round 0: RHO-PI → CHI → IOTA → THETA
   - Round 1: CHI → THETA → RHO-PI → IOTA
   - Round 2: THETA → IOTA → CHI → RHO-PI
   - ... (continues for 24 rounds)
3. **Output Hash**: Different from standard SHA3-256 due to randomization

## Key Properties

### ✓ Deterministic

- Same input always produces the same output
- Seed generation is deterministic (SHA-256)
- Step sequence generation is deterministic (LCG with fixed seed)

### ✓ Avalanche Effect

- Small input changes produce completely different seeds
- Different seeds produce different step sequences
- Maintains cryptographic properties of mixing

### ✓ No Consecutive Duplicates

- Enforced by the step selection algorithm
- Ensures diversity in transformation sequence
- Prevents potential weakness from repeated operations

## Usage

### Compile

```bash
gcc -o demo_randomized demo_randomized.c sha3_keccak_complete.c -std=c99
```

### Run

```bash
./demo_randomized
```

### With Detailed Output

The first test case shows full details including:

- SHA-256 seed value
- Complete step sequence
- All transformation details
- Intermediate state values

## Testing

The implementation includes:

- Built-in test cases with various inputs
- Comparison with standard SHA3-256 (for reference)
- Verification that same input produces consistent output

## Files Modified

1. **sha3_keccak_complete.c**

   - Added SHA-256 implementation
   - Added step randomization logic
   - Modified Keccak-f permutation function
   - Updated test and demo functions
2. **demo_randomized.c** (new)

   - Demonstration program showing randomization
   - Multiple test cases
   - Clear output formatting

## Technical Notes

### Random Number Generator

- Uses Linear Congruential Generator (LCG)
- Formula: `state = state * 1103515245 + 12345`
- Initialized with seed derived from SHA-256 output
- Simple but sufficient for step selection

### IOTA Round Constants

- IOTA step uses predefined round constants
- Constants are used sequentially each time IOTA appears
- Ensures each IOTA application uses a different constant
- Wraps around modulo 24 to handle multiple IOTA steps

### Performance

- SHA-256 seed generation adds minimal overhead
- Step sequence generation is O(1) per message
- Main Keccak-f permutation performance unchanged

## Applications

This modification is suitable for:

- **Research**: Studying effect of transformation order
- **Education**: Understanding Keccak step contributions
- **Experimentation**: Testing alternative Keccak variants
- **Customization**: Creating application-specific hash functions

## Limitations

⚠️ **Not for Production Cryptography**

- This is a research/educational implementation
- Not standardized or formally analyzed
- Different output from standard SHA3-256
- Use standard libraries for production systems

## Authors

Original Implementation: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman

Randomization Modification: October 2025
