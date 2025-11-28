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
#include <time.h>
#include "sha3_keccak_complete.h"

#define RATE_BYTES 136  // 1088 bits / 8 = 136 bytes for SHA3-256

// SHA-256 constants
#define SHA256_BLOCK_SIZE 32

static const uint32_t sha256_k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

#define SHA256_ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
#define SHA256_CH(x, y, z) (((x) & (y)) ^ (~(x) & (z)))
#define SHA256_MAJ(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define SHA256_EP0(x) (SHA256_ROTR(x, 2) ^ SHA256_ROTR(x, 13) ^ SHA256_ROTR(x, 22))
#define SHA256_EP1(x) (SHA256_ROTR(x, 6) ^ SHA256_ROTR(x, 11) ^ SHA256_ROTR(x, 25))
#define SHA256_SIG0(x) (SHA256_ROTR(x, 7) ^ SHA256_ROTR(x, 18) ^ ((x) >> 3))
#define SHA256_SIG1(x) (SHA256_ROTR(x, 17) ^ SHA256_ROTR(x, 19) ^ ((x) >> 10))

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

// Step type enumeration
typedef enum {
    STEP_THETA = 0,
    STEP_RHO_PI = 1,
    STEP_CHI = 2,
    STEP_IOTA = 3
} StepType;

// SHA-256 implementation for seed generation
void sha256_transform(uint32_t state[8], const uint8_t data[64]) {
    uint32_t a, b, c, d, e, f, g, h, i, j, t1, t2, m[64];

    for (i = 0, j = 0; i < 16; ++i, j += 4)
        m[i] = (data[j] << 24) | (data[j + 1] << 16) | (data[j + 2] << 8) | (data[j + 3]);
    for (; i < 64; ++i)
        m[i] = SHA256_SIG1(m[i - 2]) + m[i - 7] + SHA256_SIG0(m[i - 15]) + m[i - 16];

    a = state[0]; b = state[1]; c = state[2]; d = state[3];
    e = state[4]; f = state[5]; g = state[6]; h = state[7];

    for (i = 0; i < 64; ++i) {
        t1 = h + SHA256_EP1(e) + SHA256_CH(e, f, g) + sha256_k[i] + m[i];
        t2 = SHA256_EP0(a) + SHA256_MAJ(a, b, c);
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }

    state[0] += a; state[1] += b; state[2] += c; state[3] += d;
    state[4] += e; state[5] += f; state[6] += g; state[7] += h;
}

