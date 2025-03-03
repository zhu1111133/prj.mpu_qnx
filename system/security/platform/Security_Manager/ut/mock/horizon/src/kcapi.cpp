#include "kcapi.h"
#include "hb_mock.h"

int kcapi_md_init(struct kcapi_handle **handle, const char *ciphername,
                  uint32_t flags) {
    return HorizonMock::getInstance()->kcapi_md_init(handle, ciphername, flags);
}

ssize_t kcapi_md_update(struct kcapi_handle *handle, const uint8_t *buffer,
                        size_t len) {
    return HorizonMock::getInstance()->kcapi_md_update(handle, buffer, len);
}

void kcapi_md_destroy(struct kcapi_handle *handle) { ; }

ssize_t kcapi_md_final(struct kcapi_handle *handle, uint8_t *buffer,
                       size_t len) {
    return HorizonMock::getInstance()->kcapi_md_final(handle, buffer, len);
}