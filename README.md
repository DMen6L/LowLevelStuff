# Low Level Stuff

## Encryption

### XOR Encryption
Uses XOR property that let's a certain value A XORed with B twice give A back.

### Ceasar Cipher
Uses idea ceasar cipher provides to implement text encryption.

**Limitations**
- Can only work with texts

### Feistel Cipher
Not a total cipher type, but more of a general method used in encryption algorithms nowadays.

Uses round function and breaks down 64 bit values into two blocks and the left block takes value of the right block and right block is left block XOR round function(right, key). That is done multiple times and the result is the encrypted result.
