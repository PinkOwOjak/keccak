# Determinism Investigation Summary

## Current Status
The Keccak-f variant system has a **CRITICAL BUG** that causes non-deterministic behavior under certain conditions.

## What Works ✓
- Simple sequential tests with specific seeds (e.g., "Test", "Hello, World!")
- First call to `keccak_f_variant` within a program
- Seeds that don't trigger the problematic code paths
- `test_determinism.exe` passes completely (4/4 tests)

## What Fails ✗
- Second consecutive call with certain seeds (e.g., "Seed 1", "Seed 2")
- Seed-dependent non-determinism
- `test_thorough_determinism.exe` fails 2/7 tests
  - Test 5: Different Seeds (Seed 1, Seed 2 not deterministic)
  - Test 7: Long sequence (diverges at iteration 1)

## Reproduction
```c
// This WORKS:
sha256_hash("Test", 4, seed);
keccak_f_variant(state1, seed);  // Call 1
keccak_f_variant(state2, seed);  // Call 2 - MATCHES Call 1

// This FAILS:
sha256_hash("Seed 1", 6, seed);
keccak_f_variant(state1, seed);  // Call 1: 0xaaffa36c6c678bd7
keccak_f_variant(state2, seed);  // Call 2: 0x0387a34226269490 ✗ DIFFERENT!
```

## Root Cause Analysis

### Hypothesis 1: Variant-Specific Bug
- "Test" selects variants: θ0, ρπ2, χ2, ι0 (Round 0)
- "Seed 1" selects variants: θ1, ρπ2, χ2, ι0 (Round 0)
- **Difference**: θ1 vs θ0
- Round 1 of "Seed 1": θ3, ρπ3, χ0, ι1 (uses variant 3 functions)
- **Suspicion**: theta1, theta3, rho_pi3, or iota1 may have bugs

### Hypothesis 2: Uninitialized Memory
- Fixed: Added `keccak_state state = {{0}};` to all 16 wrappers
- Fixed: Added `memset(state_2d, 0, 25 * sizeof(uint64_t));` to conversion
- **Status**: Not fully resolved

### Hypothesis 3: Stack Reuse
- When same stack location is reused between calls, residual data may affect results
- Compiler optimization may be reusing stack frames
- **Evidence**: Outputs change between compilations

## Fixes Applied
1. ✓ Initialized all `keccak_state` local variables to `{{0}}`
2. ✓ Added explicit `memset` in `state_1d_to_2d_local()` 
3. ✓ Changed memset size from `sizeof(keccak_state)` to `25 * sizeof(uint64_t)`

## Fixes Still Needed
1. **Identify the buggy variant function(s)**
   - Systematically test each variant in isolation
   - Check theta1, theta3, rho_pi3, chi3, iota1, iota3
   
2. **Add explicit memory barriers**
   - Consider adding `volatile` qualifiers
   - Add compiler memory barriers between calls
   
3. **Audit all step functions for:**
   - Out-of-bounds array access
   - Uninitialized local variables
   - Improper use of `memcpy` or array operations
   - Off-by-one errors in loops

## Test Files
- `test_determinism.c` - Basic test (PASSES ✓)
- `test_thorough_determinism.c` - Comprehensive test (FAILS ✗)
- `test_second_call.c` - Minimal reproducer (FAILS with "Seed 1" ✗)
- `test_super_simple.c` - Ultra-minimal (PASSES with "Test" ✓)
- `test_variant_selection.c` - Shows which variants are selected per seed

## Next Steps
1. Create isolated tests for each variant function
2. Test each variant individually for determinism
3. Once buggy variant(s) identified, audit their code carefully
4. Fix the specific bug(s)
5. Re-run comprehensive tests

## Conclusion
The system has **seed-dependent non-deterministic behavior**. This is a critical bug that must be fixed before the system can be considered production-ready. The bug is likely in one or more of the variant functions (theta1, theta3, rho_pi3, chi3, iota1, or iota3) that are triggered by certain seeds but not others.
