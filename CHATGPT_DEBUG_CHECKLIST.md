# ChatGPT Debugging Checklist for Keccak Determinism Bug

## 🎯 Problem Statement
The Keccak-f variant implementation has seed-dependent non-determinism:
- Seed "Test" → ✓ Deterministic (same output on repeated calls)
- Seed "Seed 1" → ✗ Non-deterministic (different output on 2nd call)
- The bug occurs on the SECOND consecutive call within the same program execution

## 📋 Files to Review (In Priority Order)

---

## **PRIORITY 1: theta.c** ⭐⭐⭐

### Context
- "Test" uses `theta0_step()` → Works ✓
- "Seed 1" uses `theta1_step()` → Fails ✗
- This is the PRIMARY difference between working and failing seeds

### Questions for ChatGPT:
```
Please review these two functions from theta.c and check for:

1. Are there any uninitialized local arrays or variables?
2. Could any loop read from an array index before it's written to?
3. Are all temporary arrays properly initialized?
4. Is there any possibility of reading stale data from a previous call?
5. Are the loop bounds correct (no off-by-one errors)?
6. For theta1_step() specifically: Is the ROTL operation applied consistently?
7. For theta3_step() specifically: Is the column reindexing x'=(x+2) mod 5 applied correctly everywhere?

Look especially carefully at:
- Any temp arrays (C[5], D[5], etc.)
- Loop initialization
- Array indexing in the D[] calculation
```

### Specific Code to Check:
```c
// From theta.c - Lines ~40-80
void theta1_step(keccak_state state, int show_details);
void theta3_step(keccak_state state, int show_details);
```

---

## **PRIORITY 2: variant_wrappers.c** ⭐⭐⭐

### Context
- All variant functions go through wrapper functions
- Wrappers convert between 1D array A[25] and 2D array state[5][5]
- Bug might be in the conversion logic

### Questions for ChatGPT:
```
Please review the wrapper functions in variant_wrappers.c and check:

1. In state_1d_to_2d_local(): Is the array indexing correct?
   - Converting A[y*5+x] to state[x][y]
   - Is this the correct mapping?

2. In state_2d_to_1d_local(): Is the reverse mapping correct?
   - Converting state[x][y] to A[y*5+x]
   - Does it match the forward conversion?

3. For theta1_wrapper() specifically:
   - Is the local `state` variable properly initialized?
   - Is data fully overwritten before reading?

4. Are all 16 wrapper functions consistent in their conversion logic?

5. Could the `keccak_state state = {{0}};` initialization be insufficient?

Look for:
- Index calculation errors (x/y swapping, wrong stride)
- Partially initialized arrays
- Reading before writing
```

### Specific Code to Check:
```c
// Lines ~36-43
static inline void state_1d_to_2d_local(uint64_t A[25], keccak_state state_2d)

// Lines ~27-34
static inline void state_2d_to_1d_local(keccak_state state_2d, uint64_t A[25])

// Lines ~57-62
static void theta1_wrapper(uint64_t A[25])
```

---

## **PRIORITY 3: rho_pi.c** ⭐⭐

### Context
- "Seed 1" uses `rho_pi3_step()` in round 1
- This is the "snake permutation" variant with index mapping i' = (11*i) mod 25

### Questions for ChatGPT:
```
Please review rho_pi3_step() from rho_pi.c and check:

1. Snake permutation calculation: Is `idx_out = (11 * idx_in) % 25` correct?

2. XOR with 1: `adjusted_rotc = rho[x][y] ^ 1`
   - Should this be XOR with the offset, or the index?
   - Is this applied consistently?

3. Temporary array usage: Is `temp_state` properly initialized and used?

4. Are we reading from the correct source (temp_state vs state)?

5. Loop bounds: Does the loop correctly iterate 0-24?

6. Index mapping: When converting linear index to (x,y):
   - x = idx_in % 5
   - y = idx_in / 5
   - Is this correct for the snake permutation?

Look for:
- Incorrect index arithmetic
- Reading from wrong array
- Off-by-one in modulo calculations
```

### Specific Code to Check:
```c
// rho_pi.c - Around line 150-200
void rho_pi3_step(keccak_state state, int show_details);
```

---

## **PRIORITY 4: iota.c** ⭐⭐

### Context
- "Seed 1" uses `iota1_step()` in round 1
- This variant uses "moving lane injection" with position calculation

### Questions for ChatGPT:
```
Please review iota1_step() from iota.c and check:

1. Lane position calculation:
   - x = (2 * round + 1) % 5
   - y = (3 * round + 2) % 5
   - Are these formulas correct?
   - Do they produce valid coordinates [0-4]?

2. Is the RC[round] constant accessed correctly?

3. For round=0, what are x and y values? Are they valid?

4. Is state[x][y] always a valid memory location?

5. Could this calculation ever produce the same (x,y) for different rounds?

Look for:
- Invalid array indices
- Formula errors
- Edge cases (round=0, round=23)
```

