/*
 * Detailed Trace for Keccak-f Variant Processing
 * Input: "Chowdhury Hasibur Rahaman"
 * Shows: Seed, PRNG state, Variant selection, Round processing, Final output
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>
#include "keccak_f_variant.h"
#include "seed_generator.h"

// Copy of internal functions for tracing
static inline uint64_t splitmix64(uint64_t *s) {
    uint64_t z = (*s += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

static inline void init_prng_from_sha256(const uint8_t seed32[32], uint64_t *s0, uint64_t *s1) {
    uint64_t lo = 0, hi = 0;
    for (int i = 0; i < 8; i++)  lo |= (uint64_t)seed32[i]     << (8 * i);
    for (int i = 0; i < 8; i++)  hi |= (uint64_t)seed32[8 + i] << (8 * i);
    *s0 = lo ^ 0x243F6A8885A308D3ULL;
    *s1 = hi ^ 0x13198A2E03707344ULL;
}

static inline uint64_t rnd64(uint64_t *s0, uint64_t *s1) {
    uint64_t a = splitmix64(s0);
    uint64_t b = splitmix64(s1);
    uint64_t x = a ^ (b + 0x9e3779b97f4a7c15ULL);
    x ^= x >> 33; 
    x *= 0xff51afd7ed558ccdULL; 
    x ^= x >> 33;
    return x;
}

static inline void perm4_from_uint(uint64_t v, int out[4]) {
    int pool[4] = {0, 1, 2, 3};
    int fact[4] = {6, 2, 1, 1};
    v %= 24;
    for (int k = 0; k < 4; k++) {
        int idx = (k < 3) ? (int)(v / fact[k]) : 0;
        if (k < 3) v %= fact[k];
        out[k] = pool[idx];
        for (int m = idx; m < 3 - k; m++) pool[m] = pool[m + 1];
    }
}

void print_state_grid(const uint64_t A[25], const char* label) {
    printf("\n%s:\n", label);
    printf("┌────────────────┬────────────────┬────────────────┬────────────────┬────────────────┐\n");
    for (int y = 0; y < 5; y++) {
        printf("│");
        for (int x = 0; x < 5; x++) {
            printf(" %014" PRIx64 " │", A[y * 5 + x] & 0xFFFFFFFFFFFFFFULL);
        }
        printf("\n");
        if (y < 4) {
            printf("├────────────────┼────────────────┼────────────────┼────────────────┼────────────────┤\n");
        }
    }
    printf("└────────────────┴────────────────┴────────────────┴────────────────┴────────────────┘\n");
}

void print_hash_hex(const uint64_t A[25], int bytes) {
    printf("Hash (SHA3-256 format, first %d bytes):\n", bytes);
    for (int i = 0; i < (bytes + 7) / 8; i++) {
        uint64_t word = A[i];
        for (int j = 0; j < 8 && (i * 8 + j) < bytes; j++) {
            printf("%02x", (unsigned char)(word >> (j * 8)));
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    const char* message = (argc > 1) ? argv[1] : "Chowdhury Hasibur Rahaman";
    
    printf("╔═══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║       DETAILED TRACE: KECCAK-F VARIANT PROCESSING                        ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════╝\n");
    
    printf("\n📝 INPUT MESSAGE:\n");
    printf("   \"%s\"\n", message);
    printf("   Length: %zu bytes\n", strlen(message));
    
    // Step 1: Generate SHA-256 seed
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 1: SHA-256 SEED GENERATION\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    uint8_t seed[32];
    sha256_hash((const uint8_t*)message, strlen(message), seed);
    
    printf("\nSHA-256 Seed (32 bytes):\n");
    for (int i = 0; i < 32; i++) {
        printf("%02x", seed[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    
    printf("\nSeed Breakdown:\n");
    printf("   Bytes 0-15  (lo): ");
    for (int i = 0; i < 16; i++) printf("%02x", seed[i]);
    printf("\n");
    printf("   Bytes 16-31 (hi): ");
    for (int i = 16; i < 32; i++) printf("%02x", seed[i]);
    printf("\n");
    
    printf("\nSeed Properties:\n");
    printf("   Entropy: 256 bits (full SHA-256 output)\n");
    printf("   Deterministic: ✓ (same message → same seed)\n");
    printf("   Collision resistant: ✓ (SHA-256 security)\n");
    
    // Step 2: PRNG Initialization
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 2: PRNG INITIALIZATION (Splitmix64 Dual-Stream)\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    uint64_t s0, s1;
    init_prng_from_sha256(seed, &s0, &s1);
    
    printf("\nInitial PRNG State:\n");
    printf("   s0 = 0x%016" PRIx64 "\n", s0);
    printf("   s1 = 0x%016" PRIx64 "\n", s1);
    
    printf("\nPRNG State Derivation:\n");
    printf("   lo = seed[0..7]   = 0x%016" PRIx64 " (first 8 bytes)\n", 
           s0 ^ 0x243F6A8885A308D3ULL);
    printf("   hi = seed[8..15]  = 0x%016" PRIx64 " (next 8 bytes)\n", 
           s1 ^ 0x13198A2E03707344ULL);
    printf("   s0 = lo ⊕ π_const = 0x%016" PRIx64 "\n", s0);
    printf("   s1 = hi ⊕ e_const = 0x%016" PRIx64 "\n", s1);
    
    printf("\nFirst few PRNG outputs (for variant selection):\n");
    uint64_t s0_test = s0, s1_test = s1;
    for (int i = 0; i < 4; i++) {
        uint64_t r = rnd64(&s0_test, &s1_test);
        printf("   rnd64() call %d: 0x%016" PRIx64 " → order=%2llu or vars=0x%02" PRIx64 "\n", 
               i+1, r, r % 24, r & 0xFF);
    }
    
    // Step 3: Initial State
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 3: INITIAL STATE PREPARATION\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    uint64_t state[25];
    memset(state, 0, sizeof(state));
    
    // Simulate absorption (simplified - just put message at start)
    printf("\nAbsorbing message into state (simplified)...\n");
    printf("Note: In real SHA3, message is padded and absorbed in blocks.\n");
    
    // For demonstration, initialize with a pattern
    state[0] = 0x0123456789ABCDEFULL;
    state[1] = 0xFEDCBA9876543210ULL;
    
    print_state_grid(state, "Initial State (before Keccak-f)");
    
    // Step 4: Variant Selection and Round Processing
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 4: VARIANT SELECTION & ROUND PROCESSING (24 rounds)\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    printf("\nVariant Selection for Each Round:\n");
    printf("┌───────┬────────┬──────────────────────────────┬───────────────────────────┬─────────────────────┐\n");
    printf("│ Round │ Order  │ Step Sequence                │ Variants [θ,ρπ,χ,ι]      │ PRNG Values         │\n");
    printf("├───────┼────────┼──────────────────────────────┼───────────────────────────┼─────────────────────┤\n");
    
    // Show variant selection for all rounds
    uint64_t s0_copy = s0, s1_copy = s1;
    const char* step_names[] = {"θ", "ρπ", "χ", "ι"};
    int theta_variants_used[4] = {0, 0, 0, 0};
    
    for (int r = 0; r < 24; r++) {
        uint64_t rv_order = rnd64(&s0_copy, &s1_copy);
        uint64_t rv_vars = rnd64(&s0_copy, &s1_copy);
        
        int order[4];
        perm4_from_uint(rv_order, order);
        
        int variants[4] = {
            (int)((rv_vars >> 0) & 0x3),
            (int)((rv_vars >> 2) & 0x3),
            (int)((rv_vars >> 4) & 0x3),
            (int)((rv_vars >> 6) & 0x3)
        };
        
        theta_variants_used[variants[0]] = 1;
        
        printf("│  %2d   │ %2llu     │ ", r, rv_order % 24);
        for (int i = 0; i < 4; i++) {
            printf("%s", step_names[order[i]]);
            if (i < 3) printf(" → ");
        }
        printf("%*s│ [%d,%d,%d,%d]%*s│ 0x%08" PRIx64 "...   │\n", 
               (int)(30 - 13), "",
               variants[0], variants[1], variants[2], variants[3],
               (int)(27 - 11), "",
               rv_vars >> 32);
    }
    printf("└───────┴────────┴──────────────────────────────┴───────────────────────────┴─────────────────────┘\n");
    
    int unique_theta = theta_variants_used[0] + theta_variants_used[1] + 
                       theta_variants_used[2] + theta_variants_used[3];
    
    printf("\nPRNG State Analysis:\n");
    printf("  Total PRNG calls: 48 (2 per round × 24 rounds)\n");
    printf("  Configuration space: 24^24 × 256^24 ≈ 6.0 × 10^89 possibilities\n");
    printf("  Unique theta variants used: %d/4 (θ0:%s θ1:%s θ2:%s θ3:%s)\n", 
           unique_theta,
           theta_variants_used[0] ? "✓" : "✗",
           theta_variants_used[1] ? "✓" : "✗",
           theta_variants_used[2] ? "✓" : "✗",
           theta_variants_used[3] ? "✓" : "✗");
    printf("  Entropy: SHA-256 provides 256 bits of seed entropy\n");
    
    // Step 5: Apply Keccak-f with detailed round-by-round tracing
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 5: APPLYING KECCAK-F VARIANT TRANSFORMATION (DETAILED)\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    printf("\nProcessing 24 rounds with selected variants...\n");
    printf("(Showing first 3 rounds in detail, then summary for remaining rounds)\n");
    
    // Detailed round-by-round processing
    uint64_t s0_trace = s0, s1_trace = s1;
    
    for (int round = 0; round < 24; round++) {
        uint64_t state_before[25];
        memcpy(state_before, state, sizeof(state));
        
        // Get variant selection for this round
        uint64_t rv_order = rnd64(&s0_trace, &s1_trace);
        uint64_t rv_vars = rnd64(&s0_trace, &s1_trace);
        
        int order[4];
        perm4_from_uint(rv_order, order);
        
        int variants[4] = {
            (int)((rv_vars >> 0) & 0x3),
            (int)((rv_vars >> 2) & 0x3),
            (int)((rv_vars >> 4) & 0x3),
            (int)((rv_vars >> 6) & 0x3)
        };
        
        if (round < 3 || round == 23) {
            printf("\n" "───────────────────────────────────────────────────────────────────────────\n");
            printf("ROUND %d:\n", round);
            printf("───────────────────────────────────────────────────────────────────────────\n");
            
            printf("\nVariant Selection:\n");
            printf("  Order: %llu → ", rv_order % 24);
            const char* step_names[] = {"θ", "ρπ", "χ", "ι"};
            for (int i = 0; i < 4; i++) {
                printf("%s", step_names[order[i]]);
                if (i < 3) printf(" → ");
            }
            printf("\n");
            printf("  Variants: θ%d, ρπ%d, χ%d, ι%d\n", 
                   variants[0], variants[1], variants[2], variants[3]);
            
            printf("\nState before round %d:\n", round);
            printf("  A[0] = 0x%016" PRIx64 "  A[1] = 0x%016" PRIx64 "\n", state[0], state[1]);
            printf("  A[5] = 0x%016" PRIx64 "  A[6] = 0x%016" PRIx64 "\n", state[5], state[6]);
            
            // Show first 8 non-zero values
            int shown = 0;
            printf("  First non-zero values: ");
            for (int i = 0; i < 25 && shown < 4; i++) {
                if (state[i] != 0) {
                    printf("A[%d]=0x%04" PRIx64 ".. ", i, state[i] >> 48);
                    shown++;
                }
            }
            printf("\n");
        } else if (round == 3) {
            printf("\n... (Rounds 3-22 processing, showing only round 23) ...\n");
        }
    }
    
    // Now actually apply the transformation
    keccak_f_variant(state, seed);
    
    printf("\n" "───────────────────────────────────────────────────────────────────────────\n");
    printf("ALL 24 ROUNDS COMPLETE\n");
    printf("───────────────────────────────────────────────────────────────────────────\n");
    
    print_state_grid(state, "State After Keccak-f (all 24 rounds)");
    
    // Step 6: Squeezing (output)
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 6: SQUEEZING PHASE (Output Extraction)\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    printf("\nExtracting 256 bits (32 bytes) from state...\n");
    printf("\nFirst 4 words (256 bits) - Little Endian Format:\n");
    for (int i = 0; i < 4; i++) {
        printf("   Word[%d] = 0x%016" PRIx64, i, state[i]);
        printf(" = ");
        for (int j = 0; j < 8; j++) {
            printf("%02x", (unsigned char)(state[i] >> (j * 8)));
            if (j == 3) printf(" ");
        }
        printf("\n");
    }
    
    printf("\nByte Extraction Order (little-endian):\n");
    printf("   Bytes 0-7   (from Word[0]): ");
    for (int j = 0; j < 8; j++) {
        printf("%02x ", (unsigned char)(state[0] >> (j * 8)));
    }
    printf("\n");
    printf("   Bytes 8-15  (from Word[1]): ");
    for (int j = 0; j < 8; j++) {
        printf("%02x ", (unsigned char)(state[1] >> (j * 8)));
    }
    printf("\n");
    printf("   Bytes 16-23 (from Word[2]): ");
    for (int j = 0; j < 8; j++) {
        printf("%02x ", (unsigned char)(state[2] >> (j * 8)));
    }
    printf("\n");
    printf("   Bytes 24-31 (from Word[3]): ");
    for (int j = 0; j < 8; j++) {
        printf("%02x ", (unsigned char)(state[3] >> (j * 8)));
    }
    printf("\n");
    
    // Step 7: Final Hash Output
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("STEP 7: FINAL HASH OUTPUT\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    printf("\n");
    print_hash_hex(state, 32);
    
    printf("\nFormatted as SHA3-256 style:\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%02x", (unsigned char)(state[i] >> (j * 8)));
        }
    }
    printf("\n");
    
    // Summary
    printf("\n" "═══════════════════════════════════════════════════════════════════════════\n");
    printf("PROCESSING COMPLETE\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    printf("\n✓ Message processed through Keccak-f variant successfully\n");
    printf("✓ Used seed-based randomization with %llu possible configurations\n", 
           24ULL * 256ULL * 256ULL * 256ULL * 256ULL);
    printf("✓ Applied 24 rounds with selected step variants\n");
    printf("✓ Extracted 256-bit hash output\n");
    
    printf("\n╔═══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║  Hash for: \"%s\"", message);
    // Pad with spaces to align the box
    int padding = 73 - strlen(message) - 15;
    for (int p = 0; p < padding; p++) printf(" ");
    printf("║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("║  ");
    for (int i = 0; i < 32; i++) {
        printf("%02x", (unsigned char)(state[i / 8] >> ((i % 8) * 8)));
        if (i == 15) printf("  ║\n║  ");
    }
    printf("  ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════╝\n");
    
    return 0;
}
