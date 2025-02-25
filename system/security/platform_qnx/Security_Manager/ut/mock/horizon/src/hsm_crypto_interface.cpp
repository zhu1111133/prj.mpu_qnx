#include "hsm_crypto_interface.h"
#include "hb_mock.h"

TEEC_Result hb_akcipher_init(struct hb_crypto_st *context,
                             const hb_akcipher_config *akcipher_config) {
    return HorizonMock::getInstance()->hb_akcipher_init(context,
                                                        akcipher_config);
}

TEEC_Result hb_akcipher_verify(struct hb_crypto_st *context,
                               struct hb_akcipher_params *akcipher_param,
                               const uint8_t *data, size_t data_len,
                               const uint8_t *sig, size_t sig_len) {
    return HorizonMock::getInstance()->hb_akcipher_verify(
        context, akcipher_param, data, data_len, sig, sig_len);
}

TEEC_Result hb_md_init(struct hb_crypto_st *context,
                       const hb_md_config *md_config) {
    return HorizonMock::getInstance()->hb_md_init(context, md_config);
}

TEEC_Result hb_md_update(struct hb_crypto_st *context, const uint8_t *message,
                         size_t msg_len) {
    return HorizonMock::getInstance()->hb_md_update(context, message, msg_len);
}

TEEC_Result hb_md_final(struct hb_crypto_st *context, const uint8_t *message,
                        size_t msg_len, uint8_t *digest, size_t *digest_len) {
    return HorizonMock::getInstance()->hb_md_final(context, message, msg_len,
                                                   digest, digest_len);
}