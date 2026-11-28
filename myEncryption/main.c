#include "symmetric/encrypt.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 4) {
        printf("Command cannot be processed\n");
        return 1;
    }

    if (strcmp(argv[1], "xor") == 0) {
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        xorEncrypt(val, len, key);

        printf("XOR encryption result: %s\n", val);
        return 0;
    } else if (strcmp(argv[1], "ceasar") == 0) {
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        ceasarEncrypt(val, len, key);

        printf("ceasar encryption result: %s\n", val);
        return 0;
    } else if (strcmp(argv[1], "ceasar_de") == 0) {
        size_t len = strlen(argv[2]);
        unsigned char *val = (unsigned char *)argv[2];
        unsigned char key = argv[3][0];

        ceasarDecrypt(val, len, key);

        printf("ceasar decryption result: %s\n", val);
        return 0;
    }
    return 0;
}
