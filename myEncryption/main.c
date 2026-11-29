#include "symmetric/encrypt.h"

#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Command cannot be processed\n");
        return 1;
    }

    if (strcmp(argv[1], "xor") == 0) {
        if (argc < 4) {
            printf("Command cannot be processed\n");
            return 1;
        }
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        xorEncrypt(val, len, key);

        printf("XOR encryption result: %s\n", val);
        return 0;
    } else if (strcmp(argv[1], "ceasar") == 0) {
        if (argc < 4) {
            printf("Command cannot be processed\n");
            return 1;
        }
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        ceasarEncrypt(val, len, key);

        printf("ceasar encryption result: %s\n", val);
        return 0;
    } else if (strcmp(argv[1], "ceasar_de") == 0) {
        if (argc < 4) {
            printf("Command cannot be processed\n");
            return 1;
        }
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        ceasarDecrypt(val, len, key);

        printf("ceasar decryption result: %s\n", val);
        return 0;
    } else if (strcmp(argv[1], "feistel") == 0) {
        uint64_t key = 0x123456789ABCDEF0;
        uint64_t block = 0xABCDEF1234567890;

        uint32_t roundKeys[FEISTEL_ROUNDS];

        generateRoundKeys(key, roundKeys);

        uint64_t encrypted = feistelEncrypt(block, roundKeys);
        uint64_t decrypted = feistelDecrypt(encrypted, roundKeys);

        printf("Original:  %016" PRIX64 "\n", block);
        printf("Encrypted: %016" PRIX64 "\n", encrypted);
        printf("Decrypted: %016" PRIX64 "\n", decrypted);

        assert(block == decrypted);

        return 0;
    }
    return 0;
}
