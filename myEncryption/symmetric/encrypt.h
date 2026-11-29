#ifndef ENCRYPT
#define ENCRYPT

#define FEISTEL_ROUNDS 16

#include <stddef.h>
#include <stdint.h>

/* Simplest encryption/decryption algorithms */
void xorEncrypt(unsigned char *data, size_t len, unsigned char key);
void ceasarEncrypt(unsigned char *data, size_t len, unsigned char key);
void ceasarDecrypt(unsigned char *data, size_t len, unsigned char key);

/* Feistel Cipher */
uint32_t rotateLeft(uint32_t value, unsigned int n);
uint32_t roundFunction(uint32_t data, uint32_t key);

void generateRoundKeys(uint64_t key, uint32_t roundKeys[FEISTEL_ROUNDS]);
uint64_t feistelEncrypt(uint64_t block,
                        const uint32_t roundKeys[FEISTEL_ROUNDS]);
uint64_t feistelDecrypt(uint64_t block,
                        const uint32_t roundKeys[FEISTEL_ROUNDS]);

#endif // !ENCRYPT
