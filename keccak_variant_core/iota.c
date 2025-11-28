/*
 * Iota Step Implementation
 * Breaks symmetry using round constants
 */

#include "iota.h"
#include <stdio.h>
#include <inttypes.h>

void iota_step(keccak_state state, int round, int show_details) {
    if (show_details) {
        printf("=== IOTA STEP (Round %d) ===\n", round);
    }
    
    uint64_t original = state[0][0];
    uint64_t rc = keccakf_rndc[round];
    state[0][0] ^= rc;
    
    if (show_details) {
        printf("Round constant RC[%d] = 0x%016" PRIx64 "\n", round, rc);
        printf("A'[0,0] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
               original, rc, 
               state[0][0]);
        printf("=== IOTA COMPLETE ===\n\n");
    }
}

// Iota variant 1: Inject into a lane that moves with the round
// Round-dependent lane: x = (2*r + 1) % 5, y = (3*r + 2) % 5
void iota1_step(keccak_state state, int round, int show_details) {
    if (show_details) {
        printf("=== IOTA1 STEP (Round %d, Moving Lane) ===\n", round);
    }
    
    // Compute round-dependent lane position
    int x = (2 * round + 1) % 5;
    int y = (3 * round + 2) % 5;
    
    uint64_t original = state[x][y];
    uint64_t rc = keccakf_rndc[round];
    state[x][y] ^= rc;
    
    if (show_details) {
        printf("Round-dependent lane: A[%d,%d]\n", x, y);
        printf("Round constant RC[%d] = 0x%016" PRIx64 "\n", round, rc);
        printf("A'[%d,%d] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
               x, y, original, rc, 
               state[x][y]);
        printf("=== IOTA1 COMPLETE ===\n\n");
    }
}

// Iota variant 2: Split RC across two lanes
// High/low halves into A[0,0] and A[1,1] with rotations
void iota2_step(keccak_state state, int round, int show_details) {
    if (show_details) {
        printf("=== IOTA2 STEP (Round %d, Split RC) ===\n", round);
    }
    
    uint64_t rc = keccakf_rndc[round];
    
    // Split RC into high and low halves
    uint64_t hi = rc & 0xFFFFFFFF00000000ULL;
    uint64_t lo = rc & 0x00000000FFFFFFFFULL;
    
    // Pre-rotate halves with deterministic small rotations
    uint64_t hi_rotated = ROTLEFT(hi, 7);
    uint64_t lo_rotated = ROTLEFT(lo, 13);
    
    uint64_t original_00 = state[0][0];
    uint64_t original_11 = state[1][1];
    
    // XOR into two lanes
    state[0][0] ^= hi_rotated;
    state[1][1] ^= lo_rotated;
    
    if (show_details) {
        printf("Round constant RC[%d] = 0x%016" PRIx64 "\n", round, rc);
        printf("Split: hi = 0x%016" PRIx64 ", lo = 0x%016" PRIx64 "\n", 
               hi, lo);
        printf("A'[0,0] = 0x%016" PRIx64 " ⊕ ROL(hi, 7) = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
               original_00, hi_rotated,
               hi_rotated, state[0][0]);
        printf("A'[1,1] = 0x%016" PRIx64 " ⊕ ROL(lo, 13) = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
               original_11, lo_rotated,
               lo_rotated, state[1][1]);
        printf("=== IOTA2 COMPLETE ===\n\n");
    }
}

// Helper function for byte swap (bit-reversal by bytes)
static inline uint64_t bswap64(uint64_t x) {
#ifdef _MSC_VER
    return _byteswap_uint64(x);
#else
    return __builtin_bswap64(x);
#endif
}

// Iota variant 3: RC pre-transform + lane offset
// Rotate RC by (r mod 8), byte-swap, inject into round-dependent lane
void iota3_step(keccak_state state, int round, int show_details) {
    if (show_details) {
        printf("=== IOTA3 STEP (Round %d, Transformed RC) ===\n", round);
    }
    
    uint64_t rc = keccakf_rndc[round];
    
    // Pre-transform RC: rotate by (r mod 8)
    int rot_amount = round & 7;  // r mod 8
    uint64_t rc_rotated = ROTLEFT(rc, rot_amount);
    
    // Byte-swap (bit-reversal by bytes)
    uint64_t rc_transformed = bswap64(rc_rotated);
    
    // Compute round-dependent lane position (different formula than iota1)
    int x = (round + 1) % 5;
    int y = (2 * round + 3) % 5;
    
    uint64_t original = state[x][y];
    state[x][y] ^= rc_transformed;
    
    if (show_details) {
        printf("Round constant RC[%d] = 0x%016" PRIx64 "\n", round, rc);
        printf("Rotate by %d: 0x%016" PRIx64 "\n", rot_amount, rc_rotated);
        printf("Byte-swap: 0x%016" PRIx64 "\n", rc_transformed);
        printf("Round-dependent lane: A[%d,%d]\n", x, y);
        printf("A'[%d,%d] = 0x%016" PRIx64 " ⊕ 0x%016" PRIx64 " = 0x%016" PRIx64 "\n",
               x, y, original, rc_transformed, 
               state[x][y]);
        printf("=== IOTA3 COMPLETE ===\n\n");
    }
}
