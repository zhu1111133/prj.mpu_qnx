#include "sha256.h"
#include "hb_mock.h"

int armce_sha256_init(armce_sha256_context *ctxs) {
    return HorizonMock::getInstance()->armce_sha256_init(ctxs);
}

int armce_sha256_starts(armce_sha256_context *ctx, int is224) {
    return HorizonMock::getInstance()->armce_sha256_starts(ctx, is224);
}

int armce_sha256_update(armce_sha256_context *ctx, const unsigned char *input,
                        size_t ilen) {
    return HorizonMock::getInstance()->armce_sha256_update(ctx, input, ilen);
}

int armce_sha256_final(armce_sha256_context *ctx, unsigned char output[32]) {
    return HorizonMock::getInstance()->armce_sha256_final(ctx, output);
}

int armce_sha256_free(armce_sha256_context *ctx) {
    return HorizonMock::getInstance()->armce_sha256_free(ctx);
}

int armce_sha256_clone(armce_sha256_context *dst,
                       const armce_sha256_context *src) {
    return HorizonMock::getInstance()->armce_sha256_clone(dst, src);
}
