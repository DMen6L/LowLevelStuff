#include "encrypt.h"

void xorEncrypt(unsigned char *data, size_t len, unsigned char key) {
    for (size_t i = 0; i < len; i++) {
        data[i] ^= key;
    }
}
void ceasarEncrypt(unsigned char *data, size_t len, unsigned char key) {
    for (size_t i = 0; i < len; i++) {
        if (data[i] >= 'a' && data[i] <= 'z') {
            data[i] = (data[i] - 'a' + key) % 26 + 'a';
        }
        if (data[i] >= 'A' && data[i] <= 'Z') {
            data[i] = (data[i] - 'A' + key) % 26 + 'A';
        }
    }
}
void ceasarDecrypt(unsigned char *data, size_t len, unsigned char key) {
    for (size_t i = 0; i < len; i++) {
        if (data[i] >= 'a' && data[i] <= 'z') {
            int curr = data[i] - 'a' - key;
            while (curr < 0)
                curr += 26;
            data[i] = curr % 26 + 'a';
        }
        if (data[i] >= 'A' && data[i] <= 'Z') {
            int curr = data[i] - 'A' - key;
            while (curr < 0)
                curr += 26;
            data[i] = curr % 26 + 'A';
        }
    }
}
