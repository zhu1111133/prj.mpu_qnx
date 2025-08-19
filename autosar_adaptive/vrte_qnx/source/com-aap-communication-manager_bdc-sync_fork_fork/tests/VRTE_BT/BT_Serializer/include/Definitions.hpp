/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_SERIALIZER_DEFINITIONS_HPP
#define BT_SERIALIZER_DEFINITIONS_HPP

#include "ara/com/types.h"

ara::com::InstanceIdentifier primitiveInstance("SOMEIP:2004");
ara::com::InstanceIdentifier stringInstance("SOMEIP:2005");
ara::com::InstanceIdentifier arrayInstance("SOMEIP:2006");
ara::com::InstanceIdentifier vectorInstance("SOMEIP:2007");
ara::com::InstanceIdentifier structInstance("SOMEIP:2009");
ara::com::InstanceIdentifier enumInstance("SOMEIP:2010");
ara::com::InstanceIdentifier variantInstance("SOMEIP:2011");

enum RequestType : uint8_t
{
    OFFER_PRIMITIVE           = 1,
    OFFER_STRING              = 2,
    OFFER_VECTOR              = 3,
    OFFER_STRUCT              = 4,
    OFFER_EMUN                = 5,
    OFFER_VARIANT             = 6,
    OFFER_ARRAY               = 7,
    PRIMITIVE_EVENT_SUBSCRIBE = 8,
    STRING_EVENT_SUBSCRIBE    = 9,
    VECTOR_EVENT_SUBSCRIBE    = 10,
    STRUCT_EVENT_SUBSCRIBE    = 11,
    ENUM_EVENT_SUBSCRIBE      = 12,
    VARIANT_EVENT_SUBSCRIBE   = 13,
    ARRAY_EVENT_SUBSCRIBE     = 14,
    SEND_PRIMITIVE_EVENTS     = 15,
    SEND_STRING_EVENT         = 16,
    SEND_VECTOR_EVENT         = 17,
    SEND_STRUCT_EVENT         = 18,
    SEND_ENUM_EVENT           = 19,
    SEND_VARIANT_UINT_EVENT   = 20,
    SEND_VARIANT_STRING_EVENT = 21,
    SEND_ARRAY_EVENTS         = 22
};

#endif
