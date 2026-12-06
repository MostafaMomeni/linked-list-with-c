#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/crypto.h>
#include <linux/scatterlist.h>
#include <crypto/aead.h>

#include "encryption.h"


int encryption_init(
    struct encryption_context *ctx,
    const u8 *key
)
{
    int ret;

    if (!ctx || !key)
        return -EINVAL;

    ctx->tfm = crypto_alloc_aead("gcm(aes)", 0, 0);

    if (IS_ERR(ctx->tfm)) {
        ret = PTR_ERR(ctx->tfm);
        ctx->tfm = NULL;

        pr_err("Encryption: Failed to allocate AES-GCM\n");

        return ret;
    }

    ret = crypto_aead_setkey(
        ctx->tfm,
        key,
        AES_KEY_SIZE
    );

    if (ret) {
        pr_err("Encryption: Failed to set key\n");

        crypto_free_aead(ctx->tfm);
        ctx->tfm = NULL;

        return ret;
    }

    ret = crypto_aead_setauthsize(
        ctx->tfm,
        AES_TAG_SIZE
    );

    if (ret) {
        crypto_free_aead(ctx->tfm);
        ctx->tfm = NULL;

        return ret;
    }

    pr_info("Encryption: AES-256-GCM initialized\n");

    return 0;
}


void encryption_cleanup(struct encryption_context *ctx)
{
    if (!ctx || !ctx->tfm)
        return;

    crypto_free_aead(ctx->tfm);

    ctx->tfm = NULL;

    pr_info("Encryption: Context released\n");
}


int encrypt_data(
    struct encryption_context *ctx,
    const u8 *plaintext,
    unsigned int plaintext_len,
    u8 *iv,
    u8 *ciphertext
)
{
    struct aead_request *req;
    struct crypto_wait wait;

    struct scatterlist sg;

    int ret;

    if (!ctx || !ctx->tfm || !plaintext || !iv || !ciphertext)
        return -EINVAL;

    req = aead_request_alloc(ctx->tfm, GFP_KERNEL);

    if (!req)
        return -ENOMEM;

    sg_init_one(
        &sg,
        ciphertext,
        plaintext_len + AES_TAG_SIZE
    );

    crypto_init_wait(&wait);

    aead_request_set_callback(
        req,
        CRYPTO_TFM_REQ_MAY_BACKLOG |
        CRYPTO_TFM_REQ_MAY_SLEEP,
        crypto_req_done,
        &wait
    );

    aead_request_set_crypt(
        req,
        &sg,
        &sg,
        plaintext_len,
        iv
    );

    aead_request_set_ad(req, 0);

    memcpy(ciphertext, plaintext, plaintext_len);

    ret = crypto_wait_req(
        crypto_aead_encrypt(req),
        &wait
    );

    aead_request_free(req);

    return ret;
}


int decrypt_data(
    struct encryption_context *ctx,
    const u8 *ciphertext,
    unsigned int ciphertext_len,
    u8 *iv,
    u8 *plaintext
)
{
    struct aead_request *req;
    struct crypto_wait wait;

    struct scatterlist sg;

    int ret;

    if (!ctx || !ctx->tfm || !ciphertext || !iv || !plaintext)
        return -EINVAL;

    if (ciphertext_len < AES_TAG_SIZE)
        return -EINVAL;

    req = aead_request_alloc(ctx->tfm, GFP_KERNEL);

    if (!req)
        return -ENOMEM;

    sg_init_one(
        &sg,
        plaintext,
        ciphertext_len
    );

    crypto_init_wait(&wait);

    aead_request_set_callback(
        req,
        CRYPTO_TFM_REQ_MAY_BACKLOG |
        CRYPTO_TFM_REQ_MAY_SLEEP,
        crypto_req_done,
        &wait
    );

    aead_request_set_crypt(
        req,
        &sg,
        &sg,
        ciphertext_len,
        iv
    );

    aead_request_set_ad(req, 0);

    memcpy(plaintext, ciphertext, ciphertext_len);

    ret = crypto_wait_req(
        crypto_aead_decrypt(req),
        &wait
    );

    aead_request_free(req);

    return ret;
}