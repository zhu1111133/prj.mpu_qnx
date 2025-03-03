#include "hb_lifecycle.h"
#include "hb_mock.h"

// unmock function list

// mock function list
uint32_t hb_lifecycle_read(uint32_t *state) {
    return HorizonMock::getInstance()->hb_lifecycle_read(state);
}

uint32_t hb_lifecycle_write(uint32_t state) {
    return HorizonMock::getInstance()->hb_lifecycle_write(state);
}

uint32_t hb_lifecycle_auth_write(const uint32_t state, uint8_t *nouce,
                                 uint32_t nouce_size, uint8_t *iv,
                                 uint32_t iv_size, uint8_t *gmac,
                                 uint32_t gmac_size) {
    return HorizonMock::getInstance()->hb_lifecycle_auth_write(
        state, nouce, nouce_size, iv, iv_size, gmac, gmac_size);
}