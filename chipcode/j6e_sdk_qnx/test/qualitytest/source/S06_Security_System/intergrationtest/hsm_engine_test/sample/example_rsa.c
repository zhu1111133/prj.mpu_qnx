/* gcc -g3 -O1 -Wall -std=c99 -I/usr/local/ssl/darwin/include t-rsa.c /usr/local/ssl/darwin/lib/libcrypto.a -o t-rsa.exe */
/* gcc -g2 -Os -Wall -DNDEBUG=1 -std=c99 -I/usr/local/ssl/darwin/include t-rsa.c /usr/local/ssl/darwin/lib/libcrypto.a -o t-rsa.exe */

/**
The second example shows how to create a signature over a message using private keys with EVP_DigestSignInit, 
EVP_DigestSignUpdate and EVP_DigestSignFinal. 
The second example shows how to verify a signature over the message using public keys with EVP_DigestVerifyInit, 
EVP_DigestVerifyUpdate and EVP_DigestVerifyFinal. Unlike HMACs, you do use the EVP_DigestVerify functions to verify.
*/

/**
Note: There is no difference in the API between signing using an asymmetric algorithm, and calculating a MAC value. 
In the case of CMAC no message digest function is required (NULL can be passed). 
Signing using the EVP_Sign* functions is very similar to the above example, except there is no support for MAC values.
Note that CMAC is only supported since the version 1.1.0 of OpenSSL.

One gotcha to be aware of is that the first call to EVP_DigestSignFinal simply returns the maximum size of the 
buffer required. 
This will not always be the same as the size of the generated signature (specifically in the case of DSA and ECDSA). 
This means that you should also take account of the value of the length returned on the second call 
(in the slen variable in this example) when making use of the signature.

Note that MAC operations do not support the verify operation. 
Verifying a MAC value is done by calling the sign operations and confirming that the generated code 
is identical to the one provided. 
It is important that when comparing a supplied MAC with an expected MAC that the comparison 
takes a constant time whether the comparison returns a match or not. 
Failure to do this can expose your code to timing attacks, which could (for example) enable an attacker to 
forge MAC codes. 
To do this use the CRYPTO_memcmp function as shown in the code example below. Never use memcmp for this test:
*/

#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include <openssl/evp.h>
#include <openssl/err.h>
#include <openssl/rsa.h>
#include <openssl/sha.h>
#include <openssl/rand.h>

typedef unsigned char byte;
#define UNUSED(x) ((void)x)
const char hn[] = "SHA256";

