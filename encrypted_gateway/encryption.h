#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <linux/types.h>
#include <linux/crypto.h>
#include <crypto/aead.h>

#define AES_KEY_SIZE 32
#define AES_IV_SIZE 12
#define AES_TAG_SIZE 16

struct encryption_context {
    struct crypto_aead *tfm;
};

int encryption_init(struct encryption_context *ctx, const u8 *key);

void encryption_cleanup(struct encryption_context *ctx);

int encrypt_data(
    struct encryption_context *ctx,
    const u8 *plaintext,
    unsigned int plaintext_len,
    u8 *iv,
    u8 *ciphertext
);

int decrypt_data(
    struct encryption_context *ctx,
    const u8 *ciphertext,
    unsigned int ciphertext_len,
    u8 *iv,
    u8 *plaintext
);

#endif