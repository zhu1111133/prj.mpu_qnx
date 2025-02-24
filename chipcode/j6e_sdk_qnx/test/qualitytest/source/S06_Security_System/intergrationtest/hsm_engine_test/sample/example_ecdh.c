/*
The following code sample is from the OpenSSL manual and shows how a private/public key pair 
(stored in the variable pkey), and a public key of some peer (stored in the variable peerkey) 
can be combined to derive the shared secret (stored in the variable skey, with a length stored in skeylen). 
Obviously equivalent code would be executed on the peer side to come up with the same shared secret.
You can only use EVP_PKEY types that support key agreement (currently only DH and ECDH). 
Clearly in the code sample above the shared secret needs to be "freed" with OPENSSL_free once it is no longer required.

The OpenSSL documentation for the agreement functions is available here: Manual:EVP_PKEY_derive(3). 
There is also an example of usage of the API on the Elliptic Curve Diffie Hellman page.

Note that shared secrets derived in this way may not be evenly distributed within the key space.
For this reason a shared secret is typically passed through some further function such as a message 
digest such as SHA2 (possibly combining the shared secret with other well defined data first). 
Using a shared secret directly as an encryption key could lead to biases in your encryption implementation 
which in turn is likely to lead to security weaknesses. 
Refer to section 2.1.2 of RFC 2631 for an example of this in practice.

*/

#include <openssl/evp.h>
#include <openssl/ec.h>

int dh()
{
	EVP_PKEY_CTX *ctx;
	unsigned char *skey;
	size_t skeylen;
	EVP_PKEY *pkey, *peerkey;
	/* NB: assumes pkey, peerkey have been already set up */

	ctx = EVP_PKEY_CTX_new(pkey);
	if (!ctx)
		   /* Error occurred */
	if (EVP_PKEY_derive_init(ctx) <= 0)
		   /* Error */
	if (EVP_PKEY_derive_set_peer(ctx, peerkey) <= 0)
		   /* Error */

	/* Determine buffer length */
	if (EVP_PKEY_derive(ctx, NULL, &skeylen) <= 0)
		   /* Error */

	skey = OPENSSL_malloc(skeylen);

	if (!skey)
		   /* malloc failure */

	if (EVP_PKEY_derive(ctx, skey, &skeylen) <= 0)
		   /* Error */

	/* Shared secret is skey bytes written to buffer skey */
}

/**
In order for two peers to exchange a shared secret they need to first agree on the parameters to be used. In Elliptic Curve Cryptography this is typically done through the use of named curves. A named curve is simply a well defined and well known set of parameters that define an elliptic curve. OpenSSL has support for a wide variety of different well known named curves. In the example below the ANSI X9.62 Prime 256v1 curve is used.

The example below shows how to set up the parameters based on the use of a named curve, how to generate a public/private key pair for those parameters and subsequently how to derive a shared secret. The details of how to obtain the other party's key (the peer key) are omitted, as this is specific to your particular situation. Note that you do not necessarily need to generate a new private/public key pair for every exchange (although you may choose to do so). Also note that the derived shared secret is not suitable for use directly as a shared key. Typically the shared secret is passed through some hash function first in order to generate a key.

*/
unsigned char *ecdh(size_t *secret_len)
{
	EVP_PKEY_CTX *pctx, *kctx;
	EVP_PKEY_CTX *ctx;
	unsigned char *secret;
	EVP_PKEY *pkey = NULL, *peerkey, *params = NULL;
	/* NB: assumes pkey, peerkey have been already set up */

	/* Create the context for parameter generation */
	if(NULL == (pctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, NULL))) handleErrors();

	/* Initialise the parameter generation */
	if(1 != EVP_PKEY_paramgen_init(pctx)) handleErrors();

	/* We're going to use the ANSI X9.62 Prime 256v1 curve */
	if(1 != EVP_PKEY_CTX_set_ec_paramgen_curve_nid(pctx, NID_X9_62_prime256v1)) handleErrors();

	/* Create the parameter object params */
	if (!EVP_PKEY_paramgen(pctx, &params)) handleErrors();

	/* Create the context for the key generation */
	if(NULL == (kctx = EVP_PKEY_CTX_new(params, NULL))) handleErrors();

	/* Generate the key */
	if(1 != EVP_PKEY_keygen_init(kctx)) handleErrors();
	if (1 != EVP_PKEY_keygen(kctx, &pkey)) handleErrors();

	/* Get the peer's public key, and provide the peer with our public key -
	 * how this is done will be specific to your circumstances */
	peerkey = get_peerkey(pkey);

	/* Create the context for the shared secret derivation */
	if(NULL == (ctx = EVP_PKEY_CTX_new(pkey, NULL))) handleErrors();

	/* Initialise */
	if(1 != EVP_PKEY_derive_init(ctx)) handleErrors();

	/* Provide the peer public key */
	if(1 != EVP_PKEY_derive_set_peer(ctx, peerkey)) handleErrors();

	/* Determine buffer length for shared secret */
	if(1 != EVP_PKEY_derive(ctx, NULL, secret_len)) handleErrors();

	/* Create the buffer */
	if(NULL == (secret = OPENSSL_malloc(*secret_len))) handleErrors();

	/* Derive the shared secret */
	if(1 != (EVP_PKEY_derive(ctx, secret, secret_len))) handleErrors();

	EVP_PKEY_CTX_free(ctx);
	EVP_PKEY_free(peerkey);
	EVP_PKEY_free(pkey);
	EVP_PKEY_CTX_free(kctx);
	EVP_PKEY_free(params);
	EVP_PKEY_CTX_free(pctx);

	/* Never use a derived secret directly. Typically it is passed
	 * through some hash function to produce a key */
	return secret;
}

