/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_SERIALIZER_LENGTH_FIELD_DEFINITIONS_HPP
#define BT_SERIALIZER_LENGTH_FIELD_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "com/testing/bt/serializer/testlengthfield0_proxy.h"
#include "com/testing/bt/serializer/testlengthfield1_proxy.h"
#include "com/testing/bt/serializer/testlengthfield2_proxy.h"
#include "com/testing/bt/serializer/testlengthfield4_proxy.h"
#include "com/testing/bt/serializer/testlengthfieldnone_proxy.h"

const ara::com::InstanceIdentifier lengthField0Instance("1");
const ara::com::InstanceIdentifier lengthField1Instance("2");
const ara::com::InstanceIdentifier lengthField2Instance("3");
const ara::com::InstanceIdentifier lengthField4Instance("4");
const ara::com::InstanceIdentifier lengthFieldNoneInstance("5");

const StructData structData{{0x3456, 0x789ABCDE, 0x123456789ABCDEF1}, 0x23};
const ArrayData arrayData{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
const vrte_int::it_types::StringData stringData{"ABCD"};
const MapData mapData{{0x2233, 0x4455}, {0x6677, 0x8899}};
const VectorData vectorData{0x1122, 0x3344, 0x5566};
const CompareArrayData compareData = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

enum RequestType : uint8_t
{
    OFFER_LENGTH_FIELD0           = 1,
    OFFER_LENGTH_FIELD1           = 2,
    OFFER_LENGTH_FIELD2           = 3,
    OFFER_LENGTH_FIELD4           = 4,
    OFFER_LENGTH_FIELD_NONE       = 5,
    LENGTH_FIELD0_SUBSCRIBE       = 6,
    LENGTH_FIELD1_SUBSCRIBE       = 7,
    LENGTH_FIELD2_SUBSCRIBE       = 8,
    LENGTH_FIELD4_SUBSCRIBE       = 9,
    LENGTH_FIELD_NONE_SUBSCRIBE   = 10,
    SEND_LENGTH_FIELD0_EVENTS     = 11,
    SEND_LENGTH_FIELD1_EVENTS     = 12,
    SEND_LENGTH_FIELD2_EVENTS     = 13,
    SEND_LENGTH_FIELD4_EVENTS     = 14,
    SEND_LENGTH_FIELD_NONE_EVENTS = 15,
};

#endif
