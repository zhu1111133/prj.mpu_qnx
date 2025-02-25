#include "hb_crypto.h"
#include "hb_mock.h"

int hb_get_hwrng(void *buf, size_t len) {
    return HorizonMock::getInstance()->hb_get_hwrng(buf, len);
}
