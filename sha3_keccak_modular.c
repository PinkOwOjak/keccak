/*
 * SHA3-256 Keccak Main Implementation (Modular Version)
 * Integrates all separate step modules
 * Authors: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman
 */

#include "sha3_keccak_modular.h"
#include "keccak_types.h"
#include "seed_generator.h"
#include "randomization.h"
#include "theta.h"
#include "rho_pi.h"
#include "chi.h"
#include "iota.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

// Keccak-f[1600] permutation with randomized step order
static void keccakf(keccak_state state, int show_details, const StepType sequence[TOTAL_STEPS]) {
    if (show_details) {
        printf("STARTING KECCAK-f[1600] PERMUTATION (RANDOMIZED)\n");
        printf("==================================================\n\n");
    }
    
    const char* step_names[] = {"THETA", "RHO-PI", "CHI", "IOTA"};
    
    for (int round = 0; round < NUM_ROUNDS; round++) {
        if (show_details) {
            printf(">>> ROUND %d <<<\n", round);
            printf("================\n");
        }
        
        // Execute 4 steps per round from the randomized sequence
        // Each round contains exactly one of each step type (THETA, RHO-PI, CHI, IOTA)
        // Iota always uses RC[round] to maintain proper round constant sequence
        for (int step_idx = 0; step_idx < STEPS_PER_ROUND; step_idx++) {
            int seq_idx = round * STEPS_PER_ROUND + step_idx;
            StepType current_step = sequence[seq_idx];
            
            if (show_details) {
                printf("Executing step %d/%d: %s\n", step_idx + 1, STEPS_PER_ROUND, step_names[current_step]);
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

// Absorb a block into the state
static void absorb_block(keccak_state state, const uint8_t* block, int show_details) {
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
            printf("Block[%d] = 0x%016" PRIx64 ", State[%d][%d] = 0x%016" PRIx64 " -> 0x%016" PRIx64 "\n",
                   i, lane, x, y, 
                   state[x][y], 
                   (state[x][y] ^ lane));
        }
               
        state[x][y] ^= lane;
    }
    
    if (show_details) {
        printf("\n");
    }
}

// Main SHA3-256 implementation
void sha3_256(const uint8_t* input, size_t input_len, uint8_t* output, int show_details) {
    keccak_state state;
    memset(state, 0, sizeof(state));
    
    // Generate seed from input using SHA-256
    uint8_t seed[32];
    sha256_hash(input, input_len, seed);
    
    // Generate randomized step sequence based on seed
    StepType step_sequence[TOTAL_STEPS];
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

// Wrapper functions for testing compatibility
void sha3_modify1(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

void sha3_modify2(const uint8_t *input, size_t len, uint8_t *hash, int details) {
    sha3_256(input, len, hash, details);
}

// Test helper function
static void run_test(const char* input, const char* expected, int show_details) {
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

// Demo function for standalone testing
void run_demo() {
    printf("SHA3-256 KECCAK MODULAR IMPLEMENTATION\n");
    printf("======================================\n");
    printf("Authors: Jisan Gain, Pranto Mollik, Chowdhury Hasibur Rahman\n");
    printf("Modified: Modular structure with separate files for each step\n");
    printf("This implementation shows detailed step-by-step calculations\n");
    printf("of a randomized SHA-3/Keccak algorithm for educational purposes.\n\n");
    printf("Key Features:\n");
    printf("- Modular design: Each step (Theta, Rho-Pi, Chi, Iota) in separate file\n");
    printf("- Seed-based randomization using SHA-256\n");
    printf("- Cryptographically sound structure (24 rounds, all steps present)\n");
    printf("- Clean code organization for easy understanding\n\n");
    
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
    printf("This modular implementation demonstrates clean code organization\n");
    printf("with seed-based randomization of SHA-3/Keccak transformation steps.\n");
}
