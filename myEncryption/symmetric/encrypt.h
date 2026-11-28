#ifndef ENCRYPT
#define ENCRYPT

#include <stddef.h>

/* Simplest encryption/decryption algorithms */
void xorEncrypt(unsigned char *data, size_t len, unsigned char key);
void ceasarEncrypt(unsigned char *data, size_t len, unsigned char key);
void ceasarDecrypt(unsigned char *data, size_t len, unsigned char key);

#endif // !ENCRYPT
