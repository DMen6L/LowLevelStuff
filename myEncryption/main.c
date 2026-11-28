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
    }
    return 0;
}