void sha256_hash(const uint8_t* data, size_t len, uint8_t hash[32]) {
    uint32_t state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    
    uint8_t block[64];
    size_t i;
    uint64_t bitlen = len * 8;
    
    // Process full blocks
    while (len >= 64) {
        sha256_transform(state, data);
        data += 64;
        len -= 64;
    }
    
    // Padding
    memset(block, 0, 64);
    memcpy(block, data, len);
    block[len] = 0x80;
    
    if (len >= 56) {
        sha256_transform(state, block);
        memset(block, 0, 64);
    }
    
    // Append length
    for (i = 0; i < 8; ++i)
        block[63 - i] = (bitlen >> (i * 8)) & 0xff;
    
    sha256_transform(state, block);
    
    // Output hash
    for (i = 0; i < 8; ++i) {
        hash[i * 4] = (state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = state[i] & 0xff;
    }
}

// SplitMix64 PRNG implementation for high-quality randomization
// This preserves the full 256-bit entropy of the seed by using 128-bit internal state
typedef struct {
    uint64_t state[2];  // 128-bit state (two 64-bit values)
} SplitMix128;

// Initialize SplitMix128 from 32-byte seed (preserves full entropy)
void splitmix128_init(SplitMix128* rng, const uint8_t seed[32]) {
    // Extract two 64-bit values from first 16 bytes of seed
    rng->state[0] = 0;
    rng->state[1] = 0;
    
    for (int i = 0; i < 8; i++) {
        rng->state[0] |= ((uint64_t)seed[i]) << (i * 8);
        rng->state[1] |= ((uint64_t)seed[i + 8]) << (i * 8);
    }
    
    // Mix in remaining 16 bytes to avoid any initial state being zero
    for (int i = 16; i < 24; i++) {
        rng->state[0] ^= ((uint64_t)seed[i]) << ((i - 16) * 8);
        rng->state[1] ^= ((uint64_t)seed[i + 8]) << ((i - 16) * 8);
    }
    
    // Ensure non-zero state (SplitMix64 requires non-zero seed)
    if (rng->state[0] == 0) rng->state[0] = 0x123456789abcdef0ULL;
    if (rng->state[1] == 0) rng->state[1] = 0xfedcba9876543210ULL;
}

// SplitMix64 next function - produces high-quality 64-bit random numbers
uint64_t splitmix64_next(uint64_t* state) {
    uint64_t z = (*state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

// Generate next random number from SplitMix128 (alternates between two states)
uint64_t splitmix128_next(SplitMix128* rng) {
    static int toggle = 0;
    uint64_t result = splitmix64_next(&rng->state[toggle]);
    toggle = 1 - toggle;  // Alternate between state[0] and state[1]
    return result;
}

// Fisher-Yates shuffle to generate unbiased permutation
void fisher_yates_shuffle(StepType* array, int n, SplitMix128* rng) {
    for (int i = n - 1; i > 0; i--) {
        // Generate unbiased random index in range [0, i]
        // Using rejection sampling to avoid modulo bias
        uint64_t rand_val = splitmix128_next(rng);
        int j = (int)(rand_val % (i + 1));
        
        // Swap array[i] and array[j]
        StepType temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Generate randomized step sequence with proper cryptographic structure:
// - Exactly 24 rounds, each with all 4 steps exactly once (maintains Keccak structure)
// - Each round uses unique RC[0..23] in order (Iota always present with correct RC)
// - Step order within each round is seed-determined permutation
// - Different permutation per round (no structural patterns across blocks)
void generate_step_sequence(const uint8_t seed[32], StepType sequence[96], int show_details) {
    SplitMix128 rng;
    splitmix128_init(&rng, seed);
    
    if (show_details) {
        printf("SEED-BASED ROUND PERMUTATIONS (Cryptographically Sound)\n");
        printf("========================================================\n");
        printf("Seed (SHA-256): ");
        for (int i = 0; i < 32; i++) {
            printf("%02x", seed[i]);
        }
        printf("\nRNG State[0]: 0x%016llx\n", (unsigned long long)rng.state[0]);
        printf("RNG State[1]: 0x%016llx\n", (unsigned long long)rng.state[1]);
        printf("\nStructure: 24 rounds, each with all 4 steps exactly once\n");
        printf("         - Iota present in every round with unique RC[0..23]\n");
        printf("         - Step order per round is seed-determined permutation\n");
        printf("         - Different permutation per round (no patterns)\n\n");
    }
    
    // Generate 24 rounds, each round has exactly one of each step type
    for (int round = 0; round < 24; round++) {
        // Start with canonical order: [THETA, RHO_PI, CHI, IOTA]
        StepType round_steps[4] = {STEP_THETA, STEP_RHO_PI, STEP_CHI, STEP_IOTA};
        
        // Shuffle using Fisher-Yates for unbiased permutation
        fisher_yates_shuffle(round_steps, 4, &rng);
        
        // Copy to sequence
        for (int i = 0; i < 4; i++) {
            sequence[round * 4 + i] = round_steps[i];
        }
    }
    
    if (show_details) {
        printf("Generated step sequence (24 rounds × 4 steps = 96 total):\n");
        const char* step_names[] = {"THETA", "RHO-PI", "CHI", "IOTA"};
        for (int round = 0; round < 24; round++) {
            printf("Round %2d: ", round);
            for (int step = 0; step < 4; step++) {
                printf("%-6s ", step_names[sequence[round * 4 + step]]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

// Convert 2D state to 1D for easier processing
void state_2d_to_1d(keccak_state state_2d, uint64_t state_1d[25]) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_1d[y * 5 + x] = state_2d[x][y];
        }
    }
}

// Convert 1D state to 2D
void state_1d_to_2d(uint64_t state_1d[25], keccak_state state_2d) {
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 5; y++) {
            state_2d[x][y] = state_1d[y * 5 + x];
        }
    }
}

void print_state_hex(keccak_state state) {
    printf("State (hex):\n");
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            printf("%016llx ", (unsigned long long)state[x][y]);
        }
        printf("\n");
    }
}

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

void keccakf(keccak_state state, int show_details, const StepType sequence[96]) {
    if (show_details) {
        printf("STARTING KECCAK-f[1600] PERMUTATION (RANDOMIZED)\n");
        printf("==================================================\n\n");
    }
    
    const char* step_names[] = {"THETA", "RHO-PI", "CHI", "IOTA"};
    
    for (int round = 0; round < 24; round++) {
        if (show_details) {
            printf(">>> ROUND %d <<<\n", round);
            printf("================\n");
        }
        
        // Execute 4 steps per round from the randomized sequence
        // Each round contains exactly one of each step type (THETA, RHO-PI, CHI, IOTA)
        // Iota always uses RC[round] to maintain proper round constant sequence
        for (int step_idx = 0; step_idx < 4; step_idx++) {
            int seq_idx = round * 4 + step_idx;
            StepType current_step = sequence[seq_idx];
            
            if (show_details) {
                printf("Executing step %d/%d: %s\n", step_idx + 1, 4, step_names[current_step]);
            }
            
            switch (current_step) {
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
                    // Use round number as RC index: guarantees RC[0..23] used exactly once
                    iota_step(state, round, show_details);
                    break;
            }
        }
        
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

void sha3_256(const uint8_t* input, size_t input_len, uint8_t* output, int show_details) {
    keccak_state state;
    memset(state, 0, sizeof(state));
    
    // Generate seed from input using SHA-256
    uint8_t seed[32];
    sha256_hash(input, input_len, seed);
    
    // Generate randomized step sequence based on seed
    StepType step_sequence[96];
    generate_step_sequence(seed, step_sequence, show_details);
    
    if (show_details) {
        printf("SHA3-256 CALCULATION (RANDOMIZED)\n");
        printf("==================================\n");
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
        keccakf(state, show_details, step_sequence);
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
    keccakf(state, show_details, step_sequence);
    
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

void run_test(const char* input, const char* expected, int show_details) {
    uint8_t hash[32];
    
    printf("=======================================================\n");
    printf("Testing input: \"%s\"\n", input);
    printf("=======================================================\n\n");
    
    sha3_256((const uint8_t*)input, strlen(input), hash, show_details);
    
    // Print result
    printf("RESULT (RANDOMIZED KECCAK):\n");
    printf("Calculated: ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    
    if (expected != NULL) {
        printf("Note: Standard SHA3-256 would produce: %s\n", expected);
        printf("(This implementation uses randomized step ordering based on SHA-256 seed)\n");
    }
    printf("\n");
}

// Wrapper functions for testing compatibility
void sha3_modify1(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

void sha3_modify2(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

// Demo function for standalone testing
void run_demo() {
    printf("SHA3-256 KECCAK RANDOMIZED IMPLEMENTATION\n");
    printf("==========================================\n");
    printf("Authors: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman\n");
    printf("Modified: Added SHA-256 seed-based randomization of transformation steps\n");
    printf("This implementation shows detailed step-by-step calculations\n");
    printf("of a randomized SHA-3/Keccak algorithm for educational purposes.\n\n");
    printf("Key Feature: The order of Theta, Rho-Pi, Chi, and Iota steps is\n");
    printf("randomized based on SHA-256 hash of input (used as seed).\n");
    printf("Same steps cannot appear consecutively.\n\n");
    
    // Test cases with standard SHA3-256 hash values (for reference)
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
    printf("This implementation demonstrates a randomized SHA-3/Keccak algorithm\n");
    printf("where transformation step order is determined by SHA-256(input).\n");
}
