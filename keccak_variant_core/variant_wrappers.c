/*
 * Variant Wrappers - Implementation
 * Adapters between step variants and function pointer tables
 */

#include "variant_wrappers.h"
#include "keccak_types.h"
#include "theta.h"
#include "rho_pi.h"
#include "chi.h"
#include "iota.h"
#include <string.h>

// Standard Keccak round constants (already defined in keccak_types.c)
extern const uint64_t keccakf_rndc[24];
const uint64_t RC[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL, 0x800000000000808aULL,
    0x8000000080008000ULL, 0x000000000000808bULL, 0x0000000080000001ULL,
    0x8000000080008081ULL, 0x8000000000008009ULL, 0x000000000000008aULL,
    0x0000000000000088ULL, 0x0000000080008009ULL, 0x000000008000000aULL,
    0x000000008000808bULL, 0x800000000000008bULL, 0x8000000000008089ULL,
    0x8000000000008003ULL, 0x8000000000008002ULL, 0x8000000000000080ULL,
    0x000000000000800aULL, 0x800000008000000aULL, 0x8000000080008081ULL,
    0x8000000000008080ULL, 0x0000000080000001ULL, 0x8000000080008008ULL
};

// Conversion helpers
static inline void state_2d_to_1d_local(keccak_state state_2d, uint64_t A[25]) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            A[y * 5 + x] = state_2d[x][y];
        }
    }
}

static inline void state_1d_to_2d_local(uint64_t A[25], keccak_state state_2d) {
    memset(state_2d, 0, 25 * sizeof(uint64_t));  // Ensure clean slate - explicit size
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_2d[x][y] = A[y * 5 + x];
        }
    }
}

// ============================================================================
// THETA Wrappers (4 variants)
// ============================================================================

static void theta0_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    theta_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void theta1_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    theta1_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void theta2_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    theta2_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void theta3_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    theta3_step(state, 0);
    state_2d_to_1d_local(state, A);
}

// ============================================================================
// RHO-PI Wrappers (4 variants)
// ============================================================================

static void rhopi0_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    rho_pi_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void rhopi1_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    rho_pi1_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void rhopi2_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    rho_pi2_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void rhopi3_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    rho_pi3_step(state, 0);
    state_2d_to_1d_local(state, A);
}

// ============================================================================
// CHI Wrappers (4 variants)
// ============================================================================

static void chi0_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    chi_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void chi1_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    chi1_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void chi2_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    chi2_step(state, 0);
    state_2d_to_1d_local(state, A);
}

static void chi3_wrapper(uint64_t A[25]) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    chi3_step(state, 0);
    state_2d_to_1d_local(state, A);
}

// ============================================================================
// IOTA Wrappers (4 variants)
// ============================================================================

// ============================================================================
// IOTA Wrappers (4 variants)
// ============================================================================
// BUG FIX: Pass round number directly instead of deducing from RC!
// The RC array contains DUPLICATES (e.g., RC[5] == RC[22] == 0x0000000080000001)
// This caused the wrapper to identify the WRONG round, leading to non-deterministic
// behavior in iota1/iota3 variants (which use round-dependent lane calculations).
//
// Before: Passed rc, then searched RC array to find round (WRONG!)
// After:  Pass round directly from keccak_f_variant (CORRECT!)
// ============================================================================

static void iota0_wrapper(uint64_t A[25], int round) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    iota_step(state, round, 0);  // Round passed directly
    state_2d_to_1d_local(state, A);
}

static void iota1_wrapper(uint64_t A[25], int round) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    iota1_step(state, round, 0);  // Round passed directly - NO RC lookup!
    state_2d_to_1d_local(state, A);
}

static void iota2_wrapper(uint64_t A[25], int round) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    iota2_step(state, round, 0);  // Round passed directly - NO RC lookup!
    state_2d_to_1d_local(state, A);
}

static void iota3_wrapper(uint64_t A[25], int round) {
    keccak_state state = {{0}};  // Initialize to zero
    state_1d_to_2d_local(A, state);
    iota3_step(state, round, 0);  // Round passed directly - NO RC lookup!
    state_2d_to_1d_local(state, A);
}

// ============================================================================
// Function Pointer Tables
// ============================================================================

theta_fn THETA[4] = {
    theta0_wrapper,
    theta1_wrapper,
    theta2_wrapper,
    theta3_wrapper
};

rhopi_fn RHOPI[4] = {
    rhopi0_wrapper,
    rhopi1_wrapper,
    rhopi2_wrapper,
    rhopi3_wrapper
};

chi_fn CHI[4] = {
    chi0_wrapper,
    chi1_wrapper,
    chi2_wrapper,
    chi3_wrapper
};

iota_fn IOTA[4] = {
    iota0_wrapper,
    iota1_wrapper,
    iota2_wrapper,
    iota3_wrapper
};

// Initialize function (for consistency, though tables are already initialized)
void init_variant_tables(void) {
    // Tables are already initialized above
    // This function exists for API completeness
}
