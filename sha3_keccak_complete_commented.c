/*
 * SHA3-256 Keccak Implementation
 * Complete educational implementation with detailed step-by-step output
 * Authors: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman
 * 
 * This implementation shows every mathematical step of the SHA-3/Keccak algorithm
 * including Theta, Rho-Pi, Chi, and Iota transformations for educational purposes.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "sha3_keccak_complete.h"

#define RATE_BYTES 136  // 1088 bits / 8 = 136 bytes for SHA3-256

// Type definition for Keccak state
typedef uint64_t keccak_state[5][5];

// Keccak round constants
static const uint64_t keccakf_rndc[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL, 0x800000000000808aULL,
    0x8000000080008000ULL, 0x000000000000808bULL, 0x0000000080000001ULL,
    0x8000000080008081ULL, 0x8000000000008009ULL, 0x000000000000008aULL,
    0x0000000000000088ULL, 0x0000000080008009ULL, 0x000000008000000aULL,
    0x000000008000808bULL, 0x800000000000008bULL, 0x8000000000008089ULL,
    0x8000000000008003ULL, 0x8000000000008002ULL, 0x8000000000000080ULL,
    0x000000000000800aULL, 0x800000008000000aULL, 0x8000000080008081ULL,
    0x8000000000008080ULL, 0x0000000080000001ULL, 0x8000000080008008ULL
};

// Rotation offsets for rho-pi step
static const int keccakf_rotc[24] = {
    1, 3, 6, 10, 15, 21, 28, 36, 45, 55, 2, 14, 27, 41, 56, 8, 25, 43, 62, 18, 39, 61, 20, 44
};

// Pi lane mappings
static const int keccakf_piln[24] = {
    10, 7, 11, 17, 18, 3, 5, 16, 8, 21, 24, 4, 15, 23, 19, 13, 12, 2, 20, 14, 22, 9, 6, 1
};

// 64-bit left rotation
#define ROTLEFT(a,b) (((a) << (b)) | ((a) >> (64-(b))))

// Convert 2D state to 1D for easier processing

/**
 * state_2d_to_1d
 * ----------------
 * Purpose  : Flattens the 5x5 Keccak state (A[x][y]) into a 25‑lane 1D array.
 * Details  : Stores lanes in y-major order (index = y*5 + x) to match how the
 *            rho–pi step in this implementation uses a linearized state.
 * Params   : state_2d  — 5x5 array of 64-bit lanes (input)
 *            state_1d  — 25-element array to write the flattened lanes (output)
 * Returns  : void
 */

void state_2d_to_1d(keccak_state state_2d, uint64_t state_1d[25]) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_1d[y * 5 + x] = state_2d[x][y];
        }
    }
}

// Convert 1D state to 2D

/**
 * state_1d_to_2d
 * ----------------
 * Purpose  : Reconstructs the 5x5 Keccak state from a 25‑lane 1D array.
 * Details  : Inverse of state_2d_to_1d; expects y-major order (y*5 + x).
 * Params   : state_1d  — 25-element array containing lanes (input)
 *            state_2d  — 5x5 array to store the reconstructed state (output)
 * Returns  : void
 */

void state_1d_to_2d(uint64_t state_1d[25], keccak_state state_2d) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_2d[x][y] = state_1d[y * 5 + x];
        }
    }
}

/**
 * print_state_hex
 * ----------------
 * Purpose  : Pretty-prints the Keccak state matrix in hexadecimal lane form.
 * Params   : state — 5x5 Keccak state to display
 * Returns  : void (writes to stdout)
 */


void print_state_hex(keccak_state state) {
    printf("State (hex):\n");
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            printf("%016llx ", (unsigned long long)state[x][y]);
        }
        printf("\n");
    }
}

