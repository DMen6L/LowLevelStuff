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

uint32_t rotateLeft(uint32_t value, unsigned int n) {
    n %= 32;

    if (n == 0)
        return value;

    return (value << n) | (value >> (32 - n));
}

// Using  ARX method for the encryption
uint32_t roundFunction(uint32_t data, uint32_t key) {
    data += key;
    data = rotateLeft(data, 7);

    data ^= key;
    data = rotateLeft(data, 13);

    data += key;
    data = rotateLeft(data, 17);

    return data;
}

void generateRoundKeys(uint64_t key, uint32_t roundKeys[FEISTEL_ROUNDS]) {
    uint32_t left = (uint32_t)(key >> 32);
    uint32_t right = (uint32_t)key;

    for (unsigned int i = 0; i < FEISTEL_ROUNDS; i++) {
        left = rotateLeft(left + right, 7);

        right = rotateLeft(left ^ right, 13);

        left ^= 0x9E3779B9u + i;

        roundKeys[i] = left ^ right;
    }
}
uint64_t feistelEncrypt(uint64_t block,
                        const uint32_t roundKeys[FEISTEL_ROUNDS]) {
    uint32_t left = (uint32_t)(block >> 32);
    uint32_t right = (uint32_t)block;

    for (unsigned int i = 0; i < FEISTEL_ROUNDS; i++) {
        uint32_t temp = right;

        right = left ^ roundFunction(right, roundKeys[i]);
        left = temp;
    }

    uint64_t result = ((uint64_t)left << 32) | right;

    return result;
}
uint64_t feistelDecrypt(uint64_t block,
                        const uint32_t roundKeys[FEISTEL_ROUNDS]) {
    uint32_t left = (uint32_t)(block >> 32);
    uint32_t right = (uint32_t)block;

    for (int i = FEISTEL_ROUNDS - 1; i >= 0; i--) {
        uint32_t temp = left;

        left = right ^ roundFunction(left, roundKeys[i]);
        right = temp;
    }

    uint64_t result = ((uint64_t)left << 32) | right;

    return result;
}
