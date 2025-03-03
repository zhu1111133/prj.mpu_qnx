#pragma once

#include <cstdint>
namespace GetkStatus {
    enum GetkStatus{
        unknown         = 0x01,
        initialized     = 0x02,
        traceStarted    = 0x03,
        traceStopped    = 0x04,
        error           = 0x05
    };
}

namespace EcuStatus {
    enum EcuStatus{
        unknown          = 0x01,
        initialized      = 0x02,
        traceStarted     = 0x03,
        traceStopped     = 0x04,
        error            = 0x05
    };
}

/**
 * @brief uc_FIFO structure - as defined in the memory provided by the ECU via PCIe
 *
 * @note: To access the ECU data please use a volatile pointer of type uC_FIFO!
 *
 */
typedef struct uC_FIFO {
    uint32_t uuid[4];
    uint32_t version;
    uint32_t fifoId;
    uint32_t payloadAreaSize;
    uint32_t reserved_0;
    uint32_t ecuStatus;
    uint32_t writeOffsetFromPayloadAreaStart;
    uint32_t getkStatus;
    uint32_t readOffsetFromPayloadAreaStart;
    /** Valid for version >= 2.
     * The calibrationArea follows the payloadArea. The calibrationAreaStartOffsetFromUUID holds the
     * offset to the calibrationArea (relative to the start of this struct).
    */
    uint32_t calibrationAreaStartOffsetFromUUID;
    /** Valid for version >= 2. */
    uint32_t calibrationAreaLength;
    uint32_t reserved_3;
    uint32_t reserved_4;
    uint8_t  payloadArea[0];

} uC_FIFO;

const uint32_t CHECK_UUID[4] = {0x5a094f9f, 0xc0814012, 0xb8aad2f8, 0x9523807d};


