/*
 * SHA-3 Variant with Key-Dependent Keccak-f Permutation
 * Implements proper sponge construction with padding
 */

#include "sha3_variant.h"
#include "keccak_f_variant.h"
#include "seed_generator.h"
#include <string.h>

/*
 * Apply SHA-3 padding (10*1 rule)
 * Pads: data || 0x06 || 0x00...00 || 0x80
 * The 0x06 is the domain separation for SHA3 (0x06 = 011 in binary, read as 110 = suffix bits)
 */
void sha3_pad(uint8_t *block, size_t current_len, size_t rate_bytes) {
    // SHA-3 uses 10*1 padding:
    // - Append 0x06 (domain separation for SHA3)
    // - Fill with zeros
    // - Set last byte OR with 0x80
    
    if (current_len >= rate_bytes) {
        return; // Should not happen, but safety check
    }
    
    // Clear remaining bytes
    memset(block + current_len, 0, rate_bytes - current_len);
    
    // Append 0x06 at current position
    block[current_len] = 0x06;
    
    // Set high bit of last byte (10*1 padding)
    block[rate_bytes - 1] |= 0x80;
}

/*
 * Initialize SHA3-256 variant context
 */
void sha3_variant_256_init(sha3_variant_ctx *ctx, const char *seed) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->rate_bytes = SHA3_256_RATE_BYTES;       // 136 bytes
    ctx->capacity_bytes = SHA3_256_CAPACITY_BYTES; // 64 bytes
    ctx->digest_bytes = SHA3_256_DIGEST_BYTES;    // 32 bytes
    
    // Generate SHA-256 seed from the provided seed string
    sha256_hash((const uint8_t*)seed, strlen(seed), ctx->sha256_seed);
}

/*
 * Initialize SHA3-512 variant context
 */
void sha3_variant_512_init(sha3_variant_ctx *ctx, const char *seed) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->rate_bytes = SHA3_512_RATE_BYTES;       // 72 bytes
    ctx->capacity_bytes = SHA3_512_CAPACITY_BYTES; // 128 bytes
    ctx->digest_bytes = SHA3_512_DIGEST_BYTES;    // 64 bytes
    
    // Generate SHA-256 seed from the provided seed string
    sha256_hash((const uint8_t*)seed, strlen(seed), ctx->sha256_seed);
}

/*
 * Process one complete block through the sponge
 */
static void process_block(sha3_variant_ctx *ctx, const uint8_t *block) {
    // XOR the block into the rate portion of the state
    // State layout: [rate | capacity]
    // Rate portion: first ctx->rate_bytes bytes
    // Capacity portion: last ctx->capacity_bytes bytes
    
    // Convert state to byte array for XOR operation
    uint8_t state_bytes[KECCAK_STATE_BYTES];
    for (int i = 0; i < 25; i++) {
        uint64_t lane = ctx->state[i];
        for (int j = 0; j < 8; j++) {
            state_bytes[i * 8 + j] = (uint8_t)(lane >> (j * 8));
        }
    }
    
    // XOR block into rate portion (first rate_bytes bytes)
    for (size_t i = 0; i < ctx->rate_bytes; i++) {
        state_bytes[i] ^= block[i];
    }
    
    // Convert back to lane format
    for (int i = 0; i < 25; i++) {
        uint64_t lane = 0;
        for (int j = 0; j < 8; j++) {
            lane |= ((uint64_t)state_bytes[i * 8 + j]) << (j * 8);
        }
        ctx->state[i] = lane;
    }
    
    // Apply key-dependent Keccak-f permutation
    // This uses the seed to determine variant selection and round ordering
    keccak_f_variant(ctx->state, ctx->sha256_seed);
}

/*
 * Update context with message data
 */
void sha3_variant_update(sha3_variant_ctx *ctx, const uint8_t *data, size_t len) {
    size_t offset = 0;
    
    // If there's buffered data, try to complete a block
    if (ctx->buffer_len > 0) {
        size_t needed = ctx->rate_bytes - ctx->buffer_len;
        size_t to_copy = (len < needed) ? len : needed;
        
        memcpy(ctx->buffer + ctx->buffer_len, data, to_copy);
        ctx->buffer_len += to_copy;
        offset += to_copy;
        
        // If we completed a block, process it
        if (ctx->buffer_len == ctx->rate_bytes) {
            process_block(ctx, ctx->buffer);
            ctx->buffer_len = 0;
        }
    }
    
    // Process complete blocks directly from input
    while (offset + ctx->rate_bytes <= len) {
        process_block(ctx, data + offset);
        offset += ctx->rate_bytes;
    }
    
    // Buffer any remaining data
    if (offset < len) {
        size_t remaining = len - offset;
        memcpy(ctx->buffer + ctx->buffer_len, data + offset, remaining);
        ctx->buffer_len += remaining;
    }
}

/*
 * Finalize and extract digest
 */
void sha3_variant_final(sha3_variant_ctx *ctx, uint8_t *digest) {
    // Apply SHA-3 padding to the buffered data
    sha3_pad(ctx->buffer, ctx->buffer_len, ctx->rate_bytes);
    
    // Process the final padded block
    process_block(ctx, ctx->buffer);
    
    // Extract digest from the rate portion of the state (squeezing phase)
    // For SHA3-256: extract first 32 bytes
    // For SHA3-512: extract first 64 bytes
    
    // Convert state lanes to bytes (little-endian)
    uint8_t state_bytes[KECCAK_STATE_BYTES];
    for (int i = 0; i < 25; i++) {
        uint64_t lane = ctx->state[i];
        for (int j = 0; j < 8; j++) {
            state_bytes[i * 8 + j] = (uint8_t)(lane >> (j * 8));
        }
    }
    
    // Copy digest_bytes from the rate portion
    memcpy(digest, state_bytes, ctx->digest_bytes);
    
    // Clear sensitive data
    memset(ctx, 0, sizeof(*ctx));
}

/*
 * One-shot SHA3-256 variant hashing
 */
void sha3_variant_256(const uint8_t *data, size_t len, const char *seed, uint8_t digest[32]) {
    sha3_variant_ctx ctx;
    sha3_variant_256_init(&ctx, seed);
    sha3_variant_update(&ctx, data, len);
    sha3_variant_final(&ctx, digest);
}

/*
 * One-shot SHA3-512 variant hashing
 */
void sha3_variant_512(const uint8_t *data, size_t len, const char *seed, uint8_t digest[64]) {
    sha3_variant_ctx ctx;
    sha3_variant_512_init(&ctx, seed);
    sha3_variant_update(&ctx, data, len);
    sha3_variant_final(&ctx, digest);
}
