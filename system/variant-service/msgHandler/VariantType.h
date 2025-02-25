#ifndef VARIANT_TYPE_H
#define VARIANT_TYPE_H

#include <stdint.h>

//https://inside-docupedia.bosch.com/confluence/display/wave3/Variant+einc+interface

namespace rb
{
namespace vrte
{
// msg source or destination
const uint8_t MASTER_SOC         = 0x01;
const uint8_t MASTER_MCU         = 0x02;
const uint8_t SLAVE_SOC          = 0x03;
const uint8_t SLAVE_MCU          = 0x04;
const uint8_t MASTER_FSI         = 0x05;
const uint8_t SLAVE_FSI          = 0x06;

// msg id
const uint8_t BOARD_ID           = 0x01;
const uint8_t BOOTLOADER_ID      = 0x02;
const uint8_t MCU_SW_VER         = 0x03;
const uint8_t PCBA_DMC           = 0x04;
const uint8_t PROV_DATA          = 0x05;

const uint8_t BOARD_ID_SIZE      = 3;
const uint8_t BOOTLOADER_ID_SIZE = 30;
const uint8_t MCU_SW_VER_SIZE    = 50;
const uint8_t PCBA_DMC_SIZE      = 32;
const uint16_t PROV_DATA_SIZE    = 900;

//req type
const uint8_t REQ_MULTIP = 0x01;
const uint8_t REQ_SINGLE = 0x02;

//ret code
const uint8_t RET_SUCCESS = 0x01;
const uint8_t RET_ERROR   = 0x02;

enum eDiaResult : int8_t
{
    DIA_SUCCESS,
    DIA_FAILED
};

}
}
#endif
