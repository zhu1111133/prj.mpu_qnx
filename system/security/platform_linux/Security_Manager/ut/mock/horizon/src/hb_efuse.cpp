#include "hb_efuse.h"
#include "hb_mock.h"

// unmock function list

// mock function list
uint32_t hb_efuse_write(const uint32_t bank, const uint32_t value) {
    return HorizonMock::getInstance()->hb_efuse_write(bank, value);
}

uint32_t hb_efuse_get_lock_status(const uint32_t bank, uint32_t *status) {
    return HorizonMock::getInstance()->hb_efuse_get_lock_status(bank, status);
}

uint32_t hb_efuse_lock(const uint32_t bank) {
    return HorizonMock::getInstance()->hb_efuse_lock(bank);
}