/**
 * theta_step
 * -----------
 * Purpose  : Keccak θ (theta) diffusion step.
 * Details  : 1) Compute column parities C[x].
 *            2) Compute D[x] = C[x-1] XOR ROTL1(C[x+1]).
 *            3) For all lanes A[x,y], do A[x,y] ^= D[x].
 *            Optionally prints detailed math when show_details != 0.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            show_details — if non-zero, log intermediate calculations
 * Returns  : void
 */


void theta_step(keccak_state state, int show_details) {
    uint64_t C[5], D[5];
    
    if (show_details) {
        printf("=== THETA STEP ===\n");
        printf("Phase 1: Calculate column parities C[x]\n");
    }
    
    // Calculate column parities
    for (int x = 0; x < 5; x++) {
        C[x] = state[x][0] ^ state[x][1] ^ state[x][2] ^ state[x][3] ^ state[x][4];
        if (show_details) {
            printf("C[%d] = 0x%016llx ⊕ 0x%016llx ⊕ 0x%016llx ⊕ 0x%016llx ⊕ 0x%016llx = 0x%016llx\n",
                   x, (unsigned long long)state[x][0], (unsigned long long)state[x][1], 
                   (unsigned long long)state[x][2], (unsigned long long)state[x][3], 
                   (unsigned long long)state[x][4], (unsigned long long)C[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 2: Calculate D[x] = C[(x-1) mod 5] ⊕ ROL(C[(x+1) mod 5], 1)\n");
    }
    
    // Calculate D values
    for (int x = 0; x < 5; x++) {
        uint64_t left_col = C[(x + 4) % 5];
        uint64_t right_col = C[(x + 1) % 5];
        uint64_t rotated_right = ROTLEFT(right_col, 1);
        D[x] = left_col ^ rotated_right;
        
        if (show_details) {
            printf("D[%d] = C[%d] ⊕ ROL(C[%d], 1) = 0x%016llx ⊕ 0x%016llx = 0x%016llx\n",
                   x, (x + 4) % 5, (x + 1) % 5, 
                   (unsigned long long)left_col, (unsigned long long)rotated_right, 
                   (unsigned long long)D[x]);
        }
    }
    
    if (show_details) {
        printf("\nPhase 3: Update each lane A'[x,y] = A[x,y] ⊕ D[x]\n");
    }
    
    // Apply theta transformation
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            uint64_t original = state[x][y];
            state[x][y] ^= D[x];
            if (show_details) {
                printf("A'[%d,%d] = 0x%016llx ⊕ 0x%016llx = 0x%016llx\n",
                       x, y, (unsigned long long)original, (unsigned long long)D[x], 
                       (unsigned long long)state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== THETA COMPLETE ===\n\n");
    }
}

/**
 * rho_pi_step
 * -------------
 * Purpose  : Combined Keccak ρ (rho) and π (pi) steps.
 * Details  : Treats the state as a 1D array and cyclically moves lanes per π
 *            while rotating each moved lane left by the ρ offset.
 *            Optionally prints each move/rotation when show_details != 0.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            show_details — if non-zero, log intermediate calculations
 * Returns  : void
 */


void rho_pi_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== RHO-PI STEP (Combined) ===\n");
    }
    
    uint64_t state_1d[25];
    state_2d_to_1d(state, state_1d);
    
    uint64_t t = state_1d[1];
    if (show_details) {
        printf("Initial: t = state[1] = 0x%016llx\n", (unsigned long long)t);
    }
    
    for (int i = 0; i < 24; i++) {
        int j = keccakf_piln[i];
        uint64_t temp = state_1d[j];
        state_1d[j] = ROTLEFT(t, keccakf_rotc[i]);
        if (show_details) {
            printf("Step %d: state[%d] = ROL(0x%016llx, %d) = 0x%016llx\n", 
                   i, j, (unsigned long long)t, keccakf_rotc[i], (unsigned long long)state_1d[j]);
        }
        t = temp;
    }
    
    state_1d_to_2d(state_1d, state);
    
    if (show_details) {
        printf("=== RHO-PI COMPLETE ===\n\n");
    }
}

/**
 * chi_step
 * ----------
 * Purpose  : Keccak χ (chi) non-linear step applied row-wise.
 * Formula  : A'[x,y] = A[x,y] XOR ((~A[x+1,y]) & A[x+2,y])
 *            Optionally prints per-lane updates when show_details != 0.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            show_details — if non-zero, log intermediate calculations
 * Returns  : void
 */


void chi_step(keccak_state state, int show_details) {
    if (show_details) {
        printf("=== CHI STEP ===\n");
    }
    
    keccak_state temp_state;
    memcpy(temp_state, state, sizeof(keccak_state));
    
    for (int y = 0; y < 5; y++) {
        if (show_details) {
            printf("Row %d transformation:\n", y);
        }
        for (int x = 0; x < 5; x++) {
            uint64_t original = temp_state[x][y];
            uint64_t next = temp_state[(x + 1) % 5][y];
            uint64_t next_next = temp_state[(x + 2) % 5][y];
            
            state[x][y] = original ^ ((~next) & next_next);
            
            if (show_details) {
                printf("  A'[%d,%d] = 0x%016llx ⊕ ((~0x%016llx) & 0x%016llx) = 0x%016llx\n",
                       x, y, (unsigned long long)original, (unsigned long long)next, 
                       (unsigned long long)next_next, (unsigned long long)state[x][y]);
            }
        }
    }
    
    if (show_details) {
        printf("=== CHI COMPLETE ===\n\n");
    }
}

/**
 * iota_step
 * -----------
 * Purpose  : Keccak ι (iota) step that injects the round constant.
 * Details  : A[0,0] ^= RC[round]. Optionally logs the operation.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            round        — round index [0..23] selecting RC
 *            show_details — if non-zero, log the constant and result
 * Returns  : void
 */


void iota_step(keccak_state state, int round, int show_details) {
    if (show_details) {
        printf("=== IOTA STEP (Round %d) ===\n", round);
    }
    
    uint64_t original = state[0][0];
    uint64_t rc = keccakf_rndc[round];
    state[0][0] ^= rc;
    
    if (show_details) {
        printf("Round constant RC[%d] = 0x%016llx\n", round, (unsigned long long)rc);
        printf("A'[0,0] = 0x%016llx ⊕ 0x%016llx = 0x%016llx\n",
               (unsigned long long)original, (unsigned long long)rc, 
               (unsigned long long)state[0][0]);
        printf("=== IOTA COMPLETE ===\n\n");
    }
}

/**
 * keccakf
 * ---------
 * Purpose  : The Keccak-f[1600] permutation (24 rounds).
 * Details  : Sequentially applies θ, ρ–π, χ, and ι for 24 rounds.
 *            Optionally prints state before/after steps for education.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            show_details — if non-zero, log detailed round traces
 * Returns  : void
 */


void keccakf(keccak_state state, int show_details) {
    if (show_details) {
        printf("STARTING KECCAK-f[1600] PERMUTATION\n");
        printf("=====================================\n\n");
    }
    
    for (int round = 0; round < 24; round++) {
        if (show_details) {
            printf(">>> ROUND %d <<<\n", round);
            printf("================\n");
        }
        
        theta_step(state, show_details);
        rho_pi_step(state, show_details);
        chi_step(state, show_details);
        iota_step(state, round, show_details);
        
        if (show_details) {
            printf("State after round %d:\n", round);
            print_state_hex(state);
            printf("\n");
        }
    }
    
    if (show_details) {
        printf("KECCAK-f[1600] PERMUTATION COMPLETE\n");
        printf("====================================\n\n");
    }
}

/**
 * absorb_block
 * --------------
 * Purpose  : Absorbs one rate-sized block into the state.
 * Details  : Interprets the block as 64-bit little-endian lanes and XORs them
 *            into the state positions (x = i % 5, y = i / 5) for i in lanes.
 *            Optionally logs the XOR for each lane when show_details != 0.
 * Params   : state        — 5x5 Keccak state (in/out)
 *            block        — pointer to RATE_BYTES of input
 *            show_details — if non-zero, log per-lane absorption
 * Returns  : void
 */


void absorb_block(keccak_state state, const uint8_t* block, int show_details) {
    if (show_details) {
        printf("ABSORBING BLOCK\n");
        printf("===============\n");
    }
    
    // XOR block data into state (little-endian)
    for (int i = 0; i < RATE_BYTES / 8; i++) {
        uint64_t lane = 0;
        for (int j = 0; j < 8; j++) {
            lane |= ((uint64_t)block[i * 8 + j]) << (j * 8);
        }
        
        int x = i % 5;
        int y = i / 5;
        
        if (show_details) {
            printf("Block[%d] = 0x%016llx, State[%d][%d] = 0x%016llx -> 0x%016llx\n",
                   i, (unsigned long long)lane, x, y, 
                   (unsigned long long)state[x][y], 
                   (unsigned long long)(state[x][y] ^ lane));
        }
               
        state[x][y] ^= lane;
    }
    
    if (show_details) {
        printf("\n");
    }
}

/**
 * sha3_256
 * ----------
 * Purpose  : Compute SHA3-256 digest of input bytes using Keccak-f[1600].
 * Process  : 1) Initialize state to zero.
 *            2) Absorb full RATE_BYTES blocks; permute after each.
 *            3) Pad last partial block with 0x06 ... 0x80 (SHA-3 domain).
 *            4) Absorb padded block; permute.
 *            5) Squeeze first 32 bytes (256 bits) from state into output.
 *            Optionally prints a full educational trace.
 * Params   : input        — pointer to message bytes
 *            input_len    — message length in bytes
 *            output       — 32-byte buffer for resulting hash
 *            show_details — if non-zero, print detailed steps
 * Returns  : void (writes 32 bytes to 'output')
 */


void sha3_256(const uint8_t* input, size_t input_len, uint8_t* output, int show_details) {
    keccak_state state;
    memset(state, 0, sizeof(state));
    
    if (show_details) {
        printf("SHA3-256 CALCULATION\n");
        printf("====================\n");
        printf("Input length: %zu bytes\n", input_len);
        printf("Input: \"");
        for (size_t i = 0; i < input_len; i++) {
            if (input[i] >= 32 && input[i] <= 126) {
                printf("%c", input[i]);
            } else {
                printf("\\x%02x", input[i]);
            }
        }
        printf("\"\n\n");
        
        printf("ABSORBING PHASE\n");
        printf("===============\n");
    }
    
    const uint8_t* current = input;
    size_t remaining = input_len;
    
    while (remaining >= RATE_BYTES) {
        absorb_block(state, current, show_details);
        keccakf(state, show_details);
        current += RATE_BYTES;
        remaining -= RATE_BYTES;
    }
    
    // Padding
    uint8_t padded_block[RATE_BYTES];
    memset(padded_block, 0, RATE_BYTES);
    
    if (remaining > 0) {
        memcpy(padded_block, current, remaining);
    }
    
    // Apply SHA-3 padding
    padded_block[remaining] = 0x06;
    padded_block[RATE_BYTES - 1] |= 0x80;
    
    if (show_details) {
        printf("PADDING\n");
        printf("=======\n");
        printf("Final block with padding:\n");
        for (int i = 0; i < RATE_BYTES; i++) {
            if (i % 16 == 0) printf("%04x: ", i);
            printf("%02x ", padded_block[i]);
            if ((i + 1) % 16 == 0) printf("\n");
        }
        if (RATE_BYTES % 16 != 0) printf("\n");
        printf("\n");
    }
    
    absorb_block(state, padded_block, show_details);
    keccakf(state, show_details);
    
    if (show_details) {
        printf("SQUEEZING PHASE\n");
        printf("===============\n");
    }
    
    // Extract first 32 bytes as output
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 8; j++) {
            output[i * 8 + j] = (state[i % 5][i / 5] >> (j * 8)) & 0xFF;
        }
    }
    
    if (show_details) {
        printf("Final hash: ");
        for (int i = 0; i < 32; i++) {
            printf("%02x", output[i]);
        }
        printf("\n\n");
    }
}

