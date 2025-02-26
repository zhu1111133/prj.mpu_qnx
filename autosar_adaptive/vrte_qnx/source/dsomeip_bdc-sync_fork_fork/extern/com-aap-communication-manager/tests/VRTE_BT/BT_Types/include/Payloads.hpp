#include "com/testing/bt/types/iapparray_common.h"
#include "com/testing/bt/types/iappcomplex_common.h"
#include "com/testing/bt/types/iappmap_common.h"
#include "com/testing/bt/types/iappsingle_common.h"
#include "com/testing/bt/types/iappstructenum_common.h"
#include "com/testing/bt/types/iappvariant_common.h"
#include "com/testing/bt/types/iappvector_common.h"

using namespace vrte_int::bt_types;

// Single types
const DataBoolSingle payloadBool{true};
const DataInt8Single payloadInt8{0x10};
const DataInt16Single payloadInt16{0x1000};
const DataInt32Single payloadInt32{0x10000000};
const DataInt64Single payloadInt64{0x1000000000000000};
const DataUint8Single payloadUint8{0x10};
const DataUint16Single payloadUint16{0x1000};
const DataUint32Single payloadUint32{0x10000000};
const DataUint64Single payloadUint64{0x1000000000000000};
const DataFloatSingle payloadFloat{0.5};
const DataDoubleSingle payloadDouble{0.25};
const DataEmptyStruct payloadEmptyStruct;

// Vector types
const DataInt16Vector payloadVectorOfInts{{3600, 5555, 0, -1234}};
const DataString payloadVectorOfStrings{{"TestString"}};

// Struct enum types
const DataStruct payloadStruct{true, {0x10000000, 0x10000001, 0x10000002}, Directions::LEFT};

// Complex types
const DataEnumVector payloadComplexEnumVector{
    {Directions::FRONT, Directions::BACK, Directions::LEFT, Directions::RIGHT}};
const DataStringVector payloadComplexStringVector{{"TestStringArray1", "TestStringArray1"}};
const DataArrayU8Vector payloadComplexArrayU8Vector{{{1, 2, 3, 4, 5}, {2, 3, 4, 5, 6}, {3, 4, 5, 6, 7}}};
const DataArrayStringVector payloadComplexArrayStringVector{{{"TestVectorString1", "TestVectorString2"}}};

// Variant types
const DataVariant payloadVariantUint8{static_cast<uint8_t>(33)};
const DataVariant payloadVariantUint32{static_cast<uint32_t>(0xAABBCCDD)};
const DataVariant payloadVariantStringVector{StringVector({"TestString"})};

// Map types
const StringMap payloadMapOfStrings{{0x1122334455667788, "aa"}, {0x2233445566778899, "bb"}};
const Uint8Map payloadMapOfInts{{0x1122334455667788, 0x11}, {0x2233445566778899, 0x22}};
const StructMap payloadMapOfStructs{{0x1122334455667788, {true, {0x10000000, 0x10000001, 0x10000002}, Directions::LEFT}},
                                    {0x2233445566778899,
                                     {false, {0x20000000, 0x20000001, 0x20000002}, Directions::RIGHT}}};

// Array types
const DataInt8Array payloadArrayOfInt8{{0, -1, -2, -3, -4, -5, -6, -7, -8, -9}};
const DataInt16Array payloadArrayOfInt16{
    {-0x1000, -0x1001, -0x1002, -0x1003, -0x1004, -0x1005, -0x1006, -0x1007, -0x1008, -0x1009}};
const DataInt32Array payloadArrayOfInt32{{-0x10000000,
                                          -0x10000001,
                                          -0x10000002,
                                          -0x10000003,
                                          -0x10000004,
                                          -0x10000005,
                                          -0x10000006,
                                          -0x10000007,
                                          -0x10000008,
                                          -0x10000009}};
const DataInt64Array payloadArrayOfInt64{{-0x1000000000000000,
                                          -0x1000000000000001,
                                          -0x1000000000000002,
                                          -0x1000000000000003,
                                          -0x1000000000000004,
                                          -0x1000000000000005,
                                          -0x1000000000000006,
                                          -0x1000000000000007,
                                          -0x1000000000000008,
                                          -0x1000000000000009}};
const DataUint8Array payloadArrayOfUint8{{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}};
const DataUint16Array payloadArrayOfUint16{
    {0x1000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, 0x1007, 0x1008, 0x1009}};
const DataUint32Array payloadArrayOfUint32{{0x10000000,
                                            0x10000001,
                                            0x10000002,
                                            0x10000003,
                                            0x10000004,
                                            0x10000005,
                                            0x10000006,
                                            0x10000007,
                                            0x10000008,
                                            0x10000009}};
const DataUint64Array payloadArrayOfUint64{{0x1000000000000000,
                                            0x1000000000000001,
                                            0x1000000000000002,
                                            0x1000000000000003,
                                            0x1000000000000004,
                                            0x1000000000000005,
                                            0x1000000000000006,
                                            0x1000000000000007,
                                            0x1000000000000008,
                                            0x1000000000000009}};
const DataFloatArray payloadArrayOfFloat{{0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5}};
const DataDoubleArray payloadArrayOfDouble{{0.25, 1.25, 2.25, 3.25, 4.25, 5.25, 6.25, 7.25, 8.25, 9.25}};