/* Returns 0 for success, non-0 otherwise */
int sign_it(const byte* msg, size_t mlen, byte** sig, size_t* slen, EVP_PKEY* pkey)
{
    /* Returned to caller */
    int result = -1;
    
    if(!msg || !mlen || !sig || !pkey) {
        assert(0);
        return -1;
    }
    
    if(*sig)
        OPENSSL_free(*sig);
    
    *sig = NULL;
    *slen = 0;
    
    EVP_MD_CTX* ctx = NULL;
    
    do
    {
        ctx = EVP_MD_CTX_create();
        assert(ctx != NULL);
        if(ctx == NULL) {
            printf("EVP_MD_CTX_create failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        const EVP_MD* md = EVP_get_digestbyname(hn);
        assert(md != NULL);
        if(md == NULL) {
            printf("EVP_get_digestbyname failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        int rc = EVP_DigestInit_ex(ctx, md, NULL);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestInit_ex failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        rc = EVP_DigestSignInit(ctx, NULL, md, NULL, pkey);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestSignInit failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        rc = EVP_DigestSignUpdate(ctx, msg, mlen);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestSignUpdate failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        size_t req = 0;
        rc = EVP_DigestSignFinal(ctx, NULL, &req);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestSignFinal failed (1), error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        assert(req > 0);
        if(!(req > 0)) {
            printf("EVP_DigestSignFinal failed (2), error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        *sig = OPENSSL_malloc(req);
        assert(*sig != NULL);
        if(*sig == NULL) {
            printf("OPENSSL_malloc failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        *slen = req;
        rc = EVP_DigestSignFinal(ctx, *sig, slen);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestSignFinal failed (3), return code %d, error 0x%lx\n", rc, ERR_get_error());
            break; /* failed */
        }
        
        assert(req == *slen);
        if(rc != 1) {
            printf("EVP_DigestSignFinal failed, mismatched signature sizes %ld, %ld", req, *slen);
            break; /* failed */
        }
        
        result = 0;
        
    } while(0);
    
    if(ctx) {
        EVP_MD_CTX_destroy(ctx);
        ctx = NULL;
    }
    
    return !!result;
}
/* Returns 0 for success, non-0 otherwise */
int verify_it(const byte* msg, size_t mlen, const byte* sig, size_t slen, EVP_PKEY* pkey)
{
    /* Returned to caller */
    int result = -1;
    
    if(!msg || !mlen || !sig || !slen || !pkey) {
        assert(0);
        return -1;
    }
    
    EVP_MD_CTX* ctx = NULL;
    
    do
    {
        ctx = EVP_MD_CTX_create();
        assert(ctx != NULL);
        if(ctx == NULL) {
            printf("EVP_MD_CTX_create failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        const EVP_MD* md = EVP_get_digestbyname(hn);
        assert(md != NULL);
        if(md == NULL) {
            printf("EVP_get_digestbyname failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        int rc = EVP_DigestInit_ex(ctx, md, NULL);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestInit_ex failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        rc = EVP_DigestVerifyInit(ctx, NULL, md, NULL, pkey);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestVerifyInit failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        rc = EVP_DigestVerifyUpdate(ctx, msg, mlen);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestVerifyUpdate failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        /* Clear any errors for the call below */
        ERR_clear_error();
        
        rc = EVP_DigestVerifyFinal(ctx, sig, slen);
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_DigestVerifyFinal failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        result = 0;
        
    } while(0);
    
    if(ctx) {
        EVP_MD_CTX_destroy(ctx);
        ctx = NULL;
    }
    
    return !!result;

}

/* Prints a buffer to stdout. Label is optional */
void print_it(const char* label, const byte* buff, size_t len)
{
    if(!buff || !len)
        return;
    
    if(label)
        printf("%s: ", label);
    
    for(size_t i=0; i < len; ++i)
        printf("%02X", buff[i]);
    
    printf("\n");
}
/* Returns 0 for success, non-0 otherwise */
int make_keys(EVP_PKEY** skey, EVP_PKEY** vkey)
{
    int result = -1;
    
    if(!skey || !vkey)
        return -1;
    
    if(*skey != NULL) {
        EVP_PKEY_free(*skey);
        *skey = NULL;
    }
    
    if(*vkey != NULL) {
        EVP_PKEY_free(*vkey);
        *vkey = NULL;
    }
    
    RSA* rsa = NULL;
    
    do
    {
        *skey = EVP_PKEY_new();
        assert(*skey != NULL);
        if(*skey == NULL) {
            printf("EVP_PKEY_new failed (1), error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        *vkey = EVP_PKEY_new();
        assert(*vkey != NULL);
        if(*vkey == NULL) {
            printf("EVP_PKEY_new failed (2), error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        rsa = RSA_generate_key(2048, RSA_F4, NULL, NULL);
        assert(rsa != NULL);
        if(rsa == NULL) {
            printf("RSA_generate_key failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        /* Set signing key */
        int rc = EVP_PKEY_assign_RSA(*skey, RSAPrivateKey_dup(rsa));
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_PKEY_assign_RSA (1) failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        /* Sanity check. Verify private exponent is present */
        /* assert(EVP_PKEY_get0_RSA(*skey)->d != NULL); */

        /* Set verifier key */
        rc = EVP_PKEY_assign_RSA(*vkey, RSAPublicKey_dup(rsa));
        assert(rc == 1);
        if(rc != 1) {
            printf("EVP_PKEY_assign_RSA (2) failed, error 0x%lx\n", ERR_get_error());
            break; /* failed */
        }
        
        /* Sanity check. Verify private exponent is missing */
        /* assert(EVP_PKEY_get0_RSA(*vkey)->d == NULL); */
        
        result = 0;
        
    } while(0);
    
    if(rsa) {
        RSA_free(rsa);
        rsa = NULL;
    }
    
    return !!result;
}

int main(int argc, char* argv[])
{
    printf("Testing RSA functions with EVP_DigestSign and EVP_DigestVerify\n");
    
    OpenSSL_add_all_algorithms();
    
    /* Sign and Verify HMAC keys */
    EVP_PKEY *skey = NULL, *vkey = NULL;
    
    int rc = make_keys(&skey, &vkey);
    assert(rc == 0);
    if(rc != 0)
        exit(1);
    
    assert(skey != NULL);
    if(skey == NULL)
        exit(1);
    
    assert(vkey != NULL);
    if(vkey == NULL)
        exit(1);
    
    const byte msg[] = "Now is the time for all good men to come to the aide of their country";
    byte* sig = NULL;
    size_t slen = 0;
    
    /* Using the skey or signing key */
    rc = sign_it(msg, sizeof(msg), &sig, &slen, skey);
    assert(rc == 0);
    if(rc == 0) {
        printf("Created signature\n");
    } else {
        printf("Failed to create signature, return code %d\n", rc);
        exit(1); /* Should cleanup here */
    }
    
    print_it("Signature", sig, slen);
    
#if 0
    /* Tamper with signature */
    printf("Tampering with signature\n");
    sig[0] ^= 0x01;
#endif
    
#if 0
    /* Tamper with signature */
    printf("Tampering with signature\n");
    sig[slen - 1] ^= 0x01;
#endif
    
    /* Using the vkey or verifying key */
    rc = verify_it(msg, sizeof(msg), sig, slen, vkey);
    if(rc == 0) {
        printf("Verified signature\n");
    } else {
        printf("Failed to verify signature, return code %d\n", rc);
    }
    
    if(sig)
        OPENSSL_free(sig);
    
    if(skey)
        EVP_PKEY_free(skey);
    
    if(vkey)
        EVP_PKEY_free(vkey);
    
    return 0;
}

int rsa_encrypt(ENGINE *e, const EVP_MD *md, key_serial_t keyid, 
					const unsigned char *plain_text, size_t plain_text_len,
					unsigned char *cipher_text, size_t *cipher_text_len, 
					int padMode, const unsigned char *label, int label_len) 
{
    int ret = 0;
    EVP_PKEY *pkey = NULL;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    char key_char[16] = {0};

    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (!pkey_ctx) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    if (EVP_PKEY_encrypt_init(pkey_ctx) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_CTX_set_rsa_oaep_md(pkey_ctx, md) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }
        
    if (EVP_PKEY_CTX_set0_rsa_oaep_label(pkey_ctx, label, label_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_encrypt(pkey_ctx, cipher_text, cipher_text_len, plain_text, plain_text_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    EVP_PKEY_free(pkey);
    EVP_PKEY_CTX_free(pkey_ctx);

    return 0;
}

int rsa_pkey_sign(ENGINE *e, const EVP_MD *md, const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t *signature_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_PKEY *pkey = NULL;
    char key_char[16] = {0};
    key_serial_t keyid;

    /* create or import keyid by secure-storage */


    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

   if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
       EVP_PKEY_free(pkey);
       EVP_PKEY_CTX_free(pkey_ctx);
       handleErrors();
   }

   if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, RSA_PKCS1_PADDING) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
   }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

	EVP_PKEY_free(pkey);
	EVP_PKEY_CTX_free(pkey_ctx);
    return 0;
}

int rsa_digest_sign(ENGINE *e, const EVP_MD *md, const unsigned char *message, size_t message_len, unsigned char *signature, size_t *signature_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_PKEY *pkey = NULL;
    EVP_MD_CTX *md_ctx = NULL;
    char key_char[16] = {0};
    key_serial_t keyid;

    /* create or import keyid by secure-storage */


    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    md_ctx = EVP_MD_CTX_new();
    if (!md_ctx) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    if (EVP_DigestSignInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
        EVP_PKEY_free(pkey);
        EVP_MD_CTX_free(md_ctx);
        handleErrors();
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, RSA_PKCS1_PADDING) != 1) {
        EVP_PKEY_free(pkey);
        EVP_MD_CTX_free(md_ctx);
        handleErrors();
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
        EVP_PKEY_free(pkey);
        EVP_MD_CTX_free(md_ctx);
        handleErrors();
    }

    if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_MD_CTX_free(md_ctx);
        handleErrors();
    }

    EVP_PKEY_free(pkey);
    EVP_MD_CTX_free(md_ctx);

    return 0;
}

int sm2_encrypt(ENGINE *e, const unsigned char *plain_text, size_t plain_text_len, unsigned char *cipher_text, size_t *cipher_text_len) 
{
    int ret = 0;
    EVP_PKEY_CTX *ctx = NULL;
    EVP_PKEY *pkey = NULL;
    char key_char[16] = {0};
    key_serial_t keyid;

    /* create or import keyid by secure-storage */

    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    if (EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2) != 1) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    ctx = EVP_PKEY_CTX_new(pkey, e);
    if (!ctx) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    if (EVP_PKEY_encrypt_init(ctx) != 1) {
        EVP_PKEY_CTX_free(ctx);
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    if (EVP_PKEY_encrypt(ctx, cipher_text, cipher_text_len, plain_text, plain_text_len) != 1) {
        EVP_PKEY_CTX_free(ctx);
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    EVP_PKEY_CTX_free(ctx);
    EVP_PKEY_free(pkey);

    return 0;
}

int sm2_sign(ENGINE *e, const unsigned char *message, size_t message_len, unsigned char *signature, size_t *signature_len, const unsigned char *user_id, size_t user_id_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_PKEY *pkey = NULL;
    char key_char[16] = {0};
    key_serial_t keyid;

    /* create or import keyid by secure-storage */


    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    if (EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2) != 1) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
        EVP_PKEY_free(pkey);
        handleErrors();
    }

   if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
       EVP_PKEY_free(pkey);
       EVP_PKEY_CTX_free(pkey_ctx);
       handleErrors();
   }

    /* set usr id */
    if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, message, message_len) != 1) {
        EVP_PKEY_free(pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    EVP_PKEY_free(pkey);
    EVP_PKEY_CTX_free(pkey_ctx);
    return 0;
}

int ed25519_sign(ENGINE *e, int ph_flag, 
						const unsigned char *context, size_t context_len,
						const unsigned char *message, size_t message_len, 
						unsigned char *signature, size_t *signature_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_PKEY *pkey = NULL;
    EVP_MD_CTX *md_ctx = NULL;
    char key_char[16] = {0};
    key_serial_t keyid;

    /* create or import keyid by secure-storage */


    sprintf(key_char, "%ld", keyid);
    if (ENGINE_init(e)) {
        pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (!pkey) {
        handleErrors();
    }

    md_ctx = EVP_MD_CTX_new();
    if (!md_ctx) {
		EVP_PKEY_free(pkey);
		handleErrors();
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (!pkey_ctx) {
		EVP_PKEY_free(pkey);
		EVP_MD_CTX_free(md_ctx);
		handleErrors();
    }

    if (EVP_DigestSignInit(md_ctx, &pkey_ctx, NULL, e, pkey) != 1) {
		EVP_PKEY_free(pkey);
		EVP_MD_CTX_free(md_ctx);
		handleErrors();
    }

	/* set ED25519PH flag */
    if (EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag) != 1) {
		EVP_PKEY_free(pkey);
		EVP_MD_CTX_free(md_ctx);
		handleErrors();
    }

	/* set ED25519ph/ED25519ctx context data */
    if (EVP_PKEY_CTX_set_eddsa_context(pkey_ctx, context, context_len) != 1) {
		EVP_PKEY_free(pkey);
		EVP_MD_CTX_free(md_ctx);
		handleErrors();
    }

    if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1){
		EVP_PKEY_free(pkey);
		EVP_MD_CTX_free(md_ctx);
		handleErrors();
	}

	EVP_PKEY_free(pkey);
	EVP_MD_CTX_free(md_ctx);

    return 0;
}

int x25519(ENGINE *e, key_serial_t local_keyid, key_serial_t peer_keyid, key_serial_t *derived_keyid)
{
    int ret = 0;
    EVP_PKEY *local_pkey = NULL;        
    EVP_PKEY *peer_pkey = NULL;
    char key_char[16] = {0};
    EVP_PKEY_CTX *pkey_ctx = NULL;
    size_t derive_keylen;

    /* load own private key */
    sprintf(key_char, "%ld", local_keyid);

    if (ENGINE_init(e)) {
        local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (local_pkey == NULL) {
        handleErrors();
    }

    /* load peer public key */
    sprintf(key_char, "%ld", peer_keyid);

    if (ENGINE_init(e)) {
        peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
        ENGINE_finish(e);
    }
    if (peer_pkey == NULL) {
        EVP_PKEY_free(local_pkey);
        handleErrors();
    }

    pkey_ctx = EVP_PKEY_CTX_new(local_pkey, e);
    if (!pkey_ctx) {
        EVP_PKEY_free(local_pkey);
        EVP_PKEY_free(peer_pkey);
        handleErrors();
    }

    if (EVP_PKEY_derive_init(pkey_ctx) != 1) {
        EVP_PKEY_free(local_pkey);
        EVP_PKEY_free(peer_pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    if (EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey) != 1) {
        EVP_PKEY_free(local_pkey);
        EVP_PKEY_free(peer_pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
    }

    derive_keylen = 32;

    if (EVP_PKEY_derive(pkey_ctx, derived_keyid, &derive_keylen) != 1) {
        EVP_PKEY_free(local_pkey);
        EVP_PKEY_free(peer_pkey);
        EVP_PKEY_CTX_free(pkey_ctx);
        handleErrors();
     }

    EVP_PKEY_free(local_pkey);
    EVP_PKEY_free(peer_pkey);
    EVP_PKEY_CTX_free(pkey_ctx);
    handleErrors();

    return 0;
}