/**
 * run_test
 * ----------
 * Purpose  : Convenience harness to hash a string and compare to expected hex.
 * Details  : Prints the input, computed digest, expected digest, and PASS/FAIL.
 * Params   : input        — C string to hash (ASCII)
 *            expected     — expected SHA3-256 hex string (64 chars)
 *            show_details — if non-zero, forward detailed tracing to sha3_256
 * Returns  : void (writes results to stdout)
 */


void run_test(const char* input, const char* expected, int show_details) {
    uint8_t hash[32];
    
    printf("=======================================================\n");
    printf("Testing input: \"%s\"\n", input);
    printf("=======================================================\n\n");
    
    sha3_256((const uint8_t*)input, strlen(input), hash, show_details);
    
    // Print result
    printf("RESULT:\n");
    printf("Calculated: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash[i]);
    }
    printf("\nExpected:   %s\n", expected);
    
    // Check result
    char calculated[65];
    for (int i = 0; i < 32; i++) {
        sprintf(calculated + i*2, "%02x", hash[i]);
    }
    calculated[64] = 0;
    
    if (strcmp(calculated, expected) == 0) {
        printf("Status:     PASS ✓\n\n");
    } else {
        printf("Status:     FAIL ✗\n\n");
    }
}

// Wrapper functions for testing compatibility

/**
 * sha3_modify1
 * --------------
 * Purpose  : Thin wrapper for sha3_256 (kept for compatibility with other code).
 * Params   : input, len, hash, details — forwarded to sha3_256
 * Returns  : void
 */

void sha3_modify1(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

/**
 * sha3_modify2
 * --------------
 * Purpose  : Second thin wrapper for sha3_256 for drop-in replacement testing.
 * Params   : input, len, hash, details — forwarded to sha3_256
 * Returns  : void
 */


void sha3_modify2(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

// Demo function for standalone testing

/**
 * run_demo
 * ----------
 * Purpose  : Standalone demonstration: runs known-answer tests for "", "abc",
 *            and "Hello", showing one detailed trace and two concise runs.
 * Params   : (none)
 * Returns  : void (writes a summary of test results to stdout)
 */

void run_demo() {
    printf("SHA3-256 KECCAK EDUCATIONAL IMPLEMENTATION\n");
    printf("==========================================\n");
    printf("Authors: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman\n");
    printf("This implementation shows detailed step-by-step calculations\n");
    printf("of the SHA-3/Keccak algorithm for educational purposes.\n\n");
    
    // Test cases with expected SHA3-256 hash values
    const char* test_inputs[] = {
        "",
        "abc", 
        "Hello"
    };
    
    const char* expected_hashes[] = {
        "a7ffc6f8bf1ed76651c14756a061d662f580ff4de43b49fa82d80a4b80f8434a",
        "3a985da74fe225b2045c172d6bd390bd855f086e3e9d525b46bfe24511431532",
        "8ca66ee6b2fe4bb928a8e3cd2f508de4119c0895f22e011117e22cf9b13de7ef"
    };
    
    // Run tests
    for (int i = 0; i < 3; i++) {
        // Show full details for the first test, summary for others
        int show_details = (i == 0) ? 1 : 0;
        run_test(test_inputs[i], expected_hashes[i], show_details);
    }
    
    printf("All tests completed!\n");
    printf("This implementation demonstrates the complete SHA-3/Keccak algorithm\n");
    printf("with separate functions for Theta, Rho-Pi, Chi, and Iota steps.\n");
}
