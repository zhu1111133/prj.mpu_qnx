#include "hb_autosense.h"
#include "hb_mock.h"

uint32_t hb_autosense_read(const uint32_t bank, uint32_t *value) {
    return HorizonMock::getInstance()->hb_autosense_read(bank, value);
}

uint32_t hb_autosense_debug_write(const uint32_t bank, const uint32_t value) {
    return HorizonMock::getInstance()->hb_autosense_debug_write(bank, value);
}