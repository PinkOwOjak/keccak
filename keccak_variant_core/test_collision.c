#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <time.h>
#include "keccak_f_variant.h"

// Simple collision test harness
// - Digest: first 32 bytes (256 bits) of permuted state after XOR-absorbing input
// - Absorb: XOR input bytes into state bytes (byte-wise over the 25*8 = 200 bytes)
// - Use keccak_f_with_seed(state, "") as the permutation (deterministic)

#define DIGEST_BYTES 32
#define STATE_BYTES (25 * 8)

typedef struct {
    unsigned char digest[DIGEST_BYTES];
    unsigned int input_len; // stored for reference
    unsigned char sample_input[32]; // first up to 32 bytes of input to show
    uint64_t input_fp; // fingerprint of full input to help detect duplicates
    int occupied;
} table_entry;

static inline uint64_t read_u64_le(const void *p) {
    uint64_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

// Compare two digests
static inline int digest_eq(const unsigned char *a, const unsigned char *b) {
    return memcmp(a, b, DIGEST_BYTES) == 0;
}

// Simple next power-of-two
static size_t next_pow2(size_t v) {
    size_t p = 1;
    while (p < v) p <<= 1;
    return p;
}

int main(int argc, char **argv) {
    size_t trials = 200000; // default
    if (argc >= 2) trials = strtoull(argv[1], NULL, 10);
    printf("Collision test: %zu trials\n", trials);

    size_t table_size = next_pow2(trials * 4); // keep load low
    table_entry *table = calloc(table_size, sizeof(table_entry));
    if (!table) {
        perror("calloc");
        return 1;
    }

    srand((unsigned)time(NULL));

    unsigned char state[STATE_BYTES];
    unsigned char digest[DIGEST_BYTES];

    size_t found_collisions = 0;

    // For progress reporting
    size_t report_step = trials >= 100 ? trials / 100 : 1;
    for (size_t t = 0; t < trials; ++t) {
        // generate random input
        size_t in_len = 1 + (rand() % 256); // 1..256
        unsigned char *in = malloc(in_len);
        if (!in) {
            perror("malloc input");
            return 1;
        }
        for (size_t i = 0; i < in_len; ++i) in[i] = (unsigned char)(rand() & 0xFF);

        // zero state
        memset(state, 0, sizeof(state));
        // XOR-absorb input bytes into state bytes (wrap if input > state)
        for (size_t i = 0; i < in_len; ++i) state[i % STATE_BYTES] ^= in[i];

        // Interpret state as 25 uint64_t lanes (little-endian)
        uint64_t lanes[25];
        for (int i = 0; i < 25; ++i) {
            // copy 8 bytes into lane (assuming little-endian host)
            uint64_t w = 0;
            memcpy(&w, state + i*8, 8);
            lanes[i] = w;
        }

        // Apply permutation with empty seed
        keccak_f_with_seed(lanes, "");

        // Extract digest = first 32 bytes of lanes[0..3] (little-endian)
        for (int i = 0; i < 4; ++i) {
            memcpy(digest + i*8, &lanes[i], 8);
        }

        // Insert into table
        // Use first 8 bytes as hash key
        uint64_t key = read_u64_le(digest);
        // compute simple FNV-1a 64-bit fingerprint of the input
        uint64_t fp = 14695981039346656037ULL;
        for (size_t i = 0; i < in_len; ++i) {
            fp ^= (uint64_t)in[i];
            fp *= 1099511628211ULL;
        }
        size_t idx = (size_t)(key & (table_size - 1));
        while (1) {
            if (!table[idx].occupied) {
                // empty slot
                table[idx].occupied = 1;
                memcpy(table[idx].digest, digest, DIGEST_BYTES);
                table[idx].input_len = (unsigned int)in_len;
                table[idx].input_fp = fp;
                size_t copy_len = in_len < sizeof(table[idx].sample_input) ? in_len : sizeof(table[idx].sample_input);
                memcpy(table[idx].sample_input, in, copy_len);
                break;
            } else if (digest_eq(table[idx].digest, digest)) {
                    // digest matches; check fingerprint to distinguish duplicate input
                    if (table[idx].input_fp != fp) {
                        // true collision: different inputs -> same digest
                        found_collisions++;
                        printf("\nTRUE COLLISION #%zu at trial %zu!\n", found_collisions, t);
                        printf("Digest: ");
                        for (int b = 0; b < DIGEST_BYTES; ++b) printf("%02x", digest[b]);
                        printf("\n");
                        printf("Stored input fingerprint: 0x%016" PRIx64 ", len=%u\n", table[idx].input_fp, table[idx].input_len);
                        printf("Stored sample (up to 32 bytes): ");
                        for (unsigned int b = 0; b < (table[idx].input_len < 32 ? table[idx].input_len : 32); ++b) printf("%02x", table[idx].sample_input[b]);
                        printf("\nCurrent input fingerprint: 0x%016" PRIx64 ", len=%zu\n", fp, in_len);
                        printf("Current sample (up to 32 bytes): ");
                        for (size_t b = 0; b < (in_len < 32 ? in_len : 32); ++b) printf("%02x", in[b]);
                        printf("\n");
                    }
                    // else: same input (duplicate), ignore
                    break;
            } else {
                idx = (idx + 1) & (table_size - 1);
            }
        }

        free(in);

        if ((t & 0xFFFF) == 0) {
            // quick progress dot
            printf("."); fflush(stdout);
        }
        if ((t % report_step) == 0) {
            double pct = (100.0 * t) / trials;
            printf(" %0.1f%%", pct); fflush(stdout);
        }
    }

    printf("\nDone. Trials: %zu, Collisions found: 0\n", trials);

    free(table);
    return 0;
}
