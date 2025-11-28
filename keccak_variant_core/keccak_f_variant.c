/*
 * Keccak-f[1600] Variant with Per-Round Randomization
 * Implementation of order and variant selection based on SHA-256 seed
 */

#include "keccak_f_variant.h"
#include "seed_generator.h"
#include <stdint.h>
#include <string.h>

/* --- splitmix64 PRNG --- */
static inline uint64_t splitmix64(uint64_t *s) {
    uint64_t z = (*s += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

/* Initialize two 64-bit seeds from the 32-byte SHA256 digest (little-endian). */
static inline void init_prng_from_sha256(const uint8_t seed32[32], uint64_t *s0, uint64_t *s1) {
    uint64_t lo = 0, hi = 0;
    for (int i = 0; i < 8; i++)  lo |= (uint64_t)seed32[i]     << (8 * i);
    for (int i = 0; i < 8; i++)  hi |= (uint64_t)seed32[8 + i] << (8 * i);
    *s0 = lo ^ 0x243F6A8885A308D3ULL;
    *s1 = hi ^ 0x13198A2E03707344ULL;
}

/* Get one 64-bit rnd by mixing both streams. */
static inline uint64_t rnd64(uint64_t *s0, uint64_t *s1) {
    uint64_t a = splitmix64(s0);
    uint64_t b = splitmix64(s1);
    uint64_t x = a ^ (b + 0x9e3779b97f4a7c15ULL);
    /* one more scramble */
    x ^= x >> 33; 
    x *= 0xff51afd7ed558ccdULL; 
    x ^= x >> 33;
    return x;
}

/* Map v % 24 to a permutation of 4 items via Lehmer code. */
static inline void perm4_from_uint(uint64_t v, StepType out[4]) {
    /* pool = [0,1,2,3], v in [0..23] */
    int pool[4] = {0, 1, 2, 3};
    int fact[4] = {6, 2, 1, 1}; /* 3!, 2!, 1!, 1! */
    v %= 24;

    for (int k = 0; k < 4; k++) {
        int idx = (k < 3) ? (int)(v / fact[k]) : 0;
        if (k < 3) v %= fact[k];
        out[k] = (StepType)pool[idx];
        for (int m = idx; m < 3 - k; m++) pool[m] = pool[m + 1]; /* remove */
    }
}

/* Extract 2-bit variant indices for each type from rnd bits. */
static inline void pick_variants(uint64_t bits,
                                 uint8_t *theta_idx,
                                 uint8_t *rhopi_idx,
                                 uint8_t *chi_idx,
                                 uint8_t *iota_idx) {
    *theta_idx = (bits >> 0) & 0x3;
    *rhopi_idx = (bits >> 2) & 0x3;
    *chi_idx   = (bits >> 4) & 0x3;
    *iota_idx  = (bits >> 6) & 0x3;
}

/* Execute one step by type+variant. */
static inline void apply_step(StepType t, uint64_t A[25],
                              uint8_t theta_idx, uint8_t rhopi_idx,
                              uint8_t chi_idx,   uint8_t iota_idx,
                              int round) {
    switch (t) {
        case STEP_THETA:  THETA[theta_idx](A); break;
        case STEP_RHO_PI: RHOPI[rhopi_idx](A); break;
        case STEP_CHI:    CHI[chi_idx](A);     break;
        case STEP_IOTA:   IOTA[iota_idx](A, round); break;  // Pass round directly!
    }
}

/* Main: randomize order + variants per round from SHA256 seed. */
void keccak_f_variant(uint64_t A[25], const uint8_t sha256_seed[32]) {
    uint64_t s0, s1;
    init_prng_from_sha256(sha256_seed, &s0, &s1);

    for (int r = 0; r < 24; r++) {
        /* 1) choose order */
        StepType order[4];
        uint64_t rv_order = rnd64(&s0, &s1);
        perm4_from_uint(rv_order, order);

        /* 2) choose variants (2 bits per type) */
        uint64_t rv_vars = rnd64(&s0, &s1);
        uint8_t v_theta, v_rhopi, v_chi, v_iota;
        pick_variants(rv_vars, &v_theta, &v_rhopi, &v_chi, &v_iota);

        /* 3) apply in chosen order */
        apply_step(order[0], A, v_theta, v_rhopi, v_chi, v_iota, r);
        apply_step(order[1], A, v_theta, v_rhopi, v_chi, v_iota, r);
        apply_step(order[2], A, v_theta, v_rhopi, v_chi, v_iota, r);
        apply_step(order[3], A, v_theta, v_rhopi, v_chi, v_iota, r);
    }
}

// Convenience wrapper: takes string seed instead of SHA-256 hash
void keccak_f_with_seed(uint64_t A[25], const char *seed_str) {
    uint8_t sha256_seed[32];
    sha256_hash((const uint8_t*)seed_str, strlen(seed_str), sha256_seed);
    keccak_f_variant(A, sha256_seed);
}
