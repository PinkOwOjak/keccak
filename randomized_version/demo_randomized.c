/*
 * Demo program to showcase the randomized SHA3-256 implementation
 * Shows how different inputs produce different step sequences
 */

#include <stdio.h>
#include <string.h>
#include "sha3_keccak_complete.h"

int main() {
    printf("========================================================\n");
    printf("RANDOMIZED SHA3-256 KECCAK DEMONSTRATION\n");
    printf("========================================================\n\n");
    
    printf("This modified implementation:\n");
    printf("1. Takes your message as input\n");
    printf("2. Generates a seed using SHA-256(message)\n");
    printf("3. Uses the seed to randomize the order of Keccak steps\n");
    printf("4. Ensures no consecutive duplicate steps\n");
    printf("5. Produces a unique hash based on the randomized sequence\n\n");
    
    // Test with different messages
    const char* messages[] = {
        "Hello",
        "World",
        "Test123"
    };
    
    for (int i = 0; i < 3; i++) {
        uint8_t hash[32];
        
        printf("\n========================================================\n");
        printf("TEST %d: Input = \"%s\"\n", i + 1, messages[i]);
        printf("========================================================\n\n");
        
        // Show details only for first message
        int show_details = (i == 0) ? 1 : 0;
        
        sha3_256((const uint8_t*)messages[i], strlen(messages[i]), hash, show_details);
        
        if (!show_details) {
            printf("Output hash: ");
            for (int j = 0; j < 32; j++) {
                printf("%02x", hash[j]);
            }
            printf("\n");
        }
    }
    
    printf("\n========================================================\n");
    printf("DEMONSTRATION COMPLETE\n");
    printf("========================================================\n");
    printf("\nKey observations:\n");
    printf("- Each input produces a unique SHA-256 seed\n");
    printf("- The seed determines a unique randomized step sequence\n");
    printf("- Same input always produces same sequence (deterministic)\n");
    printf("- Different inputs produce different sequences\n");
    printf("- No two consecutive steps are identical\n");
    
    return 0;
}
