// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef BT_TLV_STRUCT_DEFINITIONS_HPP
#define BT_TLV_STRUCT_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "com/testing/bt/tlv/structure/teststructtlvdynamiclengthfield_proxy.h"
#include "com/testing/bt/tlv/structure/teststructtlvfixedlengthfield_proxy.h"
#include "com/testing/bt/tlv/structure/teststructtlvwithoptionalmembers_proxy.h"

const ara::com::InstanceIdentifier structtlvfixedlengthfieldInstance("SOMEIP:1:1");
const ara::com::InstanceIdentifier structtlvdynamiclengthfieldInstance("SOMEIP:2:2");
const ara::com::InstanceIdentifier structtlvwithoptionalmemberInstance("SOMEIP:3:3");

constexpr uint8_t aData{0x01};
constexpr uint8_t bData{0x02};
constexpr c_struct cData{
    // clang-format off
    /* .c1: */ 0x03,
    /* .c2: */ 0x04,
    /* .c3: */
    {
        /* .c31: */ 0x05,
        /* .c32: */
        {
            /* .c321: */ 0x06,
            /* .c322: */
            {
                0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
                0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25
            },
            /* .c323: */ 0x27
        },
        /* .c33*/ 0x28
    },
    /* .c4*/
    {
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11
    },
    /* .c5*/ 0x07
    // clang-format on
};
constexpr uint8_t dData{0x29};
constexpr e_struct eData{/* .e1*/ 0x2A,
                         /* .e2*/ 0x2B};
const ara::core::String fData{"This is a test string!"};
const ara::core::Variant<int32_t, uint16_t, uint8_t> gData{42};
const ara::core::Vector<uint16_t> hData{0x3333, 0x3333, 0x3333, 0x3333, 0x3333, 0x3333, 0x3333, 0x3333, 0x3333};
constexpr ara::core::Array<uint8_t, 10> iData{0X1F, 0X1F, 0X1F, 0X1F, 0X1F, 0X1F, 0X1F, 0X1F, 0X1F, 0X1F};

const TlvStruct tlvStruct{
    // clang-format off
    /* .a: */ aData,
    /* .b: */ bData,
    /* .c: */ cData,
    /* .d: */ dData,
    /* .e: */ eData,
    /* .f: */ fData,
    /* .g: */ gData,
    /* .h: */ hData,
    /* .i: */ iData
    // clang-format on
};

TlvStructWithOptionalMembers tlvStructWithOptionalMembers_app1{
    // clang-format off
    /* .a: */ aData,
    /* .b: */ bData,
    /* .c: */ cData,
    /* .d: */ dData,
    /* .e: */ eData,
    /* .f: */ fData,
    /* .g: */ gData,
    /* .h: */ hData,
    /* .i: */ iData
    // clang-format on
};

TlvStructWithOptionalMembers tlvStructWithOptionalMembers_app2;

enum RequestType : uint8_t
{
    OFFER_STRUCT_TLV_FIXED_LENGTH_FIELD          = 1,
    OFFER_STRUCT_TLV_DYNAMIC_LENGTH_FIELD        = 2,
    OFFER_STRUCT_TLV_WITH_OPTIONAL_MEMBERS       = 3,
    STRUCT_TLV_FIXED_LENGTH_FIELD_SUBSCRIBE      = 4,
    STRUCT_TLV_DYNAMIC_LENGTH_FIELD_SUBSCRIBE    = 5,
    STRUCT_TLV_WITH_OPTIONAL_MEMBERS_SUBSCRIBE   = 6,
    SEND_STRUCT_TLV_FIXED_LENGTH_FIELD_EVENTS    = 7,
    SEND_STRUCT_TLV_DYNAMIC_LENGTH_FIELD_EVENTS  = 8,
    SEND_STRUCT_TLV_WITH_OPTIONAL_MEMBERS_EVENTS = 9
};

#endif
