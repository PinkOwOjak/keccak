/*
 * Debug: Print variant selections for different seeds
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "seed_generator.h"

// Copy of PRNG code from keccak_f_variant.c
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

int main(void) {
    const char* messages[] = {"Test", "Seed 1", "Hello, World!"};
    
    for (int m = 0; m < 3; m++) {
        printf("\n=== Message: \"%s\" ===\n", messages[m]);
        
        uint8_t seed[32];
        sha256_hash((const uint8_t*)messages[m], strlen(messages[m]), seed);
        
        uint64_t s0, s1;
        init_prng_from_sha256(seed, &s0, &s1);
        
        printf("Initial PRNG state: s0=0x%016llx, s1=0x%016llx\n", 
               (unsigned long long)s0, (unsigned long long)s1);
        
        // Show first 5 rounds
        for (int r = 0; r < 5; r++) {
            uint64_t rv_order = rnd64(&s0, &s1);
            uint64_t rv_vars = rnd64(&s0, &s1);
            
            int order_perm = rv_order % 24;
            int theta_var = (rv_vars >> 0) & 0x3;
            int rhopi_var = (rv_vars >> 2) & 0x3;
            int chi_var = (rv_vars >> 4) & 0x3;
            int iota_var = (rv_vars >> 6) & 0x3;
            
            printf("Round %d: order=%2d, variants=[θ%d, ρπ%d, χ%d, ι%d]\n",
                   r, order_perm, theta_var, rhopi_var, chi_var, iota_var);
        }
    }
    
    return 0;
}
