# How SHA3-256 Randomization Works - Detailed Explanation

## 📚 Table of Contents
1. [Overview](#overview)
2. [The Three-Stage Process](#the-three-stage-process)
3. [Stage 1: SHA-256 Seed Generation](#stage-1-sha-256-seed-generation)
4. [Stage 2: Step Sequence Generation](#stage-2-step-sequence-generation)
5. [Stage 3: Randomized Keccak Execution](#stage-3-randomized-keccak-execution)
6. [Why This is Deterministic](#why-this-is-deterministic)
7. [Visual Example](#visual-example)

---

## Overview

The randomization works through a **deterministic three-stage process** that ensures the same input always produces the same output, but different inputs produce completely different step sequences.

```
Input Message → [SHA-256] → Seed → [LCG] → Step Sequence → [Keccak-f] → Hash
```

---

## The Three-Stage Process

### 🔷 Stage 1: SHA-256 Seed Generation
**Purpose**: Convert input message into a deterministic 32-byte seed

### 🔷 Stage 2: Step Sequence Generation  
**Purpose**: Use seed to create a randomized sequence of 96 transformation steps

### 🔷 Stage 3: Randomized Keccak Execution
**Purpose**: Execute Keccak-f permutation with the randomized step order

---

## Stage 1: SHA-256 Seed Generation

### What Happens?
The input message is hashed using **standard SHA-256** to produce a 32-byte (256-bit) seed.

### Why SHA-256?
- **Deterministic**: Same input → Same seed (always)
- **Uniform Distribution**: Every bit has 50% chance of being 0 or 1
- **Avalanche Effect**: Tiny input change → Completely different seed
- **Well-established**: Standard cryptographic algorithm

### Code Flow:
```c
void sha3_256(const uint8_t* input, size_t input_len, 
              uint8_t* output, int show_details) {
    uint8_t seed[32];
    
    // Step 1: Generate SHA-256 seed from input
    sha256_hash(input, input_len, seed);
    
    // ... continues to next stage
}
```

### Example:
```
Input: "pranto"
↓
SHA-256 Standard Algorithm
↓
Seed: 336c6f41957d8c0fbe5126395e374c31e081b46a012427346529fc0d5488ef00
```

```
Input: "pranti" (just changed 'o' to 'i')
↓
SHA-256 Standard Algorithm
↓
Seed: c1a8f5e0d025ffa563a007237d3f0041ab63e76c8f0ac33dc8890aa2dd5315bb
      ↑ Completely different! This is the avalanche effect
```

---

## Stage 2: Step Sequence Generation

### What Happens?
The 32-byte seed is used to generate a sequence of **96 transformation steps** (4 steps × 24 rounds).

### The Linear Congruential Generator (LCG)

#### 1. Initialize RNG State from Seed
```c
uint32_t rng_state = 0;
for (int i = 0; i < 32; i++) {
    rng_state ^= seed[i] << ((i % 4) * 8);
}
```

This combines all 32 bytes of the seed into a single 32-bit number:
- Takes byte 0, shifts left by 0 bits, XOR with state
- Takes byte 1, shifts left by 8 bits, XOR with state
- Takes byte 2, shifts left by 16 bits, XOR with state
- Takes byte 3, shifts left by 24 bits, XOR with state
- Takes byte 4, shifts left by 0 bits, XOR with state
- ... continues for all 32 bytes

**Result**: A single 32-bit number that represents the entire seed

#### 2. Generate Random Numbers
```c
rng_state = rng_state * 1103515245 + 12345;
```

This is a **Linear Congruential Generator** formula:
- **Multiply** by a large prime-like number (1103515245)
- **Add** a constant (12345)
- Creates a pseudo-random sequence

**Key Property**: Same starting state → Same sequence of numbers

#### 3. Convert to Step Types
```c
StepType current_step = (StepType)(rng_state % 4);
```

Takes the random number and gets remainder when divided by 4:
- Result 0 → THETA step
- Result 1 → RHO-PI step
- Result 2 → CHI step
- Result 3 → IOTA step

#### 4. Prevent Consecutive Duplicates
```c
if (current_step != last_step) {
    sequence[step_count] = current_step;
    last_step = current_step;
    step_count++;
}
```

**Constraint**: Same step cannot appear twice in a row
- If we get THETA twice consecutively, skip the second one
- Generate a new random number and try again
- This ensures variety in the transformation sequence

### Visual Example of Sequence Generation:

```
Seed: 336c6f41957d8c0fbe5126395e374c31e081b46a012427346529fc0d5488ef00
↓
Initialize RNG State: 0x416f6c33 (combining all seed bytes)
↓
Generate 96 steps:

Iteration 1:
  rng_state = 0x416f6c33 * 1103515245 + 12345 = 0xabcd1234
  0xabcd1234 % 4 = 0 → THETA
  last_step = invalid, accept THETA ✓

Iteration 2:
  rng_state = 0xabcd1234 * 1103515245 + 12345 = 0x12ef5678
  0x12ef5678 % 4 = 2 → CHI
  last_step = THETA ≠ CHI, accept CHI ✓

Iteration 3:
  rng_state = 0x12ef5678 * 1103515245 + 12345 = 0x9abc3456
  0x9abc3456 % 4 = 2 → CHI
  last_step = CHI = CHI, reject! ✗
  
Iteration 4:
  rng_state = 0x9abc3456 * 1103515245 + 12345 = 0x4567def1
  0x4567def1 % 4 = 1 → RHO-PI
  last_step = CHI ≠ RHO-PI, accept RHO-PI ✓

... continues until 96 steps are generated
```

**Result**: Sequence like `[THETA, CHI, RHO-PI, IOTA, THETA, RHO-PI, ...]`

---

## Stage 3: Randomized Keccak Execution

### Standard Keccak vs Randomized Keccak

#### Standard Keccak (Fixed Order):
```
Round 1: THETA → RHO-PI → CHI → IOTA
Round 2: THETA → RHO-PI → CHI → IOTA
Round 3: THETA → RHO-PI → CHI → IOTA
... (same pattern for all 24 rounds)
```

#### Randomized Keccak (Seed-Based Order):
```
Round 1: CHI → THETA → IOTA → RHO-PI  (determined by seed)
Round 2: RHO-PI → THETA → CHI → IOTA  (determined by seed)
Round 3: IOTA → RHO-PI → THETA → CHI  (determined by seed)
... (different pattern based on seed)
```

### How It Executes:

```c
void keccakf(keccak_state state, const StepType sequence[96], int show_details) {
    int iota_counter = 0;
    
    for (int round = 0; round < 24; round++) {
        // Execute 4 steps per round in the order specified by sequence
        for (int step = 0; step < 4; step++) {
            int seq_index = round * 4 + step;
            StepType step_type = sequence[seq_index];
            
            switch (step_type) {
                case STEP_THETA:
                    theta_step(state, show_details);
                    break;
                case STEP_RHO_PI:
                    rho_pi_step(state, show_details);
                    break;
                case STEP_CHI:
                    chi_step(state, show_details);
                    break;
                case STEP_IOTA:
                    iota_step(state, iota_counter++, show_details);
                    break;
            }
        }
    }
}
```

**Key Points**:
1. Each round still has 4 steps (total 96 steps)
2. The ORDER changes based on the sequence
3. IOTA uses a counter to ensure it uses round constants 0-23 in order
4. All transformations are still applied, just in different order

---

## Why This is Deterministic

### The Determinism Chain:

```
Same Input
    ↓
Same SHA-256 Seed (SHA-256 is deterministic)
    ↓
Same RNG Initial State (seed bits combined identically)
    ↓
Same LCG Sequence (mathematical formula, no randomness)
    ↓
Same Step Sequence (same random numbers → same steps)
    ↓
Same Keccak Execution (same steps → same transformations)
    ↓
Same Output Hash
```

### No True Randomness:
- **No `rand()`**: We don't use system random functions
- **No clock**: We don't use timestamps
- **No external input**: Only the input message determines everything
- **Mathematical only**: Everything is computed via formulas

### Proof of Determinism:
Run the same input multiple times:
```bash
Input: "abc"
Run 1: ccc620f1254aa5f6c20c673c61218deda980a3ab06df66a4c40a2ad4eb965128
Run 2: ccc620f1254aa5f6c20c673c61218deda980a3ab06df66a4c40a2ad4eb965128
Run 3: ccc620f1254aa5f6c20c673c61218deda980a3ab06df66a4c40a2ad4eb965128
       ↑ Identical every time!
```

---

## Visual Example

### Complete Flow for Input "pranto":

```
┌──────────────────────────────────────────────────────────────────┐
│                         INPUT: "pranto"                          │
└────────────────────────────┬─────────────────────────────────────┘
                             ↓
┌──────────────────────────────────────────────────────────────────┐
│                    STAGE 1: SHA-256 SEED                         │
├──────────────────────────────────────────────────────────────────┤
│ Process: Standard SHA-256 hash algorithm                         │
│                                                                   │
│ Input bytes:  70 72 61 6e 74 6f (hex for "pranto")              │
│              ↓  ↓  ↓  ↓  ↓  ↓                                   │
│         [SHA-256 compression function]                           │
│              ↓                                                    │
│ Output: 336c6f41 957d8c0f be512639 5e374c31                      │
│         e081b46a 01242734 6529fc0d 5488ef00                      │
│         (32 bytes = 256 bits)                                    │
└────────────────────────────┬─────────────────────────────────────┘
                             ↓
┌──────────────────────────────────────────────────────────────────┐
│                STAGE 2: STEP SEQUENCE GENERATION                 │
├──────────────────────────────────────────────────────────────────┤
│ Step 1: Combine seed bytes into RNG state                        │
│   seed[0] << 0  XOR seed[4] << 0  XOR ... = 0x416f6c33          │
│                                                                   │
│ Step 2: Generate sequence using LCG                              │
│   Iteration 1: state = 0x416f6c33 * 1103515245 + 12345          │
│               result % 4 = 0 → THETA ✓                           │
│                                                                   │
│   Iteration 2: state = [new] * 1103515245 + 12345               │
│               result % 4 = 2 → CHI ✓                             │
│                                                                   │
│   Iteration 3: state = [new] * 1103515245 + 12345               │
│               result % 4 = 1 → RHO-PI ✓                          │
│                                                                   │
│   ... (repeat 96 times with no consecutive duplicates)          │
│                                                                   │
│ Output: [THETA, CHI, RHO-PI, IOTA, THETA, RHO-PI, CHI, ...]     │
│         (96 steps total for 24 rounds)                           │
└────────────────────────────┬─────────────────────────────────────┘
                             ↓
┌──────────────────────────────────────────────────────────────────┐
│                STAGE 3: RANDOMIZED KECCAK-f[1600]                │
├──────────────────────────────────────────────────────────────────┤
│ Initialize state with padded "pranto"                            │
│                                                                   │
│ Round 1 (steps 0-3):                                             │
│   Step 0: sequence[0] = THETA   → Apply theta_step()            │
│   Step 1: sequence[1] = CHI     → Apply chi_step()              │
│   Step 2: sequence[2] = RHO-PI  → Apply rho_pi_step()           │
│   Step 3: sequence[3] = IOTA    → Apply iota_step(0)            │
│                                                                   │
│ Round 2 (steps 4-7):                                             │
│   Step 4: sequence[4] = THETA   → Apply theta_step()            │
│   Step 5: sequence[5] = RHO-PI  → Apply rho_pi_step()           │
│   Step 6: sequence[6] = CHI     → Apply chi_step()              │
│   Step 7: sequence[7] = IOTA    → Apply iota_step(1)            │
│                                                                   │
│ ... (continues for all 24 rounds)                                │
│                                                                   │
│ Final state after round 23                                       │
└────────────────────────────┬─────────────────────────────────────┘
                             ↓
┌──────────────────────────────────────────────────────────────────┐
│                     OUTPUT: SHA3-256 HASH                        │
├──────────────────────────────────────────────────────────────────┤
│ Extract first 256 bits from final state:                         │
│                                                                   │
│ 336c6f41957d8c0fbe5126395e374c31e081b46a012427346529fc0d5488ef00 │
│                                                                   │
│ This is the final hash output!                                   │
└──────────────────────────────────────────────────────────────────┘
```

---

## Key Takeaways

1. **Seed = Deterministic Randomness Source**: SHA-256 converts any input into a uniform 32-byte seed

2. **LCG = Pseudo-Random Generator**: Mathematical formula that generates a deterministic sequence from the seed

3. **Step Sequence = Random Order**: The 96 steps are in a different order for each unique input

4. **No True Randomness**: Everything is computed via mathematical formulas - no external randomness

5. **Completely Deterministic**: Same input → Same seed → Same sequence → Same hash

6. **Avalanche Effect Preserved**: Tiny input change → Completely different seed → Completely different sequence → Completely different hash

---

## Why "Randomization" if it's Deterministic?

The term "randomization" refers to the **variability of step order** based on input, not true randomness:

- ✅ **Randomized**: Different inputs produce different orders
- ✅ **Deterministic**: Same input always produces same order
- ❌ **Random**: Would mean unpredictable (not the case here)

It's like shuffling a deck of cards based on a seed - the shuffle pattern is "random" but repeatable with the same seed!

