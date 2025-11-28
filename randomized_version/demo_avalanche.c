/*
 * Avalanche Effect Demonstration for Randomized SHA3-256
 * 
 * This program demonstrates how small changes in input produce
 * completely different hash outputs (avalanche effect).
 * 
 * Tests similar inputs to show maximum difference in outputs.
 */

#include <stdio.h>
#include <string.h>
#include "sha3_keccak_complete.h"

// Helper function to print hash in hex format
void print_hash_hex(const uint8_t *hash, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", hash[i]);
    }
}

// Helper function to count bit differences between two hashes
int count_bit_differences(const uint8_t *hash1, const uint8_t *hash2, size_t len) {
    int diff_count = 0;
    for (size_t i = 0; i < len; i++) {
        uint8_t xor_result = hash1[i] ^ hash2[i];
        // Count set bits in xor_result
        while (xor_result) {
            diff_count += xor_result & 1;
            xor_result >>= 1;
        }
    }
    return diff_count;
}

// Test function for a pair of similar inputs
void test_input_pair(const char *input1, const char *input2, int show_sequence) {
    uint8_t hash1[32];
    uint8_t hash2[32];
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                          AVALANCHE EFFECT TEST                             ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n");
    
    // Test first input
    printf("\n📝 Input 1: \"%s\" (length: %zu bytes)\n", input1, strlen(input1));
    printf("   └─ Computing SHA3-256 hash...\n");
    sha3_256((const uint8_t*)input1, strlen(input1), hash1, 0);
    printf("   └─ Hash: ");
    print_hash_hex(hash1, 32);
    printf("\n");
    
    // Test second input
    printf("\n📝 Input 2: \"%s\" (length: %zu bytes)\n", input2, strlen(input2));
    printf("   └─ Computing SHA3-256 hash...\n");
    sha3_256((const uint8_t*)input2, strlen(input2), hash2, 0);
    printf("   └─ Hash: ");
    print_hash_hex(hash2, 32);
    printf("\n");
    
    // Compare inputs
    printf("\n🔍 Input Comparison:\n");
    printf("   ├─ Input length difference: %d byte(s)\n", 
           (int)strlen(input1) - (int)strlen(input2));
    
    // Find character differences
    size_t min_len = strlen(input1) < strlen(input2) ? strlen(input1) : strlen(input2);
    int char_diff = 0;
    for (size_t i = 0; i < min_len; i++) {
        if (input1[i] != input2[i]) {
            char_diff++;
            printf("   ├─ Position %zu: '%c' → '%c'\n", i, input1[i], input2[i]);
        }
    }
    if (strlen(input1) != strlen(input2)) {
        printf("   └─ Different lengths: %zu vs %zu\n", strlen(input1), strlen(input2));
    } else if (char_diff == 0) {
        printf("   └─ Inputs are identical\n");
    }
    
    // Compare hashes
    int bit_diff = count_bit_differences(hash1, hash2, 32);
    int byte_diff = 0;
    for (int i = 0; i < 32; i++) {
        if (hash1[i] != hash2[i]) byte_diff++;
    }
    
    printf("\n📊 Hash Comparison:\n");
    printf("   ├─ Total hash size: 256 bits (32 bytes)\n");
    printf("   ├─ Bits different: %d / 256 (%.2f%%)\n", 
           bit_diff, (bit_diff * 100.0) / 256.0);
    printf("   ├─ Bytes different: %d / 32 (%.2f%%)\n", 
           byte_diff, (byte_diff * 100.0) / 32.0);
    printf("   └─ Avalanche effect: %s\n", 
           bit_diff > 100 ? "✓ STRONG (good)" : "✗ WEAK (bad)");
    
    // Show byte-by-byte comparison
    printf("\n📋 Byte-by-Byte Comparison:\n");
    printf("   Byte |  Hash 1  |  Hash 2  | Diff\n");
    printf("   ─────┼──────────┼──────────┼──────\n");
    for (int i = 0; i < 32; i += 4) {
        for (int j = 0; j < 4 && (i + j) < 32; j++) {
            int idx = i + j;
            printf("   %2d   │   %02x     │   %02x     │  %s\n", 
                   idx, hash1[idx], hash2[idx],
                   hash1[idx] != hash2[idx] ? "✗" : "✓");
        }
        if (i + 4 < 32) printf("   ─────┼──────────┼──────────┼──────\n");
    }
    
    printf("\n");
}

int main() {
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║        RANDOMIZED SHA3-256 AVALANCHE EFFECT DEMONSTRATION                 ║\n");
    printf("║                                                                            ║\n");
    printf("║  This demo shows how small changes in input produce completely            ║\n");
    printf("║  different hash outputs, demonstrating the avalanche effect.              ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n");
    
    // Test 1: Single character difference
    test_input_pair("pranto", "pranti", 0);
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    
    // Test 2: Case difference
    test_input_pair("Pranto", "pranto", 0);
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    
    // Test 3: Single character at end
    test_input_pair("hello", "hells", 0);
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    
    // Test 4: One character addition
    test_input_pair("test", "tests", 0);
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    
    // Test 5: Single bit flip
    test_input_pair("a", "b", 0);
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    
    // Test 6: Similar words
    test_input_pair("algorithm", "algorythm", 0);
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                              CONCLUSION                                    ║\n");
    printf("║                                                                            ║\n");
    printf("║  The avalanche effect demonstrates that even tiny changes in input        ║\n");
    printf("║  (single character, case, or bit) result in drastically different         ║\n");
    printf("║  hash outputs. This is a critical property for cryptographic hash         ║\n");
    printf("║  functions, ensuring that similar inputs don't produce similar hashes.    ║\n");
    printf("║                                                                            ║\n");
    printf("║  A good avalanche effect means ~50%% of bits change, making it            ║\n");
    printf("║  impossible to predict the hash from slight input modifications.          ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n");
    
    return 0;
}
