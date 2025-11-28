/*
 * Demonstration of SHA-3 Variant Usage
 * Shows practical examples of the key-dependent sponge construction
 */

#include <stdio.h>
#include <string.h>
#include "sha3_variant.h"

void print_hex(const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
}

int main() {
    printf("\n╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║  SHA-3 Variant Demo - Key-Dependent Sponge Construction      ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");
    
    // Example 1: Basic usage with SHA3-256
    printf("\n📌 Example 1: Simple SHA3-256 Variant\n");
    printf("────────────────────────────────────────────────────────────────\n");
    
    const char *message1 = "The quick brown fox jumps over the lazy dog";
    const char *seed1 = "MySecretKey123";
    uint8_t digest1[32];
    
    sha3_variant_256((const uint8_t*)message1, strlen(message1), seed1, digest1);
    
    printf("Message: \"%s\"\n", message1);
    printf("Seed:    \"%s\"\n", seed1);
    printf("Digest:  ");
    print_hex(digest1, 32);
    printf("\n");
    
    // Example 2: Same message, different seed
    printf("\n📌 Example 2: Same Message, Different Seed\n");
    printf("────────────────────────────────────────────────────────────────\n");
    
    const char *seed2 = "DifferentKey456";
    uint8_t digest2[32];
    
    sha3_variant_256((const uint8_t*)message1, strlen(message1), seed2, digest2);
    
    printf("Message: \"%s\"\n", message1);
    printf("Seed:    \"%s\"\n", seed2);
    printf("Digest:  ");
    print_hex(digest2, 32);
    printf("\n\nNote: Different seed produces completely different output!\n");
    
    // Example 3: Incremental hashing for large data
    printf("\n📌 Example 3: Incremental Hashing (Streaming)\n");
    printf("────────────────────────────────────────────────────────────────\n");
    
    const char *seed3 = "StreamingSeed";
    sha3_variant_ctx ctx;
    uint8_t digest3[32];
    
    sha3_variant_256_init(&ctx, seed3);
    
    // Simulate reading data in chunks
    const char *chunk1 = "First chunk of data... ";
    const char *chunk2 = "Second chunk of data... ";
    const char *chunk3 = "Final chunk of data!";
    
    printf("Processing data in 3 chunks:\n");
    printf("  Chunk 1: \"%s\"\n", chunk1);
    sha3_variant_update(&ctx, (const uint8_t*)chunk1, strlen(chunk1));
    
    printf("  Chunk 2: \"%s\"\n", chunk2);
    sha3_variant_update(&ctx, (const uint8_t*)chunk2, strlen(chunk2));
    
    printf("  Chunk 3: \"%s\"\n", chunk3);
    sha3_variant_update(&ctx, (const uint8_t*)chunk3, strlen(chunk3));
    
    sha3_variant_final(&ctx, digest3);
    
    printf("Seed:    \"%s\"\n", seed3);
    printf("Digest:  ");
    print_hex(digest3, 32);
    printf("\n");
    
    // Example 4: SHA3-512 for longer digests
    printf("\n📌 Example 4: SHA3-512 Variant (512-bit output)\n");
    printf("────────────────────────────────────────────────────────────────\n");
    
    const char *message4 = "SHA3-512 provides 512 bits of output";
    const char *seed4 = "LongDigestKey";
    uint8_t digest4[64];
    
    sha3_variant_512((const uint8_t*)message4, strlen(message4), seed4, digest4);
    
    printf("Message: \"%s\"\n", message4);
    printf("Seed:    \"%s\"\n", seed4);
    printf("Digest:  ");
    print_hex(digest4, 64);
    printf("\n");
    
    // Example 5: Collision resistance demonstration
    printf("\n📌 Example 5: Collision Resistance (Padding)\n");
    printf("────────────────────────────────────────────────────────────────\n");
    
    const char *seed5 = "CollisionTest";
    uint8_t digest5a[32], digest5b[32];
    
    // These inputs previously caused collisions in simple XOR absorption
    const uint8_t input5a[] = {0x98};           // 1 byte
    const uint8_t input5b[] = {0x98, 0x00};     // 2 bytes
    
    sha3_variant_256(input5a, 1, seed5, digest5a);
    sha3_variant_256(input5b, 2, seed5, digest5b);
    
    printf("Input A: [0x98]       (1 byte)\n");
    printf("Digest:  ");
    print_hex(digest5a, 32);
    printf("\n\n");
    
    printf("Input B: [0x98, 0x00] (2 bytes)\n");
    printf("Digest:  ");
    print_hex(digest5b, 32);
    printf("\n\n");
    
    if (memcmp(digest5a, digest5b, 32) == 0) {
        printf("❌ COLLISION: Same digest (BAD!)\n");
    } else {
        printf("✅ NO COLLISION: Different digests (GOOD!)\n");
        printf("   SHA-3 padding prevents trivial collisions.\n");
    }
    
    // Summary
    printf("\n╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║  Key Features                                                 ║\n");
    printf("╠═══════════════════════════════════════════════════════════════╣\n");
    printf("║  ✓ Key-dependent permutation (seed-based variant selection)  ║\n");
    printf("║  ✓ Proper sponge construction (rate/capacity separation)     ║\n");
    printf("║  ✓ SHA-3 padding (10*1 rule prevents length collisions)      ║\n");
    printf("║  ✓ Incremental hashing (streaming data support)              ║\n");
    printf("║  ✓ SHA3-256 and SHA3-512 support                             ║\n");
    printf("║  ✓ Deterministic (same seed+message = same digest)           ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    return 0;
}
