/*
 * SHA-3 Variant with Key-Dependent Keccak-f Permutation
 * Implements proper sponge construction with padding
 */

#ifndef SHA3_VARIANT_H
#define SHA3_VARIANT_H

#include <stdint.h>
#include <stddef.h>

// SHA3-256 parameters (rate = 1088 bits, capacity = 512 bits)
#define SHA3_256_RATE_BITS    1088
#define SHA3_256_RATE_BYTES   (SHA3_256_RATE_BITS / 8)   // 136 bytes
#define SHA3_256_CAPACITY_BITS 512
#define SHA3_256_CAPACITY_BYTES (SHA3_256_CAPACITY_BITS / 8) // 64 bytes
#define SHA3_256_DIGEST_BYTES 32

// SHA3-512 parameters (rate = 576 bits, capacity = 1024 bits)
#define SHA3_512_RATE_BITS    576
#define SHA3_512_RATE_BYTES   (SHA3_512_RATE_BITS / 8)   // 72 bytes
#define SHA3_512_CAPACITY_BITS 1024
#define SHA3_512_CAPACITY_BYTES (SHA3_512_CAPACITY_BITS / 8) // 128 bytes
#define SHA3_512_DIGEST_BYTES 64

// State is always 1600 bits = 200 bytes = 25 uint64_t lanes
#define KECCAK_STATE_BITS  1600
#define KECCAK_STATE_BYTES (KECCAK_STATE_BITS / 8)  // 200 bytes
#define KECCAK_STATE_LANES 25

// Context structure for incremental hashing
typedef struct {
    uint64_t state[25];           // 1600-bit state (25 x 64-bit lanes)
    uint8_t  buffer[200];         // Buffer for partial blocks
    size_t   buffer_len;          // Current bytes in buffer
    size_t   rate_bytes;          // Rate in bytes (136 for SHA3-256, 72 for SHA3-512)
    size_t   capacity_bytes;      // Capacity in bytes (64 for SHA3-256, 128 for SHA3-512)
    size_t   digest_bytes;        // Output digest size in bytes
    uint8_t  sha256_seed[32];     // Seed for key-dependent permutation
} sha3_variant_ctx;

/*
 * Initialize SHA3-256 variant context with key/seed
 * rate = 136 bytes (1088 bits), capacity = 64 bytes (512 bits)
 */
void sha3_variant_256_init(sha3_variant_ctx *ctx, const char *seed);

/*
 * Initialize SHA3-512 variant context with key/seed
 * rate = 72 bytes (576 bits), capacity = 128 bytes (1024 bits)
 */
void sha3_variant_512_init(sha3_variant_ctx *ctx, const char *seed);

/*
 * Update context with message data (can be called multiple times)
 */
void sha3_variant_update(sha3_variant_ctx *ctx, const uint8_t *data, size_t len);

/*
 * Finalize and extract digest
 */
void sha3_variant_final(sha3_variant_ctx *ctx, uint8_t *digest);

/*
 * One-shot hashing functions
 */
void sha3_variant_256(const uint8_t *data, size_t len, const char *seed, uint8_t digest[32]);
void sha3_variant_512(const uint8_t *data, size_t len, const char *seed, uint8_t digest[64]);

/*
 * Helper: Apply SHA-3 padding (10*1 rule) to the rate portion
 * This ensures messages of different lengths produce different states
 */
void sha3_pad(uint8_t *block, size_t current_len, size_t rate_bytes);

#endif // SHA3_VARIANT_H