### Specific Code to Check:
```c
// iota.c - Around line 40-70
void iota1_step(keccak_state state, int round, int show_details);
```

---

## **PRIORITY 5: chi.c** ⭐

### Context
- chi3_step() does post-rotation of output

### Questions for ChatGPT:
```
Please review chi3_step() from chi.c and check:

1. Is the temporary array R_prime[5] used correctly?

2. Post-rotation: Writing A[(x+1) mod 5, y] = R'[x]
   - Is the destination index correct?
   - Are we writing to the right position?

3. Is there any chance of reading and writing to the same location?

Look for:
- Index calculation errors in rotation
- Overwriting data that's still needed
```

### Specific Code to Check:
```c
// chi.c - Around line 140-180
void chi3_step(keccak_state state, int show_details);
```

---

## 🔬 Specific Bug Patterns to Look For

### Pattern 1: Uninitialized Local Arrays
```c
// BAD - might contain garbage
uint64_t temp[5];
for (int i = 0; i < 5; i++) {
    result[i] = temp[i] ^ something;  // temp[i] never initialized!
}

// GOOD - explicitly initialized
uint64_t temp[5] = {0};
```

### Pattern 2: Read Before Write
```c
// BAD - reads temp[x] before all elements written
for (int x = 0; x < 5; x++) {
    temp[x] = state[(x+1)%5];  // Only writes some elements
}
for (int x = 0; x < 5; x++) {
    state[x] = temp[x] ^ other[x];  // Reads potentially uninitialized temp[x]
}
```

### Pattern 3: Wrong Array Indexing
```c
// BAD - x and y might be swapped
state[y][x] = temp[x*5 + y];  // Should be state[x][y]?

// BAD - wrong stride calculation
A[x*5 + y]  // vs  A[y*5 + x]  - which is correct?
```

### Pattern 4: Loop Bounds
```c
// BAD - off by one
for (int i = 1; i <= 25; i++)  // Should be 0 to 24!

// BAD - modulo error
idx = (idx + 1) % 24;  // Should be % 25 for array of 25!
```

---

## 🧪 Test Evidence

### Working Seed ("Test"):
```
First call:  s1[0] = 0x89a9a4ac69fe923d
Second call: s2[0] = 0x89a9a4ac69fe923d  ✓ MATCH
```

### Failing Seed ("Seed 1"):
```
First call:  s1[0] = 0xaaffa36c6c678bd7
Second call: s2[0] = 0x0387a34226269490  ✗ DIFFERENT!
```

### Variant Selection:
```
"Test":   Round 0 → θ0, ρπ2, χ2, ι0
"Seed 1": Round 0 → θ1, ρπ2, χ2, ι0  (θ1 vs θ0 is the difference!)
          Round 1 → θ3, ρπ3, χ0, ι1  (uses variant 3 functions)
```

---

## 📝 How to Use This Checklist

### Option 1: Focused Review
**Send to ChatGPT:**
"I have a non-determinism bug in my Keccak implementation. The second consecutive call produces different results. Please review `theta.c` file focusing on `theta1_step()` and `theta3_step()` functions. Check for: [paste questions from Priority 1]"

### Option 2: Complete Audit
**Send files in order:**
1. Start with `theta.c` + Priority 1 questions
2. Then `variant_wrappers.c` + Priority 2 questions
3. Then `rho_pi.c` + Priority 3 questions
4. Continue until bug is found

### Option 3: Pattern Search
**Ask ChatGPT:**
"Please scan these files for the following bug patterns: [paste Pattern 1-4 from above]. Report any instances found."

---

## ✅ Once Bug is Found

1. **Document the exact bug** (file, line, what was wrong)
2. **Apply the fix**
3. **Recompile**: `gcc -o test_second_call.exe test_second_call.c keccak_f_variant.c variant_wrappers.c theta.c rho_pi.c chi.c iota.c seed_generator.c keccak_types.c -I. -Wall -O2`
4. **Test**: `.\test_second_call.exe` (with "Seed 1")
5. **Verify**: `.\test_thorough_determinism.exe` (should pass 7/7)

---

## 🎯 Key Files to Send to ChatGPT

Upload these files in this order:

1. **theta.c** (Primary suspect)
2. **variant_wrappers.c** (Conversion logic)
3. **rho_pi.c** (Snake permutation)
4. **iota.c** (Moving lane)
5. **chi.c** (Post-rotation)

**Note**: Also provide `keccak_types.h` for context on the `keccak_state` typedef.

---

## 💡 Expected Root Cause

Most likely one of these:
1. **Uninitialized temp array in theta1 or theta3** (70% probability)
2. **Wrong index in variant_wrappers conversion** (20% probability)
3. **Off-by-one in rho_pi3 snake permutation** (5% probability)
4. **Invalid lane coordinate in iota1** (5% probability)

Good luck! The bug is definitely in one of these files. 🐛🔍